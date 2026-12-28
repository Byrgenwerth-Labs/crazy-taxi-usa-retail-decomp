// library.h -- what the game uses of other people's libraries
//
// Written by hand. Sony's functions have no recorded prototypes, and no header of theirs was at hand. Theirs are written from general knowledge of the
// libraries, with the types of types.h. The calls confirm how many parameters there are and which are floats, nothing more. Add a function here when a
// new one turns up.

#ifndef HH_LIBRARY_H
#define HH_LIBRARY_H

#include "types.h"

#ifndef NULL
#define NULL 0
#endif

// C library
int printf(const char *format, ...);
int puts(const char *s);
int sprintf(char *str, const char *format, ...);

// stdarg.h of the compiler (va-mips.h, for the EABI)
#define va_start(ap, last) \
    ((ap) = ((va_list) __builtin_next_arg(last) \
            - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0)))
#define va_end(ap) ((void) 0)

// Macros of ours, for expressions that repeat a value, which nobody types twice. They have the names and forms of the studio's later games. Whether the original
// had <= and >= or < and > can't be told from its code: the same comes from the one as from the other with a and b exchanged
#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) >= (b) ? (a) : (b))
#define ABS(x) ((x) > 0 ? (x) : -(x))
#define PI 3.1415927f
#define DEG2RAD(x) ((x) * PI / 180.0f)

int vsprintf(char *str, const char *format, va_list ap);
void *memcpy(void *dst, const void *src, size_t n);
void *memset(void *dst, int c, size_t n);
int memcmp(const void *a, const void *b, size_t n);
char *strcpy(char *dst, const char *src);
char *strncat(char *dst, const char *src, size_t n);
char *strncpy(char *dst, const char *src, size_t n);
char *strcat(char *dst, const char *src);
char *strchr(const char *s, int c);
char *strupr(char *a);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, size_t n);
int strcasecmp(const char *s1, const char *s2);
int strncasecmp(const char *s1, const char *s2, size_t n);
char *strlwr(char *a);
size_t strlen(const char *s);
int rand(void);
void srand(unsigned int seed);
void *malloc(size_t nbytes);
void free(void *aptr);
void qsort(void *a, size_t n, size_t es, int (*cmp)());
double sqrt(double x);
float acosf(float x);
double acos(double x);
double atan(double x);
double sin(double x);
double pow(double x, double y);
float coshf(float x);
float sinhf(float x);
float tanhf(float x);
float expf(float x);
float logf(float x);
float log10f(float x);
float asinf(float x);
float atanf(float x);
float atan2f(float y, float x);
float cosf(float x);
float sinf(float x);
float tanf(float x);
float sqrtf(float x);                                       // the compiler has an instruction for these two
float fabsf(float x);
double fabs(double x);
#define FLT_MAX 3.40282347e+38F                            // float.h

// Sony: kernel, files, serial interface to the I/O processor
void FlushCache(int operation);
void InvalidDCache(void *start, void *end);
extern char _end[];                                         // the linker puts it behind the last variable of the program
#define INTC_VIF1 5
#define INTC_TIM0 9
int AddIntcHandler2(int cause, int (*handler)(int, void *, void *), int next, void *arg);
int RemoveIntcHandler(int cause, int id);
int EnableIntc(int cause);
int DisableIntc(int cause);
int AddDmacHandler(int channel, int (*handler)(int), int next);
int RemoveDmacHandler(int channel, int id);
int EnableDmac(int channel);
int DisableDmac(int channel);
int GetThreadId(void);
extern void *_gp;    // the linker's: only its address means something, the middle of the small data. A thread starts with it in $gp
int ChangeThreadPriority(int thread, int priority);
int sceOpen(const char *name, int flags, ...);
int sceClose(int fd);
int sceRead(int fd, void *buf, int size);
int sceWrite(int fd, const void *buf, int size);
int sceLseek(int fd, int offset, int whence);
int sceIoctl(int fd, int request, void *argument);
int sceFsReset(void);
void sceSifInitRpc(unsigned int mode);
int sceSifBindRpc(sceSifClientData *client, unsigned int id, unsigned int mode);
int sceSifCallRpc(sceSifClientData *client, unsigned int function, unsigned int mode, void *send, int ssize, void *receive, int rsize,
        sceSifEndFunc end, void *end_param);
int sceSifCheckStatRpc(sceSifRpcData *cd);
unsigned int sceSifSetDma(sceSifDmaData *data, int n);
int sceSifDmaStat(unsigned int id);
int sceSifRebootIop(const char *image);
int sceSifSyncIop(void);
int sceSifLoadModule(const char *name, int args, const char *argp);

// Sony: disc
#define SCECdCD 1
#define SCECdDVD 2
#define SCECdPS2CD 0x12
#define SCECdPS2DVD 0x14
int sceCdInit(int mode);
int sceCdMmode(int media);
int sceCdRead(unsigned int lbn, unsigned int sectors, void *buf, sceCdRMode *mode);
int sceCdSync(int mode);
int sceCdReadClock(sceCdCLOCK *clock);
int sceCdDiskReady(int mode);
void *sceCdCallback(void (*func)(int));
int sceCdInitEeCB(int priority, void *stack, int stack_size);

// Sony: the EE's registers, with the names of its eeregs.h. The records have the types of eestruct.h, which goes with it
// eestruct.h of Sony's library
// the numbers of the GS's registers, which follow the value of each in a packet
#define SCE_GS_PRIM 0x00
#define SCE_GS_RGBAQ 0x01
#define SCE_GS_ST 0x02
#define SCE_GS_UV 0x03
#define SCE_GS_XYZF2 0x04
#define SCE_GS_XYZ2 0x05
#define SCE_GS_TEX0_1 0x06
#define SCE_GS_CLAMP_1 0x08
#define SCE_GS_TEX1_1 0x14
#define SCE_GS_XYOFFSET_1 0x18
#define SCE_GS_PRMODECONT 0x1A
#define SCE_GS_PRMODE 0x1B
#define SCE_GS_MIPTBP1_1 0x34
#define SCE_GS_MIPTBP2_1 0x36
#define SCE_GS_TEXA 0x3B
#define SCE_GS_FOGCOL 0x3D
#define SCE_GS_TEXFLUSH 0x3F
#define SCE_GS_SCISSOR_1 0x40
#define SCE_GS_ALPHA_1 0x42
#define SCE_GS_DIMX 0x44
#define SCE_GS_DTHE 0x45
#define SCE_GS_COLCLAMP 0x46
#define SCE_GS_TEST_1 0x47
#define SCE_GS_PABE_1 0x49
#define SCE_GS_FBA_1 0x4A
#define SCE_GS_FRAME_1 0x4C
#define SCE_GS_ZBUF_1 0x4E
#define SCE_GS_BITBLTBUF 0x50
#define SCE_GS_TRXPOS 0x51
#define SCE_GS_TRXREG 0x52
#define SCE_GS_TRXDIR 0x53
#define SCE_GS_FINISH 0x61

#define SCE_GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix) \
    ((u_long) (prim) | ((u_long) (iip) << 3) | ((u_long) (tme) << 4) | ((u_long) (fge) << 5) | ((u_long) (abe) << 6) \
            | ((u_long) (aa1) << 7) | ((u_long) (fst) << 8) | ((u_long) (ctxt) << 9) | ((u_long) (fix) << 10))

#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u_long) (tbp) | ((u_long) (tbw) << 14) | ((u_long) (psm) << 20) | ((u_long) (tw) << 26) | ((u_long) (th) << 30) \
            | ((u_long) (tcc) << 34) | ((u_long) (tfx) << 35) | ((u_long) (cbp) << 37) | ((u_long) (cpsm) << 51) \
            | ((u_long) (csm) << 55) | ((u_long) (csa) << 56) | ((u_long) (cld) << 61))

#define SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((u_long) (nloop) | ((u_long) (eop) << 15) | ((u_long) (pre) << 46) | ((u_long) (prim) << 47) | ((u_long) (flg) << 58) \
            | ((u_long) (nreg) << 60))
#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u_long) (r) | ((u_long) (g) << 8) | ((u_long) (b) << 16) | ((u_long) (a) << 24) | ((u_long) (q) << 32))
#define SCE_GS_SET_UV(u, v) ((u_long) (u) | ((u_long) (v) << 16))
#define SCE_GS_SET_XYZ(x, y, z) ((u_long) (x) | ((u_long) (y) << 16) | ((u_long) (z) << 32))
#define SCE_GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k) \
    ((u_long) (lcm) | ((u_long) (mxl) << 2) | ((u_long) (mmag) << 5) | ((u_long) (mmin) << 6) | ((u_long) (mtba) << 9) \
            | ((u_long) (l) << 19) | ((u_long) (k) << 32))
#define SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u_long) (sbp) | ((u_long) (sbw) << 16) | ((u_long) (spsm) << 24) | ((u_long) (dbp) << 32) | ((u_long) (dbw) << 48) \
            | ((u_long) (dpsm) << 56))
#define SCE_GS_SET_TRXPOS(ssax, ssay, dsax, dsay, dir) \
    ((u_long) (ssax) | ((u_long) (ssay) << 16) | ((u_long) (dsax) << 32) | ((u_long) (dsay) << 48) | ((u_long) (dir) << 59))
#define SCE_GS_SET_TRXREG(rrw, rrh) ((u_long) (rrw) | ((u_long) (rrh) << 32))
#define SCE_GS_SET_TRXDIR(xdr) ((u_long) (xdr))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) \
    ((u_long) (scax0) | ((u_long) (scax1) << 16) | ((u_long) (scay0) << 32) | ((u_long) (scay1) << 48))
#define SCE_GS_SET_TEXA(ta0, aem, ta1) ((u_long) (ta0) | ((u_long) (aem) << 15) | ((u_long) (ta1) << 32))
#define SCE_GS_SET_ALPHA(a, b, c, d, fix) \
    ((u_long) (a) | ((u_long) (b) << 2) | ((u_long) (c) << 4) | ((u_long) (d) << 6) | ((u_long) (fix) << 32))
#define SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst) \
    ((u_long) (ate) | ((u_long) (atst) << 1) | ((u_long) (aref) << 4) | ((u_long) (afail) << 12) | ((u_long) (date) << 14) \
            | ((u_long) (datm) << 15) | ((u_long) (zte) << 16) | ((u_long) (ztst) << 17))
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u_long) (zbp) | ((u_long) (psm) << 24) | ((u_long) (zmsk) << 32))
#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmask) \
    ((u_long) (fbp) | ((u_long) (fbw) << 16) | ((u_long) (psm) << 24) | ((u_long) (fbmask) << 32))
#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((u_long) (ofx) | ((u_long) (ofy) << 32))
#define SCE_GIF_PACKED_AD 0x0E                             // a register's value and its number
#define SCE_VIF1_SET_NOP(irq) ((u_int) (irq) << 31)
#define SCE_VIF1_SET_MSKPATH3(msk, irq) ((u_int) (msk) | ((u_int) 0x06 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_FLUSHA(irq) (((u_int) 0x13 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_DIRECT(count, irq) ((u_int) (count) | ((u_int) 0x50 << 24) | ((u_int) (irq) << 31))

#define T0_COUNT ((volatile u32 *) 0x10000000)
#define T0_MODE ((volatile u32 *) 0x10000010)
#define T0_COMP ((volatile u32 *) 0x10000020)
#define T1_COUNT ((volatile u32 *) 0x10000800)
#define T1_MODE ((volatile u32 *) 0x10000810)
#define IPU_CMD ((volatile u32 *) 0x10002000)              // image processing unit
#define IPU_CTRL ((volatile u32 *) 0x10002010)
#define IPU_BP ((volatile u32 *) 0x10002020)
#define GIF_MODE ((volatile u32 *) 0x10003010)
#define VIF1_FBRST ((volatile u32 *) 0x10003C10)
#define VIF1_STAT ((volatile u32 *) 0x10003C00)
#define VIF1_FIFO ((volatile u_long128 *) 0x10005000)
#define D0_CHCR ((volatile u32 *) 0x10008000)              // DMA channel 0, to vector unit 0
#define D0_QWC ((volatile u32 *) 0x10008020)
#define D0_TADR ((volatile u32 *) 0x10008030)
#define D1_CHCR ((volatile u32 *) 0x10009000)              // channel 1, to vector unit 1
#define D1_MADR ((volatile u32 *) 0x10009010)
#define D1_QWC ((volatile u32 *) 0x10009020)
#define D1_TADR ((volatile u32 *) 0x10009030)
#define D2_CHCR ((volatile u32 *) 0x1000A000)              // channel 2, to the graphics interface
#define D2_MADR ((volatile u32 *) 0x1000A010)
#define D2_QWC ((volatile u32 *) 0x1000A020)
#define D2_TADR ((volatile u32 *) 0x1000A030)
#define D3_CHCR ((volatile u32 *) 0x1000B000)              // channel 3, from the image processing unit
#define D3_MADR ((volatile u32 *) 0x1000B010)
#define D3_QWC ((volatile u32 *) 0x1000B020)
#define D4_CHCR ((volatile u32 *) 0x1000B400)              // channel 4, to the image processing unit
#define D4_MADR ((volatile u32 *) 0x1000B410)
#define D4_QWC ((volatile u32 *) 0x1000B420)
#define D4_TADR ((volatile u32 *) 0x1000B430)
#define D_CTRL ((volatile u32 *) 0x1000E000)
#define D_STAT ((volatile u32 *) 0x1000E010)
#define D_ENABLER ((volatile u32 *) 0x1000F520)            // which DMA channels are held, to read
#define D_ENABLEW ((volatile u32 *) 0x1000F590)            // the same, to write

// A register of the arcade board's sound processor, whose highest bit makes the sound mono. The PlayStation 2 has nothing there but ordinary memory
#define AICA_MASTER ((volatile Uint32 *) 0x702800)
#define AICA_MASTER_MONO 0x8000

// Sony's macro for the end of an interrupt handler (eekernel.h): wait for the stores, and allow interrupts again
#define ExitHandler() __asm__ __volatile__("sync.l; ei")

// Stops the program, so that a debugger takes over. C can't give the instruction; the macro's name is ours
#define BREAKPOINT() __asm__("break 1")
#define GS_PMODE ((volatile u_long *) 0x12000000)          // which of the GS's two pictures are shown
#define GS_BGCOLOR ((volatile u_long *) 0x120000E0)        // the colour behind them
#define GS_CSR ((volatile u_long *) 0x12001000)            // the GS's status: bit 13 says which field is shown
#define GS_BUSDIR ((volatile u_long *) 0x12001040)         // 1: the GS sends to main memory

// Sony: values that the functions below take, with the names of its headers. No header of Sony's was at hand: the names are from general knowledge
#define SCE_RDONLY 0x0001                                  // sceOpen, sceMcOpen
#define SCE_WRONLY 0x0002
#define SCE_RDWR 0x0003
#define SCE_CREAT 0x0200
#define SCE_TRUNC 0x0400
#define SCE_SEEK_SET 0                                     // sceLseek
#define SCE_SEEK_CUR 1
#define SCE_SEEK_END 2
#define SCECdINIT 0                                        // sceCdInit
#define SCECdSpinNom 1                                     // sceCdRMode.spindlctrl
#define SCECdSecS2048 0                                    // sceCdRMode.datapattern: only the 2048 bytes of data of each sector
#define STMBLK 1                                           // sceCdStRead: wait for the data
#define WRITEBACK_DCACHE 0                                 // FlushCache
#define INTC_VBLANK_S 2                                    // AddIntcHandler: the start of the vertical blank
#define DMAC_GIF 2                                         // AddDmacHandler
#define DMAC_FROM_IPU 3
#define SCE_DMA_GIF 2                                      // sceDmaGetChan
#define SCE_GS_NOINTERLACE 0                               // sceGsResetGraph
#define SCE_GS_INTERLACE 1
#define SCE_GS_NTSC 2
#define SCE_GS_PAL 3
#define SCE_GS_FIELD 0
#define SCE_GS_FRAME 1
#define SCE_GS_CLEAR 1                                     // sceGsSetDefDBuff
#define SCE_GS_PSMCT32 0                                   // how the GS stores pixels
#define SCE_GS_PSMCT24 1
#define SCE_GS_PSMCT16 2
#define SCE_GS_PSMCT16S 10
#define SCE_GS_PSMT8 19                                    // a number for each pixel, of a colour in a table
#define SCE_GS_PSMT4 20
#define SCE_GS_PSMZ32 48                                   // and depths
#define SCE_GS_PSMZ24 49
#define SCE_GS_PSMZ16 50
#define SCE_GS_PSMZ16S 58
#define scePadReqStateComplete 0                           // scePadGetReqState
#define scePadReqStateFaild 1                              // Sony's spelling
#define scePadStateDiscon 0                                // scePadGetState
#define scePadStateFindCTP1 2
#define scePadStateExecCmd 5
#define scePadStateStable 6
#define InfoModeCurID 1                                    // scePadInfoMode
#define InfoModeCurExID 2
#define InfoModeIdTable 4
#define sceMcIniSucceed 0                                  // sceMcInit
#define sceMcIniErrKernel (-101)
#define sceMcExecRun 0                                     // sceMcSync: the command isn't finished yet
#define sceMcResSucceed 0                                  // sceMcSync's result of sceMcGetInfo
#define sceMcResChangedCard (-1)
#define sceMcResNoFormat (-2)
#define sceMcTypePS1 1                                     // sceMcGetInfo
#define sceMcTypePS2 2
#define sceMcTypePDA 3
#define SCE_JAPANESE_LANGUAGE 0                            // sceScfGetLanguage
#define SCE_ENGLISH_LANGUAGE 1
#define SCE_FRENCH_LANGUAGE 2
#define SCE_SPANISH_LANGUAGE 3
#define SCE_GERMAN_LANGUAGE 4

// Interrupts off and on again. The records have the block of the first one, with its variable stat, on the line that uses it; the names are ours.
// The nop is a statement of its own: without it the compiler finds the loop too short and adds one behind the test
// The instruction that waits until all stores are done. C can't give it; the macro's name is ours
// Sony's macro for the end of an interrupt handler (eekernel.h), and the processor's cycle counter; that macro's name is ours
// The state of the floating point unit: which errors have happened, among others. The names are ours

// Sony: graphics and DMA
void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
int sceGsSyncPath(int mode, unsigned short timeout);
int sceGsSyncV(int mode);
void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy);
int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm);
int sceGsSetDefClear(sceGsClear *cp, short ztest, short x, short y, short w, short h, unsigned char r, unsigned char g,
        unsigned char b, unsigned char a, unsigned int z);
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);
void sceGsPutDispEnv(sceGsDispEnv *disp);
int sceGsPutDrawEnv(sceGifTag *giftag);
void sceGsSetDefDBuff(sceGsDBuff *dp, short psm, short w, short h, short ztest, short zpsm, short clear);
int sceGsSwapDBuff(sceGsDBuff *db, int id);
sceDmaChan *sceDmaGetChan(int id);
void sceDmaSendN(sceDmaChan *d, void *addr, int size);
void sceGifPkInit(sceGifPacket *packet, u_long128 *base);
void sceGifPkReset(sceGifPacket *packet);
void sceGifPkTerminate(sceGifPacket *packet);
unsigned int sceGifPkSize(sceGifPacket *packet);
void sceGifPkAddGsData(sceGifPacket *packet, unsigned long data);

// Sony: vector unit 0

// Sony: memory card
int sceMcInit(void);
int sceMcSync(int mode, int *cmd, int *result);
int sceMcOpen(int port, int slot, const char *name, int mode);
int sceMcClose(int fd);
int sceMcRead(int fd, void *buf, int size);
int sceMcWrite(int fd, const void *buf, int size);
int sceMcMkdir(int port, int slot, const char *name);
int sceMcChdir(int port, int slot, const char *name, char *pwd);
int sceMcDelete(int port, int slot, const char *name);
int sceMcRename(int port, int slot, const char *from, const char *to);
int sceMcFormat(int port, int slot);
int sceMcUnformat(int port, int slot);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
int sceMcGetDir(int port, int slot, const char *name, unsigned int mode, int maxent, sceMcTblGetDir *table);

// Sony: films
void sceIpuInit(void);
int sceIpuSync(int mode, unsigned short timeout);
void sceIpuStopDMA(sceIpuDmaEnv *env);
void sceIpuRestartDMA(sceIpuDmaEnv *env);

// Sony: controllers, sound
int scePadInit(int mode);
int scePadPortOpen(int port, int slot, u_long128 *addr);
int scePadRead(int port, int slot, unsigned char *rdata);
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadInfoMode(int port, int slot, int term, int offs);
int scePadInfoAct(int port, int slot, int actno, int term);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);
int scePadSetMainMode(int port, int slot, int offs, int lock);
int scePadSetActAlign(int port, int slot, const unsigned char *data);
int scePadSetActDirect(int port, int slot, const unsigned char *data);

// Sony: the console's settings (libscf)
int sceScfGetLanguage(void);
void sceScfGetLocalTimefromRTC(sceCdCLOCK *clock);
int sceScfSetT10kConfig(sceScfT10kConfig *config);

// ---------------------------------------------------------------- the vector units' programs, and the memory that is sent to them. Their code is no C and is left out.
// The first of two names at one address is a guess
extern u_int gRdr_SkinShapeData[];
extern u_int gRdr_SkinLightVec[];
extern u_int gRdr_SkinCameraPos[];
extern u_int gRdr_SkinCameraVectInShp[];
extern u_int gRdr_SkinCameraPosInShp[];
extern u_int gRdr_SkinDvalVect[];
extern u_int gRdr_SkinShapeMatWithCamPos[];
extern u_int gRdr_SkinCameraMatTransp[];
extern u_int gRdr_SkinMatrices[];
extern u_int gRdr_SkinMatricesData[];
extern u_int Rdr_VUSkinProg[];
extern u_int Rdr_VUStartFrameProg[];
extern u_int gRdr_ShapeData[];
extern u_int gRdr_StartShapeData[];                      // the same place as gRdr_GifTex, where the part begins that each shape has a copy of
extern u_int gRdr_GifTex[];
extern u_int gRdr_GifTexAlpha[];
extern u_int gRdr_GifTexFog[];
extern u_int gRdr_Fog[];
extern u_int gRdr_FlipBackFace[];
extern u_int gRdr_RGB[];
extern u_int gRdr_LightVec[];
extern u_int gRdr_CameraPosInShp[];
extern u_int gRdr_DvalVect[];
extern u_int gRdr_ShapeMatWithCamPos[];
extern u_int gRdr_EndShapeData[];
extern u_int gRdr_InputClipVerts[];
extern u_int Rdr_VUShapeProg[];
extern u_int Rdr_VUAlphaShapeProg[];
extern u_int Rdr_VUEffectShapeProg[];
extern u_int Rdr_VUShadowShapeProg[];
extern u_int Rdr_VUFogShapeProg[];

#endif
