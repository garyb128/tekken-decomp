#include "common.h"

typedef struct { s16 x; s32 y, z; } Snow;
extern Snow gSnow[];
extern TILE gSnowTiles[2][100];
extern u32 gRandSeed;

typedef struct { u8 r, g, b, cd; } Rgb4;
typedef struct { u16 num; u8 p2[6]; s16 scrollX, horizon, gradientY, gradientHeight; Rgb4 c10, c14; s16 groundY, groundHeight; u8 p1C[4]; Rgb4 c20, c24; u16 effect; } BgHead;
typedef struct { u16 uv, clut, tpage; } Cell;
typedef struct { s32 distance; s16 startX, f6; s32 scroll; s16 y, w; u16 h; s16 columns; s16 n; s16 f16; Cell *map; u8 *columnMap; SPRT *sp[2]; DR_MODE *dm[2]; } BgSu;
typedef struct { s32 f0, f4; Cell *map; u8 *columnMap; SPRT *sp[2]; DR_MODE *dm[2]; BgSu *su; BgHead *head; } BgFile;
extern BgFile gStageData;
extern BgSu *gBgLayers;
extern s32 gBgCameraX;
extern s32 gBgCameraZ;
extern s16 gBgLayerCount;
extern s16 gBgHorizon;
extern s16 gBgGradientY;
extern s16 gBgGradientHeight;
extern Rgb4 gBgSkyColor;
extern Rgb4 gBgHorizonColor;
extern s16 gBgGroundY;
extern s16 gBgGroundHeight;
extern s16 gBgEffect;
extern s32 gBgFadeLength;
extern s32 gBgFadeTime;
extern Rgb4 gBgFadeSkyColor;
extern Rgb4 gBgFadeHorizonColor;
extern Rgb4 gBgFadeGroundFrom;
extern Rgb4 gBgFadeGroundTo;
extern s16 D_800B7BF4;
extern s16 gBgFadeShift;
extern Rgb4 gBgInitSkyColor;
extern Rgb4 gBgInitHorizonColor;
extern Rgb4 gBgInitGroundFrom;
extern Rgb4 gBgInitGroundTo;
extern TILE gBgSkyTiles[];
extern POLY_G4 gBgSkyGradients[];
extern POLY_G4 gBgGroundGradients[];
extern s32 gCameraX;
extern s32 gCameraZ;
s32 printf();

s32 InitBackground(void) {
    BgHead *hd = gStageData.head;
    BgSu *su;
    s16 i, j, k, n;
    Rgb4 ca, cb, cc, cd;

    { s32 two = 2; gBgHorizon = hd->horizon / two; }
    gBgLayers = gStageData.su;
    gBgLayerCount = hd->num;
    if (gBgLayerCount >= 0x10) {
        printf("Error! in hrbg.c line:%d\nBG su too large.(%d)\n", 0x4A, gBgLayerCount);
        return -1;
    }
    gBgEffect = hd->effect;
    ResetGraph(1);
    su = gBgLayers;
    for (i = 0; i < gBgLayerCount; i++, su++) {
        if ((u32) su->map < (u32) &gStageData) {
            su->map = (u32) su->map + gStageData.map;
        }
        if ((u32) su->columnMap < (u32) &gStageData) {
            su->columnMap = (u32) su->columnMap + gStageData.columnMap;
        }
        for (j = 0; j < 2; j++) {
            if ((u32) su->sp[j] < (u32) &gStageData) {
                su->sp[j] = (u32) su->sp[j] + gStageData.sp[j];
            }
            if ((u32) su->dm[j] < (u32) &gStageData) {
                su->dm[j] = (u32) su->dm[j] + gStageData.dm[j];
            }
        }
        su->scroll = (su->startX + hd->scrollX) << 12;
        if (su->w < 0x20) {
            printf("Error! in hrbg.c line:%d\nBG sprt cell width too small!(%d)\n", 0x70, su->w);
            return -1;
        }
        if (su->w > 0x40) {
            printf("Error! in hrbg.c line:%d\nBG sprt cell width too large!(%d)\n", 0x74, su->w);
            return -1;
        }
        for (j = 0; j < 2; j++) {
            SPRT *p = su->sp[j];
            for (k = 0; k < su->n; k++, p++) {
                SetSprt(p);
                if (gBgEffect == 1 && i == 0) {
                    SetSemiTrans(p, 1);
                } else {
                    SetSemiTrans(p, 0);
                }
                SetShadeTex(p, 1);
                p->h = su->h;
                SetDrawMode(&su->dm[j][k], 0, 0, 0, 0);
            }
        }
    }
    { s32 two = 2;
    gBgGradientY = hd->gradientY / two;
    gBgGradientHeight = hd->gradientHeight / two;
    gBgGroundY = hd->groundY / two;
    gBgGroundHeight = hd->groundHeight / two; }
    gBgSkyColor = hd->c10;
    gBgHorizonColor = hd->c14;
    for (n = 0; n < 2; n++) {
        TILE *t = &gBgSkyTiles[n];
        POLY_G4 *q, *q2;
        func_8007D820(t);
        t->w = 0x200;
        t->h = 0;
        t->r0 = gBgSkyColor.r;
        t->g0 = gBgSkyColor.g;
        t->b0 = gBgSkyColor.b;
        t->x0 = 0;
        t->y0 = 0;
        q = &gBgSkyGradients[n];
        SetPolyG4(q);
        q->r0 = gBgSkyColor.r;
        q->g0 = gBgSkyColor.g;
        q->b0 = gBgSkyColor.b;
        q->r1 = gBgSkyColor.r;
        q->g1 = gBgSkyColor.g;
        q->b1 = gBgSkyColor.b;
        q->r2 = gBgHorizonColor.r;
        q->g2 = gBgHorizonColor.g;
        q->b2 = gBgHorizonColor.b;
        q->r3 = gBgHorizonColor.r;
        q->g3 = gBgHorizonColor.g;
        q->b3 = gBgHorizonColor.b;
        q2 = &gBgGroundGradients[n];
        SetPolyG4(q2);
        q2->r0 = hd->c20.r;
        q2->g0 = hd->c20.g;
        q2->b0 = hd->c20.b;
        q2->r1 = hd->c20.r;
        q2->g1 = hd->c20.g;
        q2->b1 = hd->c20.b;
        q2->r2 = hd->c24.r;
        q2->g2 = hd->c24.g;
        q2->b2 = hd->c24.b;
        q2->r3 = hd->c24.r;
        q2->g3 = hd->c24.g;
        q2->b3 = hd->c24.b;
        gBgGroundGradients[n].x0 = q2->x2 = 0;
        gBgGroundGradients[n].x1 = q2->x3 = 0x200;
    }
    gBgCameraX = gCameraX;
    gBgCameraZ = gCameraZ;
    switch (gBgEffect) {
    case 0:
        return 0;
    case 1: {
        ca = gBgInitSkyColor;
        cb = gBgInitHorizonColor;
        cc = gBgInitGroundFrom;
        cd = gBgInitGroundTo;
        gBgFadeTime = 0;
        gBgFadeLength = 1800;
        gBgFadeSkyColor = ca;
        gBgFadeHorizonColor = cb;
        gBgFadeGroundFrom = cc;
        gBgFadeGroundTo = cd;
        D_800B7BF4 = 0;
        gBgFadeShift = 0;
        break; }
    case 2:
        InitSnow();
        break;
    case 3:
        InitScreenCopy();
        break;
    default:
        printf("Error! in hrbg.c line:%d\nBG effect init error!(efct no = %d)\n", 0xE7, gBgEffect);
        return -1;
        break;
    }
    return 0;

}

typedef struct { u32 addr : 24; u32 len : 8; } PTag;
typedef struct { s32 f0; u32 *ot; } Draw;
extern Draw *gOt;
typedef struct { s32 rx, ry, rz; s32 pad[7]; } CamAng;
extern CamAng gCamera;
extern s32 gCameraY;
extern s16 gSinTable[], gCosTable[];
extern s16 gCameraPitchSin, gCameraPitchCos;
extern s16 gBgSwayAngle;
extern s16 gScreenY;
extern s32 gActiveBuffer;
extern TILE gBackgroundTiles[];
s32 GetCameraPitch();
s32 IsRoundCamera();
void DrawSnow();
void DrawScreenCopy();

#define SIN(t) gSinTable[(t) & 0xFFF]
#define COS(t) gSinTable[((t) & 0xFFF) + 0x400]
#define ADDPRIM(ot, p) { ((PTag *) (p))->addr = ((PTag *) (ot))->addr; ((PTag *) (ot))->addr = (u32) (p); }
#define WRAP(a) (!((a) & 0x800) ? (a) & 0xFFF : ((a) & 0xFFF) - 0x1000)
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define FADE(a, b) ((a) + ((b) - (a)) * gBgFadeTime / gBgFadeLength)
#define RGB0(p, c) { (p).r0 = (c).r; (p).g0 = (c).g; (p).b0 = (c).b; }
#define RGB1(p, c) { (p).r1 = (c).r; (p).g1 = (c).g; (p).b1 = (c).b; }
#define RGB2(p, c) { (p).r2 = (c).r; (p).g2 = (c).g; (p).b2 = (c).b; }
#define RGB3(p, c) { (p).r3 = (c).r; (p).g3 = (c).g; (p).b3 = (c).b; }

/* Scroll and draw the stage background: up to 16 sprite layers, then the sky and ground fills. */
void DrawBackgroundLayers(void) {
    u32 *ot = gOt->ot + 0x3FF;
    s16 a, b;
    s32 sx, sy;
    s32 move;
    s16 sn, cs;
    s32 dx, dz;
    s16 shift;
    s16 i;
    BgSu *su;

    if (ABS(WRAP(gCamera.rx)) < 0x200) {
        s32 h, v;

        GetCameraPitch(&a, &b);
        if (b == 0) {
            return;
        }
        h = gBgHorizon;
        v = a * 2560 / 4096 * 955 / b - 120;
        sy = h - v;
    } else {
        sy = WRAP(-gCamera.rx) * 7604 / 4096 + 120 + gBgHorizon;
    }
    sx = -(gCamera.ry & 0xFFF) * 6144 / 4096;
    dx = gCameraX - gBgCameraX;
    dz = gCameraZ - gBgCameraZ;
    sn = SIN(-gCamera.ry);
    cs = gCosTable[-gCamera.ry & 0xFFF];
    move = IsRoundCamera() == 0 ? (cs * dx - sn * dz) * 955 : 0;
    gBgCameraX = gCameraX;
    gBgCameraZ = gCameraZ;
    shift = 0;
    switch (gBgEffect) {
    case 0:
        break;
    case 1: {
        Rgb4 c0, c1, c2;
        s32 unused[50]; /* the original reserves this much stack */

        c0.r = FADE(gBgSkyColor.r, gBgFadeSkyColor.r);
        c0.g = FADE(gBgSkyColor.g, gBgFadeSkyColor.g);
        c0.b = FADE(gBgSkyColor.b, gBgFadeSkyColor.b);
        c1.r = FADE(gBgHorizonColor.r, gBgFadeHorizonColor.r);
        c1.g = FADE(gBgHorizonColor.g, gBgFadeHorizonColor.g);
        c1.b = FADE(gBgHorizonColor.b, gBgFadeHorizonColor.b);
        c2.r = FADE(gBgFadeGroundFrom.r, gBgFadeGroundTo.r);
        c2.g = FADE(gBgFadeGroundFrom.g, gBgFadeGroundTo.g);
        c2.b = FADE(gBgFadeGroundFrom.b, gBgFadeGroundTo.b);
        RGB0(gBgSkyTiles[gActiveBuffer], c0);
        RGB0(gBgSkyGradients[gActiveBuffer], c0);
        RGB1(gBgSkyGradients[gActiveBuffer], c0);
        RGB2(gBgSkyGradients[gActiveBuffer], c1);
        RGB3(gBgSkyGradients[gActiveBuffer], c1);
        RGB0(gBgGroundGradients[gActiveBuffer], c1);
        RGB1(gBgGroundGradients[gActiveBuffer], c1);
        RGB2(gBgGroundGradients[gActiveBuffer], c2);
        RGB3(gBgGroundGradients[gActiveBuffer], c2);
        gBgGroundY = gBgFadeTime * 2 / gBgFadeLength - 14;
        gBgGroundHeight = ABS(gBgGroundY) - 1;
        gBgGradientHeight = ABS(gBgGradientY - gBgGroundY);
        gBgFadeShift = gBgFadeTime * 52 / gBgFadeLength;
        if (gBgFadeShift > 0xF0) {
            gBgFadeShift = 0xF0;
        }
        shift = gBgFadeShift;
        if (++gBgFadeTime >= gBgFadeLength) {
            gBgFadeTime = gBgFadeLength;
        }
        break;
    }
    case 2:
        DrawSnow(sx, sy);
        gCamera.rz = SIN(gBgSwayAngle) * 9 / 4096;
        gCameraPitchSin = SIN(gCamera.rx);
        gCameraPitchCos = COS(gCamera.rx);
        gBgSwayAngle += 11;
        break;
    case 3:
        DrawScreenCopy();
        break;
    default:
        printf("Error! in hrbg.c line:%d\nBG effect No error!(%d)\n", 0x163, gBgEffect);
        break;
    }
    i = gBgLayerCount - 1;
    su = &gBgLayers[i];
    for (; i >= 0; i--, su--) {
        s32 dy = 0;
        s32 k;
        s16 x, col, off, y, y0, px, cnt, rem;
        SPRT *sp;
        DR_MODE *dm;

        if (su->distance >= 0) {
            su->scroll += move / su->distance;
            dy = -gCameraY * 2560 / 4096 * 955 / su->distance;
        }
        k = (sx + su->scroll / 4096) % 0x1800;
        x = k < 0 ? k + 0x1800 : k;
        col = x / su->w;
        off = x % su->w;
        px = -off;
        y = sy - su->h + gScreenY + su->y + dy;
        y0 = y;
        if (i == 0) {
            y0 = shift + y;
        }
        cnt = (0x200 - (su->w - off)) / su->w + 2;
        rem = (0x200 - (su->w - off)) % su->w;
        sp = su->sp[gActiveBuffer];
        dm = su->dm[gActiveBuffer];
        for (; cnt > 0; cnt--, col++, px += su->w) {
            s8 c;

            if (col >= su->columns) {
                col = 0;
            }
            c = su->columnMap[col];
            if (c >= 0) {
                Cell *cell = &su->map[c];

                *(u16 *) &sp->u0 = cell->uv;
                sp->clut = cell->clut;
                if (cnt == 1) {
                    sp->w = rem;
                } else {
                    sp->w = su->w;
                }
                sp->x0 = px;
                sp->y0 = y0;
                *(u16 *) &dm->code[0] = cell->tpage;
                ADDPRIM(ot, sp);
                ADDPRIM(ot, dm);
                sp++;
                dm++;
            }
        }
    }
    if (sy < 0xF0) {
        s16 y = sy + gBgGroundY;
        s16 h;
        POLY_G4 *q;

        if (y < 0) {
            y = 0;
        }
        h = 0xF0 - y;
        if (h > gBgGroundHeight) {
            h = gBgGroundHeight;
        }
        gBackgroundTiles[gActiveBuffer].y0 = y + gScreenY;
        gBackgroundTiles[gActiveBuffer].h = h;
        q = &gBgGroundGradients[gActiveBuffer];
        gBgGroundGradients[gActiveBuffer].y0 = q->y1 = y + gScreenY;
        gBgGroundGradients[gActiveBuffer].y2 = q->y3 = h + (y + gScreenY);
        ADDPRIM(ot, q);
    }
    {
        POLY_G4 *q = &gBgSkyGradients[gActiveBuffer];
        s16 y = sy + gBgGradientY;
        s16 t;

        q->x0 = 0;
        t = y + gScreenY;
        q->y0 = t;
        q->x1 = 0x1FF;
        q->y1 = t;
        q->x2 = 0;
        q->y2 = t + gBgGradientHeight;
        q->x3 = 0x1FF;
        q->y3 = t + gBgGradientHeight;
        ADDPRIM(ot, q);
        t = y - 10;
        if (t > 0) {
            s32 h = t;

            if (h > 0xE6) {
                h = 0xE6;
            }
            gBgSkyTiles[gActiveBuffer].y0 = gScreenY + 10;
            gBgSkyTiles[gActiveBuffer].h = h;
            ADDPRIM(ot, &gBgSkyTiles[gActiveBuffer]);
        }
    }
}

void DrawBackground(void) {
    DrawBackgroundLayers();
}

typedef struct { RECT clip; s16 ofs[2]; RECT tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; u32 dr_env[16]; } DRAWENV;
typedef struct { u32 tag[16]; } DR_ENV;
extern s32 gScreenRestoreEnvs;
extern s32 gScreenCopyEnvs;
extern POLY_FT4 gScreenCopyPolys[2][32];

void InitScreenCopy(void) {
    DRAWENV env;
    s32 i, j, v, x, sy, w, u, k;
    POLY_FT4 *p;

    GetDrawEnv(&env);
    if (env.clip.y < 240) {
        env.clip.y += 240;
    }
    SetDrawEnv(&((DR_ENV *) &gScreenRestoreEnvs)[0], &env);
    env.clip.y -= 240;
    SetDrawEnv(&((DR_ENV *) &gScreenRestoreEnvs)[1], &env);
    env.clip.x = 0x340;
    env.clip.y = 0x80;
    env.clip.w = 0x30;
    env.clip.h = 0x15;
    env.ofs[0] = env.ofs[1] = 0;
    env.tw.x = env.tw.y = env.tw.w = env.tw.h = 0;
    env.dtd = 1;
    env.dfe = 0;
    env.isbg = 0;
    env.r0 = 0;
    env.g0 = 0;
    env.b0 = 0;
    SetDrawEnv(&((DR_ENV *) &gScreenCopyEnvs)[0], &env);
    SetDrawEnv(&((DR_ENV *) &gScreenCopyEnvs)[1], &env);
    for (i = 0; i < 2; i++) {
        s32 y;
        v = 0x14;
        y = (i == 0) * 256;
        if (y) {
            v = 4;
        }
        sy = 0x80;
        x = 0x340;
        p = gScreenCopyPolys[i];
        for (j = 0, u = 0; j < 32; j++, p++, u += 16) {
            SetPolyFT4(p);
            SetSemiTrans(p, 0);
            SetShadeTex(p, 0);
            p->r0 = 0x40;
            p->g0 = 0x40;
            p->b0 = 0x40;
            p->tpage = y / 256 << 4 | 0x100 | u / 64;
            k = u % 64;
            p->u0 = k;
            p->v0 = v;
            p->u1 = k + 15;
            p->v1 = v;
            p->u2 = k;
            p->v2 = v + 219;
            p->u3 = k + 15;
            p->v3 = v + 219;
            w = 1;
            if (!(j & 1)) {
                w = 2;
            }
            p->x0 = x;
            p->y0 = sy;
            p->x1 = x + w;
            p->y1 = sy;
            p->x2 = x;
            p->y2 = sy + 0x15;
            p->x3 = x + w;
            p->y3 = sy + 0x15;
            x += w;
            if (j == 0) {
                AddPrim(&((DR_ENV *) &gScreenCopyEnvs)[i], p);
            } else {
                AddPrim(p - 1, p);
            }
        }
        AddPrim(&gScreenCopyPolys[i][31], &((DR_ENV *) &gScreenRestoreEnvs)[i]);
    }
}

s32 GetDrawEnv();
s32 AddPrims();
extern s32 gScreenCopyEnvs;
extern s32 gScreenRestoreEnvs;

void DrawScreenCopy(void) {
    s16 env[48];
    s32 half;

    GetDrawEnv(env);
    half = env[1] >= 0xF0;
    AddPrims(((s32 *) gOt)[1] + 0x50, (s8 *) &gScreenCopyEnvs + half * 0x40, (s8 *) &gScreenRestoreEnvs + half * 0x40);
}


void InitSnow(void) {
    s16 i, j, w, h;
    Snow *s;
    TILE *p;

    ResetGraph(1);
    for (i = 0; i < 2; i++) {
        s = gSnow;
        p = gSnowTiles[i];
        for (j = 0; j < 100; j++, s++, p++) {
            if (i == 0) {
                s->x = RND() / 128;
                s->y = RND() * 240;
                s->z = RND() * 3 + 0x20000;
            }
            if (s->z <= 0x30000) {
                w = 1;
                h = 1;
            } else if (s->z <= 0x40000) {
                w = 2;
                h = 1;
            } else if (s->z <= 0x50000) {
                w = 2;
                h = 1;
            }
            SetTile(p);
            p->w = w;
            p->h = h;
            p->r0 = 0xFF;
            p->g0 = 0xFF;
            p->b0 = 0xFF;
            if (j > 0) {
                AddPrim(p - 1, p);
            }
        }
    }
    s = gSnow;
    for (j = 0; j < 100; j++) {
        s->z /= 2;
        s++;
    }
}

void DrawSnow(a, b) s16 a; s16 b; {
    u32 seed = gRandSeed;
    s16 i, sx, sy, x, y, k;
    Snow *s;
    TILE *p;

    a %= 512;
    sx = a < 0 ? a + 512 : a;
    b %= 240;
    sy = b < 0 ? b + 240 : b;
    s = gSnow;
    p = gSnowTiles[gActiveBuffer];
    for (i = 0; i < 100; i++, s++, p++) {
        s->y += s->z;
        if (s->y >= 0xF00000) {
            s->y -= 0xF00000;
        }
        seed = (seed + 1) * 0x10DCD;
        if (seed >> 16 < 0x8000) {
            s->x++;
            if (s->x >= 512) {
                s->x -= 512;
            }
        } else {
            s->x--;
            if (s->x < 0) {
                s->x += 512;
            }
        }
        k = s->x - sx;
        x = k < 0 ? k + 512 : k;
        k = sy + s->y / 65536;
        y = k > 240 ? k - 240 : k;
        p->x0 = x;
        p->y0 = y + gScreenY;
    }
    AddPrims(((Draw *) gOt)->ot + 64, gSnowTiles[gActiveBuffer], &gSnowTiles[gActiveBuffer][99]);
    gRandSeed = seed;
}
