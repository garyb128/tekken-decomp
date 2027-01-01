#include "common.h"

s32 GsClearOt();
s32 GsInitVcount();
s32 SetSp();
s32 VSync();
void UpdateBootMode();
void func_80044D5C();
void func_80044D6C();
void func_80044D74();
void func_80044D7C();
void func_80044D9C();
s32 InitPads();
s32 ReadPads();
s32 InitSound();
s32 UpdateSound();
s32 LoadCommonVabs();
s32 InitGraphics();
s32 BeginDebugFrame();
s32 InitFieldPolys();
s32 GetStackPointer();
s32 SeedRandom();
s32 InitImageQueue();
s32 FlushImageQueue();
s32 SetPrimBuffer();
s32 ClearScreenTop();
s32 jprint();
s32 SetTitleEntry();
s32 UpdateTitleMode();
s32 UpdateMenuMode();
s32 UpdateFightMode();
s32 UpdateDemoMode();
s32 ForgetCreditsTextures();
s32 UpdateEndingMode();
s32 InitRankings();
s32 UpdateRankingMode();
s32 ClearVersusRecords();
s32 InitOptions();
s32 UpdateOptionMode();
s32 func_80072F00();
s32 ResetGraph();
s32 InitCd();
s32 PlayMovie();
s32 UpdateCd();
s32 printf();
s32 DecDCTReset();
s32 AddPrims();
s32 GsSortClear();
s32 GsSetWorkBase();
s32 GsDrawOt();
s32 GsGetActiveBuff();
s32 GsSwapDispBuff();
extern u32 gRandSeed;
typedef struct { u8 p[0x18DA8]; } Work;
extern Work gWorkBuffer[];
typedef struct { s32 length; s32 *org; u8 p8[0xC]; } Ot;
extern Ot *gOt;
extern s16 gScreenY;
extern s32 *gOverlayOt;
extern s16 gFighters;
extern s16 gFighter2;
extern Ot gOts[];
extern s16 gDemoMode;
extern s16 gCreditsUsed;
extern s16 gCreditUsed2;
extern s32 gActiveBuffer;
extern s16 gPlayerJoined;
extern s16 gPlayer2Joined;
extern s16 gGameMode;
extern s16 gModeStep;
extern u16 gFrameCount;

void main(void) {
    SetSp(0x803FFFF0);
    SetSp(0x801FFF00);
    printf("SP = %08lx\n", GetStackPointer());
    gFighters = 0;
    gFighter2 = 1;
    ((s32 (*)()) func_80044D5C)();
    InitCd();
    InitOptions();
    DecDCTReset(0);
    InitGraphics();
    InitPads();
    func_80072F00();
    InitImageQueue();
    InitSound();
    LoadCommonVabs();
    ClearScreenTop();
    gGameMode = 0;
    gModeStep = 0;
    gFrameCount = 0;
    gPlayer2Joined = 0;
    gPlayerJoined = 0;
    gCreditUsed2 = 0;
    gCreditsUsed = 0;
    gDemoMode = 1;
    ClearVersusRecords();
    SetTitleEntry(0);
    gOt = gOts;
    ((s32 (*)()) func_80044D6C)();
    GsInitVcount();
    gActiveBuffer = GsGetActiveBuff();
    GsSetWorkBase(&gWorkBuffer[gActiveBuffer]);
    SetPrimBuffer(gActiveBuffer);
    GsClearOt(0, 0, gOt);
    GsSortClear(0, 0, 0, gOt);
    InitRankings();
    ForgetCreditsTextures();
    SeedRandom();
    InitFieldPolys();
    while (1) {
        gRandSeed = (gRandSeed + 1) * 0x10DCD;
        UpdateSound();
        VSync(0);
        if (PlayMovie() != 0) {
            continue;
        }
        ((s32 (*)()) func_80044D7C)();
        gFrameCount += 1;
        ResetGraph(1);
        GsSwapDispBuff();
        FlushImageQueue();
        GsDrawOt(gOt);
        ReadPads();
        gActiveBuffer = GsGetActiveBuff();
        gScreenY = gActiveBuffer == 0 ? 0xF0 : 0;
        gOt = &gOts[gActiveBuffer];
        GsSetWorkBase(&gWorkBuffer[gActiveBuffer]);
        SetPrimBuffer(gActiveBuffer);
        GsClearOt(0, 0, gOt);
        ((s32 (*)()) func_80044D9C)();
        BeginDebugFrame();
        UpdateCd();
        switch (gGameMode) {
        case 0:
            ((s32 (*)()) UpdateBootMode)();
            break;
        case 1:
            UpdateTitleMode();
            break;
        case 2:
            UpdateDemoMode();
            break;
        case 3:
            UpdateRankingMode();
            break;
        case 4:
            UpdateMenuMode();
            break;
        case 5:
            UpdateFightMode();
            break;
        case 6:
            UpdateEndingMode();
            break;
        case 7:
            break;
        case 8:
            UpdateOptionMode();
            break;
        default:
            jprint("%h%vModeError%2x\0\0\0\0Waiting New Load\n", 2, 2, gGameMode);
            break;
        }
        ((s32 (*)()) func_80044D74)(gOt);
        AddPrims(gOt->org + 8, gOverlayOt, gOverlayOt + 8);
    }
}

extern s16 gBootTimer;
extern s16 gGameMode;
extern s16 gModeStep;

void UpdateBootMode(void) {
    s32 unused;

    switch (gModeStep) {
    case 0:
        gModeStep++;
        gBootTimer = 0;
        break;
    case 1:
        if (gBootTimer++ >= 0) {
            gModeStep++;
        }
        break;
    case 2:
        gGameMode = 1;
        gModeStep = 0;
        break;
    }
}

void func_80044D5C(void) {
}

void func_80044D64(void) {
}

void func_80044D6C(void) {
}

void func_80044D74(void) {
}

void func_80044D7C(void) {
}

void func_80044D84(void) {
}

void func_80044D8C(void) {
}

void func_80044D94(void) {
}

void func_80044D9C(void) {
}

void func_80044DA4(void) {
}

void func_80044DAC(void) {
}

s32 VSync();

void WaitVSyncs(s32 count) {
    s32 pad[2];
    s32 i;

    i = 0;
    if (count > 0) {
        do {
            VSync(0);
            i += 1;
        } while (i < count);
    }
}

void BlinkPostLed(s32 count) {
    s32 pad[2];
    s32 i;

    i = 0;
    if (count > 0) {
        do {
            VSync(0);
            *(s8 *)0x1F802041 = 0;
            VSync(0);
            i += 1;
            *(s8 *)0x1F802041 = 0xF;
        } while (i < count);
    }
}

void ShowPostHex(s32 value) {
    s32 shift;

    ((s32 (*)()) BlinkPostLed)(0x78);
    for (shift = 28; shift >= 0; shift -= 4) {
        *(s8 *)0x1F802041 = (value >> shift) & 0xF;
        ((s32 (*)()) WaitVSyncs)(0x78);
        ((s32 (*)()) BlinkPostLed)(0x1E);
    }
}

extern s32 gPostLedCount;

/* Lights one bit of the POST debug display port (0x1F802041), sweeping back and forth. */
void SweepPostLed(void) {
    s32 n = gPostLedCount++;
    s32 i = (n >> 2) & 7;

    if (i >= 4) {
        *(u8 *)0x1F802041 = 1 << (7 - i);
    } else {
        *(u8 *)0x1F802041 = 1 << i;
    }
}

extern s16 gSinTable[];

s16 SinQ15(u32 angle) {
    s32 v = gSinTable[(angle >> 4) & 0xFFF];

    if (v > 0xFFF) {
        v = 0xFFF;
    }
    if (v < -0xFFF) {
        v = -0xFFF;
    }
    return v << 3;
}

extern s16 gCosTable[];

s16 CosQ15(u32 angle) {
    s32 v = gCosTable[(angle >> 4) & 0xFFF];

    if (v > 0xFFF) {
        v = 0xFFF;
    }
    if (v < -0xFFF) {
        v = -0xFFF;
    }
    return v << 3;
}

u16 Atan2_16(x, y) u16 x; s16 y; {
    s16 ax, ay;
    u16 r;

    ax = x;
    ay = y;
    if ((s16) x < 0) {
        s32 t = x;
        t = -t;
        ax = t;
    }
    if ((s16) y < 0) {
        s32 t = (u16) y;
        t = -t;
        ay = t;
    }
    if ((u16) ax == (u16) ay) {
        r = 0x200;
    } else if ((u16) ay < (u16) ax) {
        r = Arctan((u32) ((u16) ay << 12) / (u16) ax);
    } else {
        r = 0x400 - Arctan((u32) ((u16) ax << 12) / (u16) ay);
    }
    r = r * 16;
    if ((s16) x >= 0 && (s16) y >= 0) {
        return r;
    } else if ((s16) x >= 0 && (s16) y < 0) {
        return ~r;
    } else if ((s16) x < 0 && (s16) y >= 0) {
        return 0x7FFF - r;
    } else {
        return r + 0x8000;
    }

}

u32 IntSqrt(u32 n) {
    u32 b = 1;
    u32 a;

    if (n == 0) {
        return 0;
    }
    a = n;
    while (b < a) {
        b <<= 1;
        a >>= 1;
    }
    do {
        a = b;
        b = (n / a + a) >> 1;
    } while (b < a);
    return a;
}
