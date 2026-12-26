#include "common.h"

extern s16 gLoadedStage;
extern u8 gWorkBuffer[];
extern u8 gStageData[];

void LoadStage(n) s16 n; {
    s32 i;
    u32 size;
    s32 *t;

retry:
    ResetGraph(1);
    if (gLoadedStage != n) {
        gLoadedStage = n;
        n = (s16) abs(n) % 11;
        printf("stage %d\n", n);
        size = LoadStageArchive(n, gWorkBuffer);
        if (size > 0x31B50) {
            printf("Error! in hrfbini.c line:%d\npcread buffer over (%d)\n", 0x28, size);
        }
        LoadStageTims(((s32 *) gWorkBuffer)[10] + gWorkBuffer);
        for (i = 0; i < 0x30E4; i++) {
            gStageData[i] = gWorkBuffer[i];
        }
        t = (s32 *) gStageData;
        for (i = 0; i < 11; i++) {
            if ((u32) t[i] < (u32) gStageData) {
                t[i] += (s32) gStageData;
            }
        }
    } else {
        printf("BG pic not over written. skip.\n");
    }
    if (InitField(n) < 0 || InitBackground(n) < 0) {
        ForgetLoadedStage();
        goto retry;
    }
}

typedef struct { u8 b[0x28]; } Poly;
extern Poly gFieldPolys[2][168];
extern s32 gFieldModel[];

void InitFieldPolys(void) {
    s16 i, j;

    ResetGraph(1);
    GsMapModelingData(gFieldModel);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 168; j++) {
            Poly *p = &gFieldPolys[i][j];

            SetPolyFT4(p);
            SetSemiTrans(p, 0);
            SetShadeTex(p, 1);
        }
    }
}
