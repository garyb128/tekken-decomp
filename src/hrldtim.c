#include "common.h"
#include "fighter.h"

s32 DecompressNlz();
s32 printf();

void DecompressTim(u32 *src, u8 *dst) {
    if (DecompressNlz(src, dst) >= 0x4E21) {
        printf("Error! in hrldtim.c line:%d\nTIM file size is too large :srcp=[0x%08lx]\n", 0x13, src);
    }
}

s32 OpenTIM();
s32 ReadTIM();
s32 ResetGraph();
s32 DrawSync();
s32 LoadImage();
extern s32 sLoadTimError;

typedef struct { u32 mode; s16 *crect; u32 *caddr; s16 *prect; u32 *paddr; u32 pad[5001]; } TimImage;

void LoadTimsAt(u32 *tim, s16 *offset) {
    TimImage image;
    s32 i;

    ResetGraph(1);
    for (i = 0; *tim == 0x10; i++) {
        if (OpenTIM(tim) == -1) {
            printf(&sLoadTimError, 0x30, i);
        }
        ReadTIM(&image);
        image.crect[0] += offset[0];
        image.crect[1] += offset[1];
        tim += 2;
        LoadImage(image.crect, image.caddr);
        DrawSync(0);
        image.prect[0] += offset[2];
        image.prect[1] += offset[3];
        LoadImage(image.prect, image.paddr);
        DrawSync(0);
        tim += *tim >> 2;
        tim += *tim >> 2;
    }
}

extern RECT gStageTimRect;

void LoadStageTims(s32 arc) {
    RECT rect = gStageTimRect;

    ((s32 (*)()) LoadTimsAt)(arc, &rect);
}

typedef struct { u32 r : 5, g : 5, b : 5, p : 1; } Cl;
typedef union { Cl c; u16 h; u32 w; } Cu;
extern u8 gEffectTintOn;

void LoadTintedTims(p, pos, mul, dark) u32 *p; s16 *pos; s16 *mul; s16 dark; {
    TIM_IMAGE tim;
    u8 buf[20000];
    Cu c;
    s16 idx;
    u16 y0;
    s16 row, first;
    u16 x0, x, y;
    s16 n, w, h;
    s32 r, g, b;
    u16 *q;

    ResetGraph(1);
    if (gEffectTintOn == 0) {
        dark = 0;
    }
    DecompressTim(p, buf);
    p = (u32 *) buf;
    x0 = pos[2];
    idx = 0;
    row = 0;
    y0 = pos[3];
    n = 0;
    first = 1;
    x = x0;
    y = y0;
    while (*p == 0x10) {
        if (OpenTIM(p) == -1) {
            printf((const char *) &sLoadTimError, 0x92, idx);
        }
        ReadTIM(&tim);
        if (first == 1) {
            first = 0;
            q = (u16 *) tim.caddr;
            for (h = tim.crect->h; h > 0; h--) {
                for (w = tim.crect->w; w > 0; w--, q++) {
                    if (*q != 0) {
                        (&c)->h = *q;
                        r = (&c)->c.r * mul[0] / 128;
                        if (r > 31) {
                            r = 31;
                        }
                        g = (&c)->c.g * mul[1] / 128;
                        if (g > 31) {
                            g = 31;
                        }
                        b = (&c)->c.b * mul[2] / 128;
                        if (b > 31) {
                            b = 31;
                        }
                        (&c)->c.r = r;
                        (&c)->c.g = g;
                        (&c)->c.b = b;
                        if (dark) {
                            (&c)->c.r = g * 192 / 128;
                            (&c)->c.g = r + 24;
                            (&c)->c.b = b;
                        }
                        if (!((&c)->w & 0x7FFF)) {
                            (&c)->c.b = 1;
                        }
                        *q = (&c)->h;
                    }
                }
            }
            tim.crect->x = pos[0];
            tim.crect->y = pos[1];
            LoadImage(tim.crect, tim.caddr);
            DrawSync(0);
        }
        tim.prect->x = x;
        tim.prect->y = y;
        LoadImage(tim.prect, tim.paddr);
        DrawSync(0);
        x += tim.prect->w;
        n++;
        if (n >= 16) {
            row++;
            y += tim.prect->h;
            if (row >= 2) {
                row = 0;
                x0 += 0x80;
                y = y0;
            }
            n = 0;
            x = x0;
        }
        p += 2;
        p += *p / 4;
        p += *p / 4;
        idx++;
    }
}

extern s16 gFrontCameraAngle;
extern u32 gRandSeed;

void StartFrontCamera(void) {
    gRandSeed = (gRandSeed + 1) * 0x10DCD;
    gFrontCameraAngle = (gRandSeed >> 22) - 0x200;
}

typedef struct { s32 x, y, z, tx, ty, tz, a, b; } View;
extern const s16 gCosTable[];
extern const s16 gSinTable[];

void UpdateFrontCamera(Fighter *p) {
    View v;
    s32 c;
    s16 s;
    s32 a, b;
    s32 unused[2];

    v.tx = p->rootX;
    v.ty = -700;
    v.tz = p->rootZ;
    b = (u16) gFrontCameraAngle + 0x400;
    a = (b - p->rotY / 16) & 0xFFF;
    c = gCosTable[a];
    s = gSinTable[a];
    v.x = c * 4000 / 4096 + v.tx;
    v.y = -700;
    v.z = s * 4000 / 4096 + v.tz;
    v.a = 0;
    v.b = 0;
    SetCameraLookAt(&v);
}

s32 SetCamera();

void SetOverheadCamera(Fighter *p) {
    s32 camera[10];

    camera[1] = 0x800 - p->rotY / 16;
    camera[0] = 0x400;
    camera[2] = 0;
    camera[5] = p->rootX;
    camera[6] = -8000;
    camera[7] = p->rootZ;
    SetCamera(camera);
}

INCLUDE_RODATA("asm/nonmatchings/hrldtim", sLoadTimError);
