#include "common.h"

typedef struct { u32 addr : 24; u32 count : 8; } UploadTag;
typedef struct { s32 a[4]; } Upload;

s32 printf();
extern UploadTag *gSmokeFrame;
extern UploadTag * gSmokeReplayFrame;
extern UploadTag gSmokeFrames[];

void StartSmokeReplay(frames) s16 frames; {
    if (frames < 0 || frames >= 300) {
        printf("Error! in hrsmkrp.c line:%d\nreplay frame too large.(%d)\n", 158, frames);
    }
    gSmokeReplayFrame = gSmokeFrame - frames;
    if (gSmokeReplayFrame - gSmokeFrames < 0) {
        gSmokeReplayFrame += 300;
    }
}

INCLUDE_RODATA("asm/nonmatchings/hrsmkrp", D_800174AC);

s32 StartSmoke();
s32 DrawSmoke();
extern UploadTag *gSmokeReplayFrame;
extern UploadTag gSmokeFrames[];
extern Upload gSmokeLog[];

void ReplaySmoke(step) s16 step; {
    if (step != 0) {
        Upload *p = (Upload *) ((*(s32 *) gSmokeReplayFrame & 0xFFFFFF) | ((s32) gSmokeLog & 0xFF000000));
        s16 n = gSmokeReplayFrame->count;
        while (n > 0) {
            StartSmoke(p);
            p++;
            if ((u32) (p - gSmokeLog) >= 10) { p = gSmokeLog; }
            n--;
        }
        gSmokeReplayFrame++;
        if ((u32) (gSmokeReplayFrame - gSmokeFrames) >= 300) gSmokeReplayFrame = gSmokeFrames;
    }
    DrawSmoke(step);
}

extern s16 D_800174BC[];
extern s16 *gShakePtr;
extern s16 gShakeOn;

void InitCameraShake(void) {
    gShakePtr = &D_800174BC;
    gShakeOn = 0;
}

extern s32 gShakes[];

void StartCameraShake(s16 id) {
    gShakeOn = 1;
    *(s32 *) &gShakePtr = ((s32 *) gShakes)[id];
}

typedef struct { s32 v[9]; } Ang;
extern Ang gCamera;
extern s16 gSinTable[];
extern s16 gCosTable[];
extern s16 gCameraPitchSin;
extern s16 gCameraPitchCos;

void UpdateCameraShake(void) {
    s16 d;
    s32 unused[2];

    if (gShakeOn != 0) {
        d = *gShakePtr;
        gShakePtr++;
        if (d == -0x8000) {
            gShakePtr = D_800174BC;
            gShakeOn = 0;
            d = 0;
        }
        gCamera.v[0] += d;
        gCameraPitchSin = gSinTable[gCamera.v[0] & 0xFFF];
        gCameraPitchCos = gCosTable[gCamera.v[0] & 0xFFF];
    }
}

extern s32 D_800B7C8C;
extern s32 D_8012733C;
extern s32 D_801273B0;

void func_8005F344(void) {
    D_8012733C = 0;
    D_801273B0 = 0;
    D_800B7C8C = 0;
}

void func_8005F364(s32 now) {
    s32 old = D_800B7C8C;

    D_800B7C8C = D_8012733C = now;
    D_801273B0 = (now ^ old) & now;
}

INCLUDE_RODATA("asm/nonmatchings/hrsmkrp", D_800174BC);

extern s32 gRandSeed;

void SeedRandom(void) {
    s32 *p = (s32 *) 0x1F800000;
    s32 sum;
    s16 i;

    for (i = 0; i < 0x100; i++, p++) {
        sum += *p;
    }
    printf("rand seed:%08lx\n", sum);
    srand(sum);
    gRandSeed = sum;
}

typedef struct { s32 m[5]; s32 t[3]; } Mtx;
extern Mtx GsWSMATRIX;

void SetObjectPosition(s32 x, s32 y, s32 z) {
    Mtx m;

    gte_apply_matrixl(&GsWSMATRIX, x, y, z, &m.t[0], &m.t[1], &m.t[2]);
    m.t[0] += GsWSMATRIX.t[0];
    m.t[1] += GsWSMATRIX.t[1];
    m.t[2] += GsWSMATRIX.t[2];
    SetRotMatrix(&GsWSMATRIX);
    SetTransMatrix(&m);
}
