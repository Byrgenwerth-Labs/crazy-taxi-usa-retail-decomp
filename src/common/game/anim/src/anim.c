// anim.c -- skeletal animation: from the frames of an animation to the position and the turn of each node of a skeleton. The nodes stand
// below each other: a node's turn holds for its children, too

#include "common.h"
#include "qtn.h"
#include "maths.h"
#include "vecmat.h"

static void recurseNode(s32 node, s32 parent);
static void blendRecurseNode(s32 node, s32 parent);
static void mixRecurseNode(s32 node, s32 parent);

// what the functions that call themselves work on
static sAnimOutput *gpOutput;
static sAnimSkel *gpSkel;
static sAnimCtrl *gpCtrl;
static sAnimCtrl *gpCtrl2;
static sAnim *gpAnim;
static sAnim *gpAnim2;
static float gTween;

/*
================
Anim_Construct

Gives a control an animation. Its frames follow behind the head
================
*/
void Anim_Construct(sAnimCtrl *pCtrl, sAnim *pAnim, sAnimSkel *pSkel)
{
    pCtrl->pAnim = pAnim;
    pCtrl->pFrame = (sAnimFrame *) (pAnim + 1);
    pCtrl->pSkel = pSkel;
}

/*
================
Anim_SetRate

Sets how many frames are shown in a second, and when the animation ends. The control's startTime has to be set before
================
*/
void Anim_SetRate(sAnimCtrl *pCtrl, float rate)
{
    pCtrl->frameRate = rate;
    pCtrl->frameLen = 1000.0f / rate;

    pCtrl->endTime = pCtrl->startTime + (int) ((pCtrl->pAnim->numFrames - 1) * pCtrl->frameLen);
}

/*
================
Anim_OutputFrame

Works out the positions and turns of all nodes for a time, between two frames. The animation begins again at its end. pPos and pRotn are the
position and
the turn of the whole figure
================
*/
void Anim_OutputFrame(sAnimOutput *pOutput, sAnimCtrl *pCtrl, s32 time, sVec3 *pPos, sMat33 *pRotn)
{
    float frame;
    sAnimFrame *pFrame;
    sAnimFrame *pNextFrame;
    sAnimRot *pRot;
    sAnimRot *pNextRot;
    sQtn q1;
    sQtn q2;
    s32 lp;
    float alpha;
    float beta;
    sQtn orient_q;
    sQtn temp_q;
    sVec3 temppos;
    sVec3 rootdelta;

    gpOutput = pOutput;
    gpCtrl = pCtrl;
    gpSkel = pCtrl->pSkel;
    gpAnim = pCtrl->pAnim;

    pOutput->timeStamp = time;
    pOutput->numNodes = gpSkel->numNodes;

    Qtn_FromMat(&orient_q, pRotn);

    frame = time - pCtrl->startTime;
    frame /= pCtrl->frameLen;

    pCtrl->currFrame = Math_FToLTrunc(frame);
    pCtrl->tween = frame - pCtrl->currFrame;

    pCtrl->nextFrame = pCtrl->currFrame + 1;

    pCtrl->currFrame %= gpAnim->numFrames;
    pCtrl->nextFrame %= gpAnim->numFrames;

    // the turns of all nodes follow behind each frame
    pFrame = (sAnimFrame *) ((char *) pCtrl->pFrame + pCtrl->currFrame * gpAnim->framesz);
    pRot = (sAnimRot *) (pFrame + 1);
    pNextFrame = (sAnimFrame *) ((char *) pCtrl->pFrame + pCtrl->nextFrame * gpAnim->framesz);
    pNextRot = (sAnimRot *) (pNextFrame + 1);

    pCtrl->pCurrFrame = pFrame;
    pCtrl->pNextFrame = pNextFrame;

    Qtn_Set(&q1, pRot->w, pRot->x, pRot->y, pRot->z);
    Qtn_Set(&q2, pNextRot->w, pNextRot->x, pNextRot->y, pNextRot->z);
    Qtn_Slerp(&temp_q, &q1, &q2, pCtrl->tween);

    beta = pCtrl->tween;
    alpha = 1.0f - beta;

    temppos.x = alpha * pFrame->rootPos.x + beta * pNextFrame->rootPos.x;
    temppos.y = alpha * pFrame->rootPos.y + beta * pNextFrame->rootPos.y;
    temppos.z = alpha * pFrame->rootPos.z + beta * pNextFrame->rootPos.z;

    Qtn_Mult(&pOutput->aQtn[0], &orient_q, &temp_q);

    // only what the root has moved since the first frame is turned
    Vec3_Sub(&rootdelta, &temppos, &pCtrl->pFrame->rootPos);

    Qtn_RotPoint(&pOutput->aPos[0], &rootdelta, &orient_q);

    pOutput->aPos[0].x += pCtrl->pFrame->rootPos.x + pPos->x;
    pOutput->aPos[0].y += pCtrl->pFrame->rootPos.y + pPos->y;
    pOutput->aPos[0].z += pCtrl->pFrame->rootPos.z + pPos->z;

    if (gpSkel->aNode[0].child == -1) {
        return;
    }
    recurseNode(gpSkel->aNode[0].child, 0);

    for (lp = 0; lp < pOutput->numNodes; lp++) {
        Qtn_ToMat(&pOutput->aMat[lp], &pOutput->aQtn[lp]);
    }
}

/*
================
recurseNode

Works out the position and the turn of a node between the control's two frames, then those of all nodes below it and of its next brothers
================
*/
static void recurseNode(s32 node, s32 parent)
{
    sAnimFrame *pFrame;
    sAnimFrame *pNextFrame;
    sAnimRot *pRot;
    sAnimRot *pNextRot;
    sQtn q1;
    sQtn q2;
    sQtn rot;
    sVec3 skelPos;
    sVec3 pos;

    pFrame = gpCtrl->pCurrFrame;
    pRot = (sAnimRot *) (pFrame + 1);
    pNextFrame = gpCtrl->pNextFrame;
    pNextRot = (sAnimRot *) (pNextFrame + 1);

    Qtn_Set(&q1, pRot[node].w, pRot[node].x, pRot[node].y, pRot[node].z);
    Qtn_Set(&q2, pNextRot[node].w, pNextRot[node].x, pNextRot[node].y, pNextRot[node].z);
    Qtn_Slerp(&rot, &q1, &q2, gpCtrl->tween);

    Qtn_Mult(&gpOutput->aQtn[node], &gpOutput->aQtn[parent], &rot);

    skelPos.x = gpSkel->aNode[node].pos.x - gpSkel->aNode[parent].pos.x;
    skelPos.y = gpSkel->aNode[node].pos.y - gpSkel->aNode[parent].pos.y;
    skelPos.z = gpSkel->aNode[node].pos.z - gpSkel->aNode[parent].pos.z;

    Qtn_RotPoint(&pos, &skelPos, &gpOutput->aQtn[parent]);

    gpOutput->aPos[node].x = pos.x + gpOutput->aPos[parent].x;
    gpOutput->aPos[node].y = pos.y + gpOutput->aPos[parent].y;
    gpOutput->aPos[node].z = pos.z + gpOutput->aPos[parent].z;

    if (gpSkel->aNode[node].child != -1) {
        recurseNode(gpSkel->aNode[node].child, node);
    }

    if (gpSkel->aNode[node].peer != -1) {
        recurseNode(gpSkel->aNode[node].peer, parent);
    }
}

/*
================
Anim_InitBlend

Prepares two animations to follow each other. delta is the number of frames between them, or less than 0 if they overlap
================
*/
void Anim_InitBlend(sAnimCtrl *pCtrl1, sAnimCtrl *pCtrl2, s32 delta)
{
    pCtrl1->delta = delta;
    pCtrl2->delta = delta;

    pCtrl1->endTime = pCtrl1->startTime + (int) ((pCtrl1->pAnim->numFrames - 1) * pCtrl1->frameLen);

    pCtrl2->startTime = pCtrl1->endTime + (int) ((delta + 1) * pCtrl1->frameLen);

    pCtrl2->endTime = pCtrl2->startTime + (int) ((pCtrl2->pAnim->numFrames - 1) * pCtrl2->frameLen);
}

/*
================
Anim_OutputBlend

Finds the pose at a time from two animations that follow each other
================
*/
void Anim_OutputBlend(sAnimOutput *pOutput, sAnimCtrl *pCtrl1, sAnimCtrl *pCtrl2, s32 time, sVec3 *pPos, sMat33 *pRotn)
{
    float frame;
    sAnimFrame *pFrame;
    sAnimFrame *pNextFrame;
    sAnimRot *pRot;
    sAnimRot *pNextRot;
    sQtn q1;
    sQtn q2;
    sQtn q3;
    sQtn q4;
    sVec3 pos1;
    sVec3 pos2;
    s32 lp;
    float alpha;
    float beta;
    int blend;
    sQtn orient_q;
    sQtn temp_q;
    sVec3 temppos;
    sVec3 rootdelta;

    gpOutput = pOutput;
    gpSkel = pCtrl1->pSkel;

    pOutput->timeStamp = time;
    pOutput->numNodes = gpSkel->numNodes;

    Qtn_FromMat(&orient_q, pRotn);

    blend = 0;

    if (pCtrl1->delta >= 0) {
        if (time > pCtrl1->endTime && time < pCtrl2->startTime) {
            blend = 1;
        }
    } else {
        if (time > pCtrl2->startTime && pCtrl2->startTime - (int) (pCtrl1->delta * pCtrl1->frameLen) > time) {
            blend = 1;
        }
    }

    if (blend == 0) {
        sAnimCtrl *pCtrl;

        if (time > pCtrl2->startTime) {
            pCtrl = pCtrl2;
        } else {
            pCtrl = pCtrl1;
        }
        gpCtrl = pCtrl;
        gpAnim = pCtrl->pAnim;

        frame = time - pCtrl->startTime;
        frame /= pCtrl->frameLen;

        pCtrl->currFrame = Math_FToLTrunc(frame);
        pCtrl->tween = frame - pCtrl->currFrame;

        pCtrl->nextFrame = pCtrl->currFrame + 1;

        pCtrl->currFrame %= gpAnim->numFrames;
        pCtrl->nextFrame %= gpAnim->numFrames;

        pFrame = (sAnimFrame *) ((char *) pCtrl->pFrame + pCtrl->currFrame * gpAnim->framesz);
        pNextFrame = (sAnimFrame *) ((char *) pCtrl->pFrame + pCtrl->nextFrame * gpAnim->framesz);

        pCtrl->pCurrFrame = pFrame;
        pCtrl->pNextFrame = pNextFrame;

        pRot = (sAnimRot *) (pFrame + 1);
        pNextRot = (sAnimRot *) (pNextFrame + 1);

        Qtn_Set(&q1, pRot->w, pRot->x, pRot->y, pRot->z);
        Qtn_Set(&q2, pNextRot->w, pNextRot->x, pNextRot->y, pNextRot->z);
        Qtn_Slerp(&temp_q, &q1, &q2, pCtrl->tween);

        beta = pCtrl->tween;
        alpha = 1.0f - beta;

        temppos.x = alpha * pFrame->rootPos.x + beta * pNextFrame->rootPos.x;
        temppos.y = alpha * pFrame->rootPos.y + beta * pNextFrame->rootPos.y;
        temppos.z = alpha * pFrame->rootPos.z + beta * pNextFrame->rootPos.z;

        Qtn_Mult(&pOutput->aQtn[0], &orient_q, &temp_q);

        Vec3_Sub(&rootdelta, &temppos, &pCtrl->pFrame->rootPos);

        Qtn_RotPoint(&pOutput->aPos[0], &rootdelta, &orient_q);

        pOutput->aPos[0].x += pCtrl->pFrame->rootPos.x + pPos->x;
        pOutput->aPos[0].y += pCtrl->pFrame->rootPos.y + pPos->y;
        pOutput->aPos[0].z += pCtrl->pFrame->rootPos.z + pPos->z;

        if (gpSkel->aNode[0].child == -1) {
            return;
        }
        recurseNode(gpSkel->aNode[0].child, 0);

        for (lp = 0; lp < pOutput->numNodes; lp++) {
            Qtn_ToMat(&pOutput->aMat[lp], &pOutput->aQtn[lp]);
        }
        return;
    }

    gpCtrl = pCtrl1;
    gpAnim = pCtrl1->pAnim;

    if (pCtrl1->delta >= 0) {
        pCtrl1->currFrame = pCtrl1->pAnim->numFrames - 1;
        pCtrl2->currFrame = 0;

        pCtrl1->tween = (float) (time - pCtrl1->endTime) / (pCtrl2->startTime - pCtrl1->endTime);

        pFrame = (sAnimFrame *) ((char *) pCtrl1->pFrame + pCtrl1->currFrame * gpAnim->framesz);
        pNextFrame = pCtrl2->pFrame;

        pCtrl1->pCurrFrame = pFrame;
        pCtrl1->pNextFrame = pNextFrame;

        pRot = (sAnimRot *) (pFrame + 1);
        pNextRot = (sAnimRot *) (pNextFrame + 1);

        Qtn_Set(&q1, pRot->w, pRot->x, pRot->y, pRot->z);
        Qtn_Set(&q2, pNextRot->w, pNextRot->x, pNextRot->y, pNextRot->z);
        Qtn_Slerp(&temp_q, &q1, &q2, pCtrl1->tween);

        beta = pCtrl1->tween;
        alpha = 1.0f - beta;

        temppos.x = alpha * pFrame->rootPos.x + beta * pNextFrame->rootPos.x;
        temppos.y = alpha * pFrame->rootPos.y + beta * pNextFrame->rootPos.y;
        temppos.z = alpha * pFrame->rootPos.z + beta * pNextFrame->rootPos.z;

        Qtn_Mult(&pOutput->aQtn[0], &orient_q, &temp_q);

        Vec3_Sub(&rootdelta, &temppos, &pCtrl1->pFrame->rootPos);

        Qtn_RotPoint(&pOutput->aPos[0], &rootdelta, &orient_q);

        pOutput->aPos[0].x += pCtrl1->pFrame->rootPos.x + pPos->x;
        pOutput->aPos[0].y += pCtrl1->pFrame->rootPos.y + pPos->y;
        pOutput->aPos[0].z += pCtrl1->pFrame->rootPos.z + pPos->z;

        if (gpSkel->aNode[0].child == -1) {
            return;
        }
        recurseNode(gpSkel->aNode[0].child, 0);

        for (lp = 0; lp < pOutput->numNodes; lp++) {
            Qtn_ToMat(&pOutput->aMat[lp], &pOutput->aQtn[lp]);
        }
        return;
    }

    gpOutput = pOutput;

    gpCtrl = pCtrl1;
    gpSkel = pCtrl1->pSkel;
    gpAnim = pCtrl1->pAnim;
    gpCtrl2 = pCtrl2;
    gpAnim2 = pCtrl2->pAnim;

    frame = time - pCtrl1->startTime;
    frame /= pCtrl1->frameLen;

    pCtrl1->currFrame = Math_FToLTrunc(frame);
    pCtrl1->tween = frame - pCtrl1->currFrame;

    pCtrl1->nextFrame = pCtrl1->currFrame + 1;

    pCtrl1->currFrame %= gpAnim->numFrames;
    pCtrl1->nextFrame %= gpAnim->numFrames;

    frame = time - pCtrl2->startTime;
    frame /= pCtrl2->frameLen;

    pCtrl2->currFrame = Math_FToLTrunc(frame);
    pCtrl2->tween = frame - pCtrl2->currFrame;

    pCtrl2->nextFrame = pCtrl2->currFrame + 1;

    pCtrl2->currFrame %= gpAnim2->numFrames;
    pCtrl2->nextFrame %= gpAnim2->numFrames;

    pFrame = (sAnimFrame *) ((char *) pCtrl1->pFrame + pCtrl1->currFrame * gpAnim->framesz);
    pNextFrame = (sAnimFrame *) ((char *) pCtrl1->pFrame + pCtrl1->nextFrame * gpAnim->framesz);

    pCtrl1->pCurrFrame = pFrame;
    pCtrl1->pNextFrame = pNextFrame;

    pRot = (sAnimRot *) (pFrame + 1);
    pNextRot = (sAnimRot *) (pNextFrame + 1);

    Qtn_Set(&q1, pRot->w, pRot->x, pRot->y, pRot->z);
    Qtn_Set(&q2, pNextRot->w, pNextRot->x, pNextRot->y, pNextRot->z);
    Qtn_Slerp(&temp_q, &q1, &q2, pCtrl1->tween);

    beta = pCtrl1->tween;
    alpha = 1.0f - beta;

    temppos.x = alpha * pFrame->rootPos.x + beta * pNextFrame->rootPos.x;
    temppos.y = alpha * pFrame->rootPos.y + beta * pNextFrame->rootPos.y;
    temppos.z = alpha * pFrame->rootPos.z + beta * pNextFrame->rootPos.z;

    Qtn_Mult(&q3, &orient_q, &temp_q);

    Vec3_Sub(&rootdelta, &temppos, &pCtrl1->pFrame->rootPos);

    Qtn_RotPoint(&pos1, &rootdelta, &orient_q);

    pos1.x += pCtrl1->pFrame->rootPos.x + pPos->x;
    pos1.y += pCtrl1->pFrame->rootPos.y + pPos->y;
    pos1.z += pCtrl1->pFrame->rootPos.z + pPos->z;

    pFrame = (sAnimFrame *) ((char *) pCtrl2->pFrame + pCtrl2->currFrame * gpAnim2->framesz);
    pNextFrame = (sAnimFrame *) ((char *) pCtrl2->pFrame + pCtrl2->nextFrame * gpAnim2->framesz);

    pCtrl2->pCurrFrame = pFrame;
    pCtrl2->pNextFrame = pNextFrame;

    pRot = (sAnimRot *) (pFrame + 1);
    pNextRot = (sAnimRot *) (pNextFrame + 1);

    Qtn_Set(&q1, pRot->w, pRot->x, pRot->y, pRot->z);
    Qtn_Set(&q2, pNextRot->w, pNextRot->x, pNextRot->y, pNextRot->z);
    Qtn_Slerp(&temp_q, &q1, &q2, pCtrl2->tween);

    beta = pCtrl2->tween;
    alpha = 1.0f - beta;

    temppos.x = alpha * pFrame->rootPos.x + beta * pNextFrame->rootPos.x;
    temppos.y = alpha * pFrame->rootPos.y + beta * pNextFrame->rootPos.y;
    temppos.z = alpha * pFrame->rootPos.z + beta * pNextFrame->rootPos.z;

    Qtn_Mult(&q4, &orient_q, &temp_q);

    Vec3_Sub(&rootdelta, &temppos, &pCtrl2->pFrame->rootPos);

    Qtn_RotPoint(&pos2, &rootdelta, &orient_q);

    pos2.x += pCtrl2->pFrame->rootPos.x + pPos->x;
    pos2.y += pCtrl2->pFrame->rootPos.y + pPos->y;
    pos2.z += pCtrl2->pFrame->rootPos.z + pPos->z;

    gTween = (time - pCtrl2->startTime) / (pCtrl1->endTime - pCtrl2->startTime + pCtrl1->frameLen);

    Qtn_Slerp(&pOutput->aQtn[0], &q3, &q4, gTween);

    beta = gTween;
    alpha = 1.0f - beta;

    pOutput->aPos[0].x = alpha * pos1.x + beta * pos2.x;
    pOutput->aPos[0].y = alpha * pos1.y + beta * pos2.y;
    pOutput->aPos[0].z = alpha * pos1.z + beta * pos2.z;

    if (gpSkel->aNode[0].child == -1) {
        return;
    }
    blendRecurseNode(gpSkel->aNode[0].child, 0);

    for (lp = 0; lp < pOutput->numNodes; lp++) {
        Qtn_ToMat(&pOutput->aMat[lp], &pOutput->aQtn[lp]);
    }
}

/*
================
blendRecurseNode

recurseNode for the time in which one animation changes into another one
================
*/
static void blendRecurseNode(s32 node, s32 parent)
{
    sAnimFrame *pFrame;
    sAnimFrame *pNextFrame;
    sAnimRot *pRot;
    sAnimRot *pNextRot;
    sQtn q1;
    sQtn q2;
    sQtn q3;
    sQtn q4;
    sQtn rot;
    sVec3 skelPos;
    sVec3 pos;

    pFrame = gpCtrl->pCurrFrame;
    pRot = (sAnimRot *) (pFrame + 1);
    pNextFrame = gpCtrl->pNextFrame;
    pNextRot = (sAnimRot *) (pNextFrame + 1);

    Qtn_Set(&q1, pRot[node].w, pRot[node].x, pRot[node].y, pRot[node].z);
    Qtn_Set(&q2, pNextRot[node].w, pNextRot[node].x, pNextRot[node].y, pNextRot[node].z);
    Qtn_Slerp(&q3, &q1, &q2, gpCtrl->tween);

    pFrame = gpCtrl2->pCurrFrame;
    pRot = (sAnimRot *) (pFrame + 1);
    pNextFrame = gpCtrl2->pNextFrame;
    pNextRot = (sAnimRot *) (pNextFrame + 1);

    Qtn_Set(&q1, pRot[node].w, pRot[node].x, pRot[node].y, pRot[node].z);
    Qtn_Set(&q2, pNextRot[node].w, pNextRot[node].x, pNextRot[node].y, pNextRot[node].z);
    Qtn_Slerp(&q4, &q1, &q2, gpCtrl2->tween);

    Qtn_Slerp(&rot, &q3, &q4, gTween);

    Qtn_Mult(&gpOutput->aQtn[node], &gpOutput->aQtn[parent], &rot);

    skelPos.x = gpSkel->aNode[node].pos.x - gpSkel->aNode[parent].pos.x;
    skelPos.y = gpSkel->aNode[node].pos.y - gpSkel->aNode[parent].pos.y;
    skelPos.z = gpSkel->aNode[node].pos.z - gpSkel->aNode[parent].pos.z;

    Qtn_RotPoint(&pos, &skelPos, &gpOutput->aQtn[parent]);

    gpOutput->aPos[node].x = pos.x + gpOutput->aPos[parent].x;
    gpOutput->aPos[node].y = pos.y + gpOutput->aPos[parent].y;
    gpOutput->aPos[node].z = pos.z + gpOutput->aPos[parent].z;

    if (gpSkel->aNode[node].child != -1) {
        blendRecurseNode(gpSkel->aNode[node].child, node);
    }

    if (gpSkel->aNode[node].peer != -1) {
        blendRecurseNode(gpSkel->aNode[node].peer, parent);
    }
}

/*
================
Anim_OutputMix

Finds the pose from two animations at once. mix is the share of the second one
================
*/
void Anim_OutputMix(sAnimOutput *pOutput, sAnimCtrl *pCtrl1, sAnimCtrl *pCtrl2, s32 time, float mix, sVec3 *pPos,
        sMat33 *pRotn)
{
    float frame;
    sAnimFrame *pFrame;
    sAnimFrame *pNextFrame;
    sAnimRot *pRot;
    sAnimRot *pNextRot;
    sQtn q1;
    sQtn q2;
    sQtn q3;
    sQtn q4;
    sVec3 pos1;
    sVec3 pos2;
    s32 lp;
    float alpha;
    float beta;
    sQtn orient_q;
    sQtn temp_q;
    sVec3 temppos;
    sVec3 rootdelta;

    gpOutput = pOutput;
    gpSkel = pCtrl1->pSkel;
    gpCtrl = pCtrl1;
    gpAnim = pCtrl1->pAnim;
    gpCtrl2 = pCtrl2;
    gpAnim2 = pCtrl2->pAnim;

    pOutput->timeStamp = time;
    pOutput->numNodes = gpSkel->numNodes;

    Qtn_FromMat(&orient_q, pRotn);

    frame = time - pCtrl1->startTime;
    frame /= pCtrl1->frameLen;

    pCtrl1->currFrame = Math_FToLTrunc(frame);
    pCtrl1->tween = frame - pCtrl1->currFrame;

    pCtrl1->nextFrame = pCtrl1->currFrame + 1;

    pCtrl1->currFrame %= gpAnim->numFrames;
    pCtrl1->nextFrame %= gpAnim->numFrames;

    frame = time - pCtrl2->startTime;
    frame /= pCtrl2->frameLen;

    pCtrl2->currFrame = Math_FToLTrunc(frame);
    pCtrl2->tween = frame - pCtrl2->currFrame;

    pCtrl2->nextFrame = pCtrl2->currFrame + 1;

    pCtrl2->currFrame %= gpAnim2->numFrames;
    pCtrl2->nextFrame %= gpAnim2->numFrames;

    pFrame = (sAnimFrame *) ((char *) pCtrl1->pFrame + pCtrl1->currFrame * gpAnim->framesz);
    pNextFrame = (sAnimFrame *) ((char *) pCtrl1->pFrame + pCtrl1->nextFrame * gpAnim->framesz);

    pCtrl1->pCurrFrame = pFrame;
    pCtrl1->pNextFrame = pNextFrame;

    pRot = (sAnimRot *) (pFrame + 1);
    pNextRot = (sAnimRot *) (pNextFrame + 1);

    Qtn_Set(&q1, pRot->w, pRot->x, pRot->y, pRot->z);
    Qtn_Set(&q2, pNextRot->w, pNextRot->x, pNextRot->y, pNextRot->z);
    Qtn_Slerp(&temp_q, &q1, &q2, pCtrl1->tween);

    beta = pCtrl1->tween;
    alpha = 1.0f - beta;

    temppos.x = alpha * pFrame->rootPos.x + beta * pNextFrame->rootPos.x;
    temppos.y = alpha * pFrame->rootPos.y + beta * pNextFrame->rootPos.y;
    temppos.z = alpha * pFrame->rootPos.z + beta * pNextFrame->rootPos.z;

    Qtn_Mult(&q3, &orient_q, &temp_q);

    Vec3_Sub(&rootdelta, &temppos, &pCtrl1->pFrame->rootPos);

    Qtn_RotPoint(&pos1, &rootdelta, &orient_q);

    pos1.x += pCtrl1->pFrame->rootPos.x + pPos->x;
    pos1.y += pCtrl1->pFrame->rootPos.y + pPos->y;
    pos1.z += pCtrl1->pFrame->rootPos.z + pPos->z;

    pFrame = (sAnimFrame *) ((char *) pCtrl2->pFrame + pCtrl2->currFrame * gpAnim2->framesz);
    pNextFrame = (sAnimFrame *) ((char *) pCtrl2->pFrame + pCtrl2->nextFrame * gpAnim2->framesz);

    pCtrl2->pCurrFrame = pFrame;
    pCtrl2->pNextFrame = pNextFrame;

    pRot = (sAnimRot *) (pFrame + 1);
    pNextRot = (sAnimRot *) (pNextFrame + 1);

    Qtn_Set(&q1, pRot->w, pRot->x, pRot->y, pRot->z);
    Qtn_Set(&q2, pNextRot->w, pNextRot->x, pNextRot->y, pNextRot->z);
    Qtn_Slerp(&temp_q, &q1, &q2, pCtrl2->tween);

    beta = pCtrl2->tween;
    alpha = 1.0f - beta;

    temppos.x = alpha * pFrame->rootPos.x + beta * pNextFrame->rootPos.x;
    temppos.y = alpha * pFrame->rootPos.y + beta * pNextFrame->rootPos.y;
    temppos.z = alpha * pFrame->rootPos.z + beta * pNextFrame->rootPos.z;

    Qtn_Mult(&q4, &orient_q, &temp_q);

    Vec3_Sub(&rootdelta, &temppos, &pCtrl2->pFrame->rootPos);

    Qtn_RotPoint(&pos2, &rootdelta, &orient_q);

    pos2.x += pCtrl2->pFrame->rootPos.x + pPos->x;
    pos2.y += pCtrl2->pFrame->rootPos.y + pPos->y;
    pos2.z += pCtrl2->pFrame->rootPos.z + pPos->z;

    gTween = mix;

    Qtn_Slerp(&pOutput->aQtn[0], &q3, &q4, gTween);

    beta = gTween;
    alpha = 1.0f - beta;

    pOutput->aPos[0].x = alpha * pos1.x + beta * pos2.x;
    pOutput->aPos[0].y = alpha * pos1.y + beta * pos2.y;
    pOutput->aPos[0].z = alpha * pos1.z + beta * pos2.z;

    if (gpSkel->aNode[0].child == -1) {
        return;
    }
    mixRecurseNode(gpSkel->aNode[0].child, 0);

    for (lp = 0; lp < pOutput->numNodes; lp++) {
        Qtn_ToMat(&pOutput->aMat[lp], &pOutput->aQtn[lp]);
    }
}

/*
================
mixRecurseNode

recurseNode for Anim_OutputMix. All nodes below the first ones go to blendRecurseNode, which does the same
================
*/
static void mixRecurseNode(s32 node, s32 parent)
{
    sAnimFrame *pFrame;
    sAnimFrame *pNextFrame;
    sAnimRot *pRot;
    sAnimRot *pNextRot;
    sQtn q1;
    sQtn q2;
    sQtn q3;
    sQtn q4;
    sQtn rot;
    sVec3 skelPos;
    sVec3 pos;

    pFrame = gpCtrl->pCurrFrame;
    pRot = (sAnimRot *) (pFrame + 1);
    pNextFrame = gpCtrl->pNextFrame;
    pNextRot = (sAnimRot *) (pNextFrame + 1);

    Qtn_Set(&q1, pRot[node].w, pRot[node].x, pRot[node].y, pRot[node].z);
    Qtn_Set(&q2, pNextRot[node].w, pNextRot[node].x, pNextRot[node].y, pNextRot[node].z);
    Qtn_Slerp(&q3, &q1, &q2, gpCtrl->tween);

    pFrame = gpCtrl2->pCurrFrame;
    pRot = (sAnimRot *) (pFrame + 1);
    pNextFrame = gpCtrl2->pNextFrame;
    pNextRot = (sAnimRot *) (pNextFrame + 1);

    Qtn_Set(&q1, pRot[node].w, pRot[node].x, pRot[node].y, pRot[node].z);
    Qtn_Set(&q2, pNextRot[node].w, pNextRot[node].x, pNextRot[node].y, pNextRot[node].z);
    Qtn_Slerp(&q4, &q1, &q2, gpCtrl2->tween);

    Qtn_Slerp(&rot, &q3, &q4, gTween);

    Qtn_Mult(&gpOutput->aQtn[node], &gpOutput->aQtn[parent], &rot);

    skelPos.x = gpSkel->aNode[node].pos.x - gpSkel->aNode[parent].pos.x;
    skelPos.y = gpSkel->aNode[node].pos.y - gpSkel->aNode[parent].pos.y;
    skelPos.z = gpSkel->aNode[node].pos.z - gpSkel->aNode[parent].pos.z;

    Qtn_RotPoint(&pos, &skelPos, &gpOutput->aQtn[parent]);

    gpOutput->aPos[node].x = pos.x + gpOutput->aPos[parent].x;
    gpOutput->aPos[node].y = pos.y + gpOutput->aPos[parent].y;
    gpOutput->aPos[node].z = pos.z + gpOutput->aPos[parent].z;

    if (gpSkel->aNode[node].child != -1) {
        blendRecurseNode(gpSkel->aNode[node].child, node);
    }

    if (gpSkel->aNode[node].peer != -1) {
        blendRecurseNode(gpSkel->aNode[node].peer, parent);
    }
}

/*
================
Anim_MoveToOrigin

Moves all frames of an animation so that the first one stands at the origin. The height stays
================
*/
void Anim_MoveToOrigin(sAnim *pAnim)
{
    sAnimCtrl ctrl;
    sVec3 posAdjust;
    sAnimFrame *pFrame;
    s32 lp;

    Anim_Construct(&ctrl, pAnim, NULL);

    pFrame = ctrl.pFrame;
    Vec3_Copy(&posAdjust, &pFrame->rootPos);
    Vec3_Scale(&posAdjust, -1.0f);
    posAdjust.y = 0.0f;

    for (lp = 0; lp < pAnim->numFrames; lp++) {
        pFrame = (sAnimFrame *) ((char *) ctrl.pFrame + lp * pAnim->framesz);
        Vec3_AddEq(&pFrame->rootPos, &posAdjust);
    }
}
