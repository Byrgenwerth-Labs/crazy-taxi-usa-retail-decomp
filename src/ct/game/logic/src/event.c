// event.c -- the arcade board's memory allocator, and the events: functions with some memory of their own that run once in each frame
//
// A block of memory has its length in front and the same length + 4 behind it. Both are negative while the block is in use.

#include "common.h"

struct {
    NL_EVENT *Top;                                  // 0x0
    NL_EVENT *Last;                                 // 0x4
    NL_EVENT *Now;                                  // 0x8
    NL_EVENT *Next;                                 // 0xC
} DBEvent;
struct { NL_HEAP *Top; NL_HEAP *Tail; NL_HEAP *Free; } DBHeap;
void *AreaTop;
int NL_area[49152];
static int wk_num;
static int ev_num;

/*
================
nlInitHeapMemory

Gives the allocator its memory and forgets all events.
================
*/
void nlInitHeapMemory(void *ht, Uint32 sz)
{
    DBEvent.Top = DBEvent.Last = DBEvent.Now = DBEvent.Next = NULL;
    DBHeap.Top = DBHeap.Free = ht;
    sz &= ~3;

    DBHeap.Tail = (NL_HEAP *) ((char *) ht + (sz - 4));

    ((NL_HEAP *) ht)->hpSz = sz - 8;
    ((NL_HEAP *) ht)->hpBfr = ((NL_HEAP *) ht)->hpNxt = NULL;
    ((NL_HEAP *) ((char *) ht + sz - 4))->hpSz = sz - 4;
}

/*
================
nlMalloc

Takes the first free block that is large enough. What is left of it stays in the list if it can hold another block.
Returns NULL when there is none.
================
*/
void *nlMalloc(Uint32 sz)
{
    NL_HEAP *hptr;

    // a free block needs room for its two links
    sz = MAX(sz, 8);
    sz = (sz + 3) & ~3;
    hptr = DBHeap.Free;
    while (hptr) {
        if (hptr->hpSz >= sz) {
            if (hptr->hpSz >= sz + 16) {
                hptr->hpSz -= sz + sizeof(NL_USEMEM);
                ((NL_USEMEM *) (hptr->hpSz + (Sint32) hptr))->usStat = hptr->hpSz + 4;
                hptr = (NL_HEAP *) ((Sint32) hptr + hptr->hpSz + sizeof(NL_USEMEM));
            } else {
                if (!hptr->hpBfr) {
                    DBHeap.Free = hptr->hpNxt;
                } else {
                    hptr->hpBfr->hpNxt = hptr->hpNxt;
                }
                if (hptr->hpNxt) {
                    hptr->hpNxt->hpBfr = hptr->hpBfr;
                }
                sz = hptr->hpSz;
            }

            hptr->hpSz = -sz;
            ((NL_USEMEM *) (sz + (Sint32) hptr))->usStat = -(sz + 4);
            hptr->hpBfr = NULL;
            hptr = (NL_HEAP *) &hptr->hpBfr;
            break;
        }
        hptr = hptr->hpNxt;
    }
    return hptr;
}

/*
================
nlFree

Joins the block with free ones in front of it and behind it, and puts the result at the head of the list. NULL does nothing.
================
*/
void nlFree(void *mptr)
{
    NL_HEAP *hptr1;
    NL_HEAP *hptr2;
    Sint32 sz1;
    Sint32 sz2;

    if (!mptr) {
        return;
    }

    hptr1 = (NL_HEAP *) ((char *) mptr - 4);
    sz1 = hptr1->hpSz;
    if (sz1 < 0) {
        sz1 = -sz1;
        if (hptr1 != DBHeap.Top) {
            sz2 = *(Sint32 *) ((Sint32) hptr1 - 4);
            if (sz2 >= 0) {
                hptr1 = (NL_HEAP *) ((char *) hptr1 - (sz2 + 4));
                if (!hptr1->hpBfr) {
                    DBHeap.Free = hptr1->hpNxt;
                } else {
                    hptr1->hpBfr->hpNxt = hptr1->hpNxt;
                }
                if (hptr1->hpNxt) {
                    hptr1->hpNxt->hpBfr = hptr1->hpBfr;
                }
                sz1 += sz2 + 4;
            }
        }
        if ((NL_HEAP *) ((char *) hptr1 + (sz1 + 4)) != DBHeap.Tail) {
            sz2 = ((NL_HEAP *) (sz1 + (Sint32) hptr1 + sizeof(NL_USEMEM)))->hpSz;
            if (sz2 >= 0) {
                hptr2 = (NL_HEAP *) ((char *) hptr1 + (sz1 + sizeof(NL_USEMEM)));
                if (!hptr2->hpBfr) {
                    DBHeap.Free = hptr2->hpNxt;
                } else {
                    hptr2->hpBfr->hpNxt = hptr2->hpNxt;
                }
                if (hptr2->hpNxt) {
                    hptr2->hpNxt->hpBfr = hptr2->hpBfr;
                }
                sz1 += sz2 + sizeof(NL_USEMEM);
            }
        }
    }

    hptr1->hpSz = sz1;
    ((NL_USEMEM *) (sz1 + (Sint32) hptr1))->usStat = sz1 + 4;
    hptr1->hpBfr = NULL;
    hptr1->hpNxt = DBHeap.Free;
    if (DBHeap.Free) {
        DBHeap.Free->hpBfr = hptr1;
    }
    DBHeap.Free = hptr1;
}

/*
================
nlInitEvent

Ends all events and frees their memory.
================
*/
void nlInitEvent(void)
{
    NL_EVENT *evptr;
    NL_EVENT *nxptr;
    NL_WORK *wkptr;

    evptr = DBEvent.Top;
    while (evptr) {
        wkptr = evptr->evWrk;
        while (wkptr) {
            nxptr = (NL_EVENT *) wkptr->wkNxt;
            nlFree(wkptr);
            wkptr = (NL_WORK *) nxptr;
        }
        nxptr = evptr->evNxt;
        nlFree(evptr);
        evptr = nxptr;
    }
    DBEvent.Top = DBEvent.Last = DBEvent.Now = DBEvent.Next = NULL;

    ev_num = 0;
    wk_num = 0;
}

/*
================
nlSetEvent

Starts an event behind all others. sz is the size of its own structure, which begins with an NL_EVENT. func gets it once in each frame.
Returns NULL when there is no memory.
================
*/
void *nlSetEvent(Uint32 sz, void *func)
{
    NL_EVENT *evptr;

    if (sz < sizeof(NL_EVENT)) {
        sz = sizeof(NL_EVENT);
    }
    evptr = nlMalloc(sz);
    if (evptr) {
        if (!DBEvent.Last) {
            DBEvent.Top = evptr;
        } else {
            DBEvent.Last->evNxt = evptr;
        }

        evptr->evBfr = DBEvent.Last;
        evptr->evNxt = NULL;
        evptr->evExad = func;
        evptr->evWrk = NULL;
        evptr->name = "set_event     ";
        DBEvent.Last = evptr;
        ev_num++;
    }
    return evptr;
}

/*
================
nlSetEventBefore

As nlSetEvent, but the event runs before nxptr.
================
*/
void *nlSetEventBefore(Uint32 sz, void *func, void *nxptr)
{
    NL_EVENT *evptr;

    if (sz < sizeof(NL_EVENT)) {
        sz = sizeof(NL_EVENT);
    }
    evptr = nlMalloc(sz);
    if (evptr) {
        evptr->evNxt = nxptr;
        if (nxptr == DBEvent.Next) {
            DBEvent.Next = evptr;
        }
        evptr->evBfr = ((NL_EVENT *) nxptr)->evBfr;
        if (!evptr->evBfr) {
            DBEvent.Top = evptr;
        } else {
            ((NL_EVENT *) nxptr)->evBfr->evNxt = evptr;
        }
        ((NL_EVENT *) nxptr)->evBfr = evptr;

        evptr->evExad = func;
        evptr->evWrk = NULL;
        evptr->name = "set_event_bf  ";
        ev_num++;
    }
    return evptr;
}

/*
================
nlSetEventNext

As nlSetEvent, but the event runs right behind bfptr.
================
*/
void *nlSetEventNext(Uint32 sz, void *func, void *bfptr)
{
    NL_EVENT *evptr;

    if (sz < sizeof(NL_EVENT)) {
        sz = sizeof(NL_EVENT);
    }
    evptr = nlMalloc(sz);
    if (evptr) {
        evptr->evBfr = bfptr;
        if (DBEvent.Now == bfptr) {
            DBEvent.Next = evptr;
        }
        evptr->evNxt = ((NL_EVENT *) bfptr)->evNxt;
        if (!evptr->evNxt) {
            DBEvent.Last = evptr;
        } else {
            ((NL_EVENT *) bfptr)->evNxt->evBfr = evptr;
        }
        ((NL_EVENT *) bfptr)->evNxt = evptr;

        evptr->evExad = func;
        evptr->evWrk = NULL;
        evptr->name = "set_event_next";
        ev_num++;
    }
    return evptr;
}

/*
================
nlCloseEvent

Ends an event and frees its memory. It may be the one that runs now.
================
*/
void nlCloseEvent(void *evptr)
{
    NL_WORK *nxptr;
    NL_WORK *wkptr;

    if (evptr) {
        if (!((NL_EVENT *) evptr)->evNxt) {
            DBEvent.Last = ((NL_EVENT *) evptr)->evBfr;
        } else {
            ((NL_EVENT *) evptr)->evNxt->evBfr = ((NL_EVENT *) evptr)->evBfr;
        }
        if (!((NL_EVENT *) evptr)->evBfr) {
            DBEvent.Top = ((NL_EVENT *) evptr)->evNxt;
        } else {
            ((NL_EVENT *) evptr)->evBfr->evNxt = ((NL_EVENT *) evptr)->evNxt;
        }
        if (evptr == DBEvent.Next) {
            DBEvent.Next = ((NL_EVENT *) evptr)->evNxt;
        }

        wkptr = ((NL_EVENT *) evptr)->evWrk;
        while (wkptr) {
            nxptr = wkptr->wkNxt;
            nlFree(wkptr);
            wkptr = nxptr;
            wk_num--;
        }
        nlFree(evptr);
        ev_num--;
    }
}

/*
================
nlExecuteEvent

Runs all events once, those too that are started meanwhile behind the running one.
================
*/
void nlExecuteEvent(void)
{
    NL_EVENT *evptr;

    DBEvent.Next = DBEvent.Top;
    evptr = DBEvent.Next;
    while (evptr) {
        DBEvent.Next = evptr->evNxt;
        (*evptr->evExad)(evptr);
        evptr = DBEvent.Next;
    }
}

/*
================
nlEventNumber
================
*/
int nlEventNumber(void)
{
    return ev_num;
}

/*
================
nlWorkNumber
================
*/
int nlWorkNumber(void)
{
    return wk_num;
}
