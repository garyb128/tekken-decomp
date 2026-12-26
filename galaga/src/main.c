#include "game.h"

INCLUDE_RODATA("asm/nonmatchings/main", gIntroMoviePath);

int main(void) {
    RECT r;

    do {
        do {
            InitInput();
            FindDiscFiles();
            InitSound();
            InitGraphics();
            SetGalagaTims();
            LoadGalagaTims();
            InitGalaga();
            gBootState = 2;
            gIntroStep = 0;
            gGalagaStarted = 0;
            StartDisplay();
            while (gBootState > 0) {
                DrawFrame();
                gButtons = UpdatePads();
                SwapBuffers();
                gBootState = UpdateBoot(gBootState);
                VSync(0);
            }
            printf("Exit GALAGA.\n");
        } while (gBootState < 0);
        r.x = 0;
        r.y = 0;
        r.w = 0x200;
        r.h = 0x1E0;
        ClearImage(&r, 0, 0, 0);
    } while (LeaveGalaga() != 0);
    printf("Execute failed !\n");
    exit(1);
}

/* Reads both pads. The first is the low half of the result. */
u32 UpdatePads(void) {
    u32 b = ReadPads(0);

    MapButtons(&gPads[0], b & 0xFFFF);
    MapButtons(&gPads[1], b >> 16);
    return b;
}

void InitInput(void) {
    s32 i;

    InitPads(0);
    InitCd();
    for (i = 0; i < 2; i++) {
        gPads[i].held = 0;
        gPads[i].pressed = 0;
    }
}

void MapButtons(pad, b) Pad *pad; u16 b; {
    u32 on, old;

    on = b >> 12 & 1;
    if (b & 0x4000) on |= 2;
    if (b & 0x8000) on |= 8;
    if (b & 0x2000) on |= 4;
    if (b & 0x80) on |= 0x10;
    if (b & 0x10) on |= 0x20;
    if (b & 0x40) on |= 0x40;
    if (b & 0x20) on |= 0x80;
    if (b & 0x800) on |= 0x100;
    if (b & 0x100) on |= 0x200;
    if (b & 4) on |= 0x1000;
    if (b & 1) on |= 0x2000;
    if (b & 8) on |= 0x400;
    if (b & 2) on |= 0x800;
    old = pad->held;
    pad->held = on;
    pad->pressed = on & (on ^ old);
}

/* 1: company logo movie, 2: Galaga while the loader reads Tekken, 0: both are finished */
s32 UpdateBoot(s32 state) {
    s32 loading, playing;

    switch (state) {
    case 1:
        if (RunIntroMovie() != 0) {
            state = 2;
        }
        break;
    case 2:
        loading = LoadTekken();
        playing = RunGalaga();
        if (loading == 0) {
            gTekkenLoaded = 1;
        }
        if (playing == 0) {
            if (loading != 0) {
                gGalagaStarted = 0;
            } else {
                state = 0;
            }
        }
        break;
    case 0:
    default:
        state = -1;
        break;
    }
    return state;
}

/* Plays the logo movie, then fades its last picture. main starts at state 2, so nothing calls for this. */
s32 RunIntroMovie(void) {
    Movie *movie = &gIntroMovie;
    s32 r = 0;
    s32 shown, i;
    s32 pad[6];
    TILE *p;
    DR_MODE *m;
    RECT *d;

    switch (gIntroStep) {
    case 0:
        if (FindFile(&movie->file, movie->path) != 0) {
            gIntroStep++;
        } else {
            r = -1;
        }
        break;
    case 1:
        if (StartCdCommand(0x15, &movie->file) == 0) {
            break;
        }
        gIntroStep++;
    case 2:
        switch (gCdStatus) {
        case 2:
            gIntroStep++;
            break;
        case 0:
            break;
        case 5:
        default:
            r = -1;
            break;
        }
        break;
    case 3:
        SetMovieBuffers(0x80010000, 0x80020000, 0x80030000, 0x80055800, 0x20);
        InitMovieScreen(movie->width, movie->height);
        InitMovieDecoder(movie->width, movie->height, 0x140, 0, 0x140, 0x100);
        gMovieRects[0].x = 0x140;
        gMovieRects[0].y = 0;
        gMovieRects[0].w = movie->width;
        gMovieRects[0].h = movie->height;
        gMovieRects[1].x = 0x140;
        gMovieRects[1].y = 0x100;
        gMovieRects[1].w = movie->width;
        gMovieRects[1].h = movie->height;
        ClearImage(&gMovieRects[0], 0, 0, 0);
        ClearImage(&gMovieRects[1], 0, 0, 0);
        gIntroStep++;
        break;
    case 4:
        gMovieRect.x = 0;
        gMovieRect.y = 0;
        gMovieRect.w = movie->width;
        gMovieRect.h = movie->height;
        shown = PlayMovie(movie->frames, &gMovieRect);
        if (shown < 0) {
            r = -1;
            break;
        }
        gFade = 0xFF;
        gStillX = gMovieRects[shown].x;
        gStillY = gMovieRects[shown].y;
        for (p = gFadeTiles, m = gFadeModes, i = 0; i < 2; p++, i++, m++) {
            p->code = 0x60;
            ((u8 *) p)[3] = 3;
            p->r0 = 0;
            p->g0 = 0;
            p->b0 = 0;
            p->code |= 2;
            p->x0 = gMovieRect.x;
            p->y0 = gMovieRect.y;
            p->w = gMovieRect.w;
            p->h = gMovieRect.h;
            SetDrawMode(m, 0, 0, getTPage(0, 2, 0, 0), 0);
        }
        gIntroStep++;
    case 5:
        gFade -= 5;
        if (gFade < 0) {
            gFade = 0;
        }
        DrawPicture(gOt, &gMovieRect, gStillX, gStillY);
        {
            u8 c = ~gFade;

            gFadeTiles[gDrawBuffer].r0 = c;
            gFadeTiles[gDrawBuffer].g0 = c;
            gFadeTiles[gDrawBuffer].b0 = c;
        }
        addPrim(&gOt[1], &gFadeTiles[gDrawBuffer]);
        addPrim(&gOt[1], &gFadeModes[gDrawBuffer]);
        if (gFade == 0) {
            r = 1;
        }
        break;
    default:
        r = -1;
        break;
    }
    return r;
}

s32 RunGalaga(void) {
    if (gGalagaStarted == 0) {
        StartGalaga();
        gGalagaStarted++;
        return 1;
    }
    return UpdateGalaga(gOt) != 0;
}

void InitGraphics(void) {
    ResetGraph(0);
    SetGraphDebug(0);
    DecDCTReset(0);
    SetDispMask(0);
    gDrawEnvs = gScreenDrawEnvs;
    SetDefDrawEnv(&gDrawEnvs[0], 0, 0, 320, 240);
    SetDefDrawEnv(&gDrawEnvs[1], 0, 240, 320, 240);
    gDrawEnvs[0].dtd = 0;
    gDrawEnvs[1].dtd = 0;
    gDrawEnvs[0].isbg = 1;
    gDrawEnvs[1].isbg = 1;
    PutDrawEnv(&gDrawEnvs[0]);
    PutDrawEnv(&gDrawEnvs[1]);
    gDispEnvs = gScreenDispEnvs;
    SetDefDispEnv(&gDispEnvs[0], 0, 0, 320, 240);
    SetDefDispEnv(&gDispEnvs[1], 0, 240, 320, 240);
    gDispEnvs[0].isinter = 0;
    gDispEnvs[1].isinter = 0;
}

void StartDisplay(void) {
    gDrawBuffer = 0;
    gShowBuffer = 1;
    gOt = gOts[0];
    ClearOTag(gOt, 1);
    SetDispMask(1);
}

void DrawFrame(void) {
    DrawSync(0);
    PutDrawEnv(gDrawBuffer ? &gDrawEnvs[0] : &gDrawEnvs[1]);
    PutDispEnv(gShowBuffer ? &gDispEnvs[0] : &gDispEnvs[1]);
    DrawOTag(gOt);
}

void SwapBuffers(void) {
    gDrawBuffer = gDrawBuffer ? 0 : 1;
    gShowBuffer = gDrawBuffer ^ 1;
    gOt = gOts[gDrawBuffer];
    gOtEnd = &gOts[gDrawBuffer][8];
    gBufferTop = gBufferTops[gDrawBuffer];
    ClearOTag(gOt, 9);
    ResetPictureSprites();
}

void EmptyHook(void) {
}

void ResetPictureSprites(void) {
    gSpritesLeft = 64;
    gDrawModesLeft = 64;
    gNextSprite = gSpritePool[gDrawBuffer];
    gNextDrawMode = gDrawModePool[gDrawBuffer];
}

#define PUT_STRIP(width) \
    SetSprt(gNextSprite); \
    gNextSprite->r0 = gNextSprite->g0 = gNextSprite->b0 = 0x80; \
    gNextSprite->x0 = x; \
    gNextSprite->y0 = y; \
    gNextSprite->u0 = u; \
    gNextSprite->v0 = v; \
    gNextSprite->w = width; \
    gNextSprite->h = h; \
    addPrim(ot, gNextSprite); \
    gNextSprite++; \
    gSpritesLeft--; \
    u += width; \
    x += width

#define PUT_TEXTURE_PAGE() \
    SetDrawMode(gNextDrawMode, 0, 0, getTPage(2, 1, tx, ty), &gTextureWindow); \
    addPrim(ot, gNextDrawMode); \
    gNextDrawMode++; \
    gDrawModesLeft--

/* Draws a picture from video memory (px, py) as strips of up to 32 pixels */
s32 DrawPicture(ot, dst, px, py) u32 *ot; RECT *dst; u16 px; u16 py; {
    s32 t, t2;
    s16 tx, ty;
    s32 n;
    s16 strips;
    s16 i;
    s16 u, v, left, right, x, y, h, rest;

    t = px & 0xFFC0;
    tx = t;
    u = px - t;
    if ((u + dst->w + 0xFF) / 256 > gDrawModesLeft) {
        return 0;
    }
    n = 0;
    rest = dst->w;
    if (u % 32) {
        left = 32 - u % 32;
        rest -= left;
        n = 1;
    } else {
        left = 0;
    }
    if (rest % 32) {
        right = rest % 32;
        rest -= right;
        n++;
    } else {
        right = 0;
    }
    i = strips = rest / 32;
    n += strips;
    if (n > gSpritesLeft) {
        return 0;
    }
    t2 = py & 0xFF00;
    ty = t2;
    v = py - t2;
    x = dst->x;
    y = dst->y;
    h = dst->h;
    if (left) {
        PUT_STRIP(left);
    }
    for (; i > 0; i--) {
        if (u >= 256) {
            PUT_TEXTURE_PAGE();
            tx += 256;
            u = 0;
        }
        PUT_STRIP(32);
    }
    if (right) {
        if (u >= 256) {
            PUT_TEXTURE_PAGE();
            tx += 256;
            u = 0;
        }
        PUT_STRIP(right);
    }
    PUT_TEXTURE_PAGE();
    return 1;
}

s32 InitPads(void) {
    InitPAD(&gPadBuffers[0], 0x10, &gPadBuffers[1], 0x10);
    StartPAD();
    ChangeClearPAD(0);
    return 0;
}

u32 ReadPads(void) {
    u16 pad[2];
    u8 on[8];
    PadBuffer *s;
    s32 i, j;
    u16 b;

    for (s = gPadBuffers, i = 0; i < 2; i++, s++) {
        if (s->status == 0) {
            b = ~(s->buttons0 << 8 | s->buttons1);
            switch (s->id) {
            case 0x41: /* digital pad */
                pad[i] = b;
                break;
            case 0x23: /* neGcon */
                for (j = 0; j < 4; j++) {
                    on[j] = s->analog[j] > 0x80;
                }
                pad[i] = b & 0xF838;
                if (on[1]) {
                    pad[i] |= 0x40;
                }
                if (on[2]) {
                    pad[i] |= 0x80;
                }
                if (on[3]) {
                    pad[i] |= 4;
                }
                break;
            default:
                pad[i] = 0;
                break;
            }
        } else {
            pad[i] = 0;
        }
    }
    return pad[1] << 16 | pad[0];
}

void InitCd(void) {
    CdInit(0);
    CdSetDebug(0);
    gExeSectorsLeft = 0;
}

s32 FindFile(CdlFILE *file, char *path) {
    return CdSearchFile(file, path) != 0;
}

s32 StartFileRead(CdlFILE *file, s32 dst) {
    s32 r;

    if (CdControl(2, file, 0) != 0) {
        r = CdRead((file->size + 0x7FF) >> 11, dst, 0x80);
    } else {
        r = 0;
    }
    return r;
}

void GetReadStatus(void) {
    CdReadSync(1, 0);
}

/* Starts reading a PS-X EXE. The callbacks below do the rest, one sector at a time. */
s32 StartExeLoad(CdlFILE *file) {
    u8 mode[4];

    gExeSectorsLeft = (file->size + 0x7FF) >> 11;
    printf("Load start [%s]\n", file->name);
    printf("Sectors %d\n", gExeSectorsLeft);
    printf("EXE_HEADER at $%08x\n", &gExeHeader);
    printf(" EXE_EXEC  at $%08x\n", &gExeHeader.exec);
    mode[0] = 0x80;
    if (CdControl(0xE, mode, 0) == 0) {
        gExeSectorsLeft = 0;
        return 1;
    }
    if (CdControl(6, file, 0) == 0) {
        gExeSectorsLeft = 0;
        return 2;
    }
    gOldReadyCallback = CdReadyCallback(ExeHeaderReady);
    gExeSectorsLeft = (file->size + 0x7FF) >> 11;
    return 0;
}

s32 GetExeSectorsLeft(void) {
    return gExeSectorsLeft;
}

void ExeHeaderReady(void) {
    CdReadyCallback(ExeSectorReady);
    gOldDataCallback = CdDataCallback(ExeHeaderDone);
    CdGetSector(&gExeHeader, 0x200);
}

void ExeHeaderDone(void) {
    CdDataCallback(gOldDataCallback);
    gExeDest = (u8 *) gExeHeader.exec.t_addr;
    gExeSectorsLeft = (gExeHeader.exec.t_size + 0x7FF) >> 11;
}

void ExeSectorReady(void) {
    u8 mode[8];

    CdGetSector(gExeDest, 0x200);
    gExeDest += 0x800;
    if (--gExeSectorsLeft <= 0) {
        mode[0] = 0;
        CdControl(0xE, mode, 0);
        CdReadyCallback(gOldReadyCallback);
        CdControl(9, 0, 0);
        printf("First CdReadyCallback == $%08x\n", gOldReadyCallback);
        printf("First CdDataCallback  == $%08x\n", gOldDataCallback);
    }
}

/* Copies ExecStub out of the way of TEKKEN.EXE and runs it there. It never comes back. */
void LaunchTekken(void) {
    u8 mode[8];
    u32 *src, *dst;

    printf("CD-ROM mode reset ...");
    mode[0] = 0x80;
    CdControlB(0xE, mode, 0);
    printf(gEndText);
    SsEnd();
    StopPAD();
    StopCallback();
    ResetCallback();
    gExeHeader.exec.s_addr = 0x801FFF00;
    gExeHeader.exec.s_size = 0;
    printf("Byebye from GALAGA.\n\n");
    printf("Create execute prosess.\n");
    printf("Src $%08x - $%08x\n", ExecStub, SendGpuCommand);
    printf("Dst $%08x\n", 0x80140400);
    for (src = (u32 *) ExecStub, dst = (u32 *) 0x80140400; src < (u32 *) SendGpuCommand; ) {
        *dst++ = *src++;
    }
    EnterCriticalSection();
    ((void (*)()) 0x80140400)(&gExeHeader.exec);
}
