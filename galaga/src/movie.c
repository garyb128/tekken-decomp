#include "game.h"

s32 StartCdCommand(s32 command, void *param) {
    s32 r;

    CdSyncCallback(CdCommandDone);
    r = CdControl(command & 0xFF, param, 0);
    if (r != 0) {
        gCdStatus = 0;
    } else {
        CdSyncCallback(0);
    }
    return r;
}

void SetMovieBuffers(u32 *vlc0, u32 *vlc1, u32 *image, u32 *ring, s32 ringSize) {
    gVlcBuffers[0] = vlc0;
    gVlcBuffer1 = vlc1;
    gMovieImage = image;
    gMovieRing = ring;
    gMovieRingSize = ringSize;
}

void InitMovieScreen(s32 w, s32 h) {
    DRAWENV *draw = gMovieDrawEnvs;
    DISPENV *disp = gMovieDispEnvs;

    SetDefDrawEnv(&draw[0], 0, 0, w, h);
    SetDefDrawEnv(&draw[1], 0, h, w, h);
    draw[1].dtd = draw[0].dtd = 0;
    draw[1].isbg = draw[0].isbg = 0;
    SetDefDispEnv(&disp[0], 0, 0, w, h);
    SetDefDispEnv(&disp[1], 0, h, w, h);
}

void InitMovieDecoder(s32 w, s32 h, s32 x0, s32 y0, s32 x1, s32 y1) {
    gMovieDecoder.frames[0].x = x0;
    gMovieDecoder.frames[0].y = y0;
    gMovieDecoder.frames[0].w = w;
    gMovieDecoder.frames[0].h = h;
    ClearImage(&gMovieDecoder.frames[0], 0, 0, 0);
    gMovieDecoder.frames[1].x = x1;
    gMovieDecoder.frames[1].y = y1;
    gMovieDecoder.frames[1].w = w;
    gMovieDecoder.frames[1].h = h;
    ClearImage(&gMovieDecoder.frames[1], 0, 0, 0);
    gMovieWidth = w;
    gMovieHeight = h;
    gSliceWords = h * 8;
    gMovieDecoder.slice.x = x0;
    gMovieDecoder.slice.y = y0;
    gMovieDecoder.slice.w = 16;
    gMovieDecoder.slice.h = h;
    gSliceDest = gMovieImage;
}

s32 PlayMovie(s32 endFrame, RECT *dst) {
    s32 pad[30];

    StartMovieStream(0x0FFFFFFF);
    if (DecodeMovieFrame() < 0) {
        return -1;
    }
    gMovieEndFrame = endFrame;
    EmptyHook();
    VSync(0);
    DrawFrame();
    SwapBuffers();
    gSavedDrawEnvs = gDrawEnvs;
    gSavedDispEnvs = gDispEnvs;
    gDrawEnvs = gMovieDrawEnvs;
    gDispEnvs = gMovieDispEnvs;
    do {
        DecDCTin(gVlcBuffers[gMovieDecoder.decoding], 2);
        DrawFrame();
        SwapBuffers();
        if (gMovieEndFrame < gMovieFrame) {
            break;
        }
        DecDCTout(gSliceDest, gSliceWords);
        if (DecodeMovieFrame() < 0) {
            break;
        }
        WaitMovieFrame();
        DrawPicture(gOt, dst, gMovieDecoder.frames[gMovieDecoder.drawing ^ 1].x, gMovieDecoder.frames[gMovieDecoder.drawing ^ 1].y);
        EmptyHook();
        VSync(0);
    } while (IsMovieSkipped() == 0);
    DrawFrame();
    StopMovie();
    gDrawEnvs = gSavedDrawEnvs;
    gDispEnvs = gSavedDispEnvs;
    SwapBuffers();
    return gMovieDecoder.drawing == 0;
}


void StartMovieStream(s32 endFrame) {
    gMovieDecoder.decoding = 0;
    gMovieDecoder.drawing = 0;
    gMovieDecoder.done = 0;
    gMovieError = 0;
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x7F, 0x7F);
    DecDCTReset(0);
    DecDCToutCallback(MovieSliceDone);
    StSetRing(gMovieRing, gMovieRingSize);
    StSetStream(0, 1, endFrame, 0, 0);
    StartMovieRead();
}

void StartMovieRead(void) {
    do {

    } while (CdRead2(0x1C0) == 0);
}

s32 *GetMovieFrame();

s32 DecodeMovieFrame(void) {
    s32 n = 0x800000;
    s32 *next;

    while ((next = GetMovieFrame()) == 0) {
        if (gMovieError == 3) {
            return -2;
        }
        if (--n <= 0) {
            return -1;
        }
    }
    gMovieDecoder.decoding = gMovieDecoder.decoding ? 0 : 1;
    gDecodedFrame = gMovieFrame;
    DecDCTvlc(next, gVlcBuffers[gMovieDecoder.decoding]);
    StFreeRing(next);
    if (gMovieMax < gMovieValue) {
        gMovieMax = gMovieValue;
    }
    return 0;
}

s32 *GetMovieFrame(void) {
    s32 *head;
    StHEADER *info;
    s32 n = 0x800000;

    while (StGetNext(&head, &info) != 0) {
        if (--n <= 0) {
            return 0;
        }
    }
    gFrameData = head;
    gFrameInfo = info;
    gMovieFrame = info->frameCount;
    if (head[0] != info->headm || head[1] != info->headv || gMovieWidth != info->width || gMovieHeight != info->height) {
        gMovieError = 3;
        return 0;
    }
    return head;
}

void StopMovie(void) {
    u8 mode[4];

    mode[0] = 0x80;
    CdControlB(0xE, mode, 0);
    DecDCTReset(0);
    DecDCToutCallback(0);
    CdDataCallback(0);
    CdReadyCallback(0);
    CdControlB(9, 0, 0);
}

void WaitMovieFrame(void) {
    s32 n = 0x800000;

    while (gMovieDecoder.done == 0) {
        if (--n == 0) {
            DecDCTReset(1);
            gMovieDecoder.slice.x = gMovieDecoder.frames[gMovieDecoder.drawing].x;
            gMovieDecoder.slice.y = gMovieDecoder.frames[gMovieDecoder.drawing].y;
            gSliceDest = gMovieImage;
        }
    }
    gMovieDecoder.done = 0;
}

s32 IsMovieSkipped(void) {
    UpdatePads();
    return (gPads[0].pressed & 0x100) != 0;
}

void MovieSliceDone(void) {
    LoadImage(&gMovieDecoder.slice, gSliceDest);
    gMovieDecoder.slice.x += gMovieDecoder.slice.w;
    gSliceDest += gSliceWords;
    if (gMovieDecoder.slice.x < gMovieDecoder.frames[gMovieDecoder.drawing].x + gMovieDecoder.frames[gMovieDecoder.drawing].w) {
        DecDCTout(gSliceDest, gSliceWords);
    } else {
        gMovieDecoder.drawing = gMovieDecoder.drawing ? 0 : 1;
        gMovieDecoder.slice.x = gMovieDecoder.frames[gMovieDecoder.drawing].x;
        gMovieDecoder.slice.y = gMovieDecoder.frames[gMovieDecoder.drawing].y;
        gSliceDest = gMovieImage;
        gMovieDecoder.done = 1;
    }
}

void CdCommandDone(status, result) u8 status; s32 *result; {
    gCdStatus = status;
    gCdResult0 = result[0];
    gCdResult1 = result[1];
    CdSyncCallback(0);
}

void SetGalagaTims(void) {
    gGalagaTims[0] = gGalagaTim0;
    gGalagaTims[1] = gGalagaTim1;
}

s32 LoadGalagaTims(void) {
    TIM_IMAGE im;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (OpenTIM(gGalagaTims[i]) == -1) {
            return 1;
        }
        ReadTIM(&im);
        LoadImage(im.prect, im.paddr);
        DrawSync(0);
        if (im.mode & 8) {
            LoadImage(im.crect, im.caddr);
        }
    }
    DrawSync(0);
    VSync(0);
    return 0;
}
