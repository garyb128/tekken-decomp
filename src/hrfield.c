#include "common.h"
#include "gte.h"

typedef struct { void *data; s16 f4; } FldHd;
extern FldHd *gFieldHeader;
typedef struct { s32 v, w; } FldTex;
extern FldTex (*gStageData)[10];
extern FldTex (*gFieldMap)[10];
extern s16 gFieldUvs[21][4];
extern u8 gFieldTexIds[10][10];
extern s16 gFieldTexCount;
s32 printf();
#define UV(u, v) ((u) | (v) << 8)
#define H (w / 2)
#define HH ((w / 2) << 8)
#define AH ((w - 1) | (w / 2) << 8)
#define BH ((w / 2) | (w - 1) << 8)

s32 InitField(void) {
    s32 tbl[10];
    s32 q;
    s16 n;
    s16 i, j, k, hit;
    s16 w;
    s16 tl1, tr1, bl1, br1, t1;
    u16 tl2, tr2, bl2, br2, t2;
    u16 tl3, tr3, bl3, br3, t3;
    u16 T, R, B, C;
    u16 L;
    s32 v;
    s32 t2c;
    n = 0;
    w = gFieldHeader->f4;
    gFieldHeader->data = gStageData;
    gFieldMap = gStageData;
    tl1 = 0;
    tr1 = w - 1;
    bl1 = (w - 1) << 8;
    br1 = (w - 1) | (w - 1) << 8;
    gFieldUvs[0][0] = tl1;
    gFieldUvs[0][1] = tr1;
    gFieldUvs[0][2] = bl1;
    gFieldUvs[0][3] = br1;
    t1 = bl1;
    bl1 = br1;
    br1 = tr1;
    tr1 = tl1;
    tl1 = t1;
    gFieldUvs[1][0] = tl1;
    gFieldUvs[1][1] = tr1;
    gFieldUvs[1][2] = bl1;
    gFieldUvs[1][3] = br1;
    t1 = bl1;
    bl1 = br1;
    br1 = tr1;
    tr1 = tl1;
    tl1 = t1;
    gFieldUvs[2][0] = tl1;
    gFieldUvs[2][1] = tr1;
    gFieldUvs[2][2] = bl1;
    gFieldUvs[2][3] = br1;
    C = (w / 2) | (w / 2) << 8;
    tl2 = 0;
    tr2 = w - 1;
    bl2 = (w - 1) << 8;
    br2 = (w - 1) | (w - 1) << 8;
    gFieldUvs[3][0] = tl2;
    gFieldUvs[3][1] = C;
    gFieldUvs[3][2] = bl2;
    gFieldUvs[3][3] = br2;
    gFieldUvs[4][0] = tl2;
    gFieldUvs[4][1] = tr2;
    gFieldUvs[4][2] = C;
    gFieldUvs[4][3] = br2;
    t2 = bl2;
    bl2 = br2;
    br2 = tr2;
    tr2 = tl2;
    t2c = t2;
    tl2 = t2c;
    gFieldUvs[5][0] = tl2;
    gFieldUvs[5][1] = C;
    gFieldUvs[5][2] = bl2;
    gFieldUvs[5][3] = br2;
    gFieldUvs[6][0] = tl2;
    gFieldUvs[6][1] = tr2;
    gFieldUvs[6][2] = C;
    gFieldUvs[6][3] = br2;
    t2 = bl2;
    bl2 = br2;
    br2 = tr2;
    tr2 = tl2;
    tl2 = t2;
    gFieldUvs[7][0] = tl2;
    gFieldUvs[7][1] = C;
    gFieldUvs[7][2] = bl2;
    gFieldUvs[7][3] = br2;
    gFieldUvs[8][0] = tl2;
    gFieldUvs[8][1] = tr2;
    gFieldUvs[8][2] = C;
    gFieldUvs[8][3] = br2;
    tl1 = 0;
    tr1 = w - 1;
    bl1 = (w - 1) << 8;
    br1 = (w - 1) | (w - 1) << 8;
    L = HH;
    T = H;
    B = BH;
    gFieldUvs[9][0] = HH;
    gFieldUvs[9][1] = tl1;
    gFieldUvs[9][2] = C;
    gFieldUvs[9][3] = T;
    gFieldUvs[10][0] = T;
    gFieldUvs[10][1] = tr1;
    gFieldUvs[10][2] = C;
        R = AH;
    gFieldUvs[10][3] = AH;
    gFieldUvs[11][0] = bl1;
    gFieldUvs[11][1] = HH;
    gFieldUvs[11][2] = BH;
    gFieldUvs[11][3] = C;
    gFieldUvs[12][0] = C;
    gFieldUvs[12][1] = AH;
    gFieldUvs[12][2] = BH;
    gFieldUvs[12][3] = br1;
    t1 = bl1;
    bl1 = br1;
    br1 = tr1;
    tr1 = tl1;
    tl1 = t1;
    R = T;
    T = L;
    L = B;
    B = AH;
    gFieldUvs[13][0] = L;
    gFieldUvs[13][1] = tl1;
    gFieldUvs[13][2] = C;
    gFieldUvs[13][3] = T;
    gFieldUvs[14][0] = T;
    gFieldUvs[14][1] = tr1;
    gFieldUvs[14][2] = C;
    gFieldUvs[14][3] = R;
    gFieldUvs[15][0] = bl1;
    gFieldUvs[15][1] = L;
    gFieldUvs[15][2] = B;
    gFieldUvs[15][3] = C;
    gFieldUvs[16][0] = C;
    gFieldUvs[16][1] = R;
    gFieldUvs[16][2] = B;
    gFieldUvs[16][3] = br1;
    t1 = bl1;
    bl1 = br1;
    br1 = tr1;
    tr1 = tl1;
    tl1 = t1;
    q = B;
    B = R;
    R = T;
    T = L;
    L = q;
    gFieldUvs[17][0] = L;
    gFieldUvs[17][1] = tl1;
    gFieldUvs[17][2] = C;
    gFieldUvs[17][3] = T;
    gFieldUvs[18][0] = T;
    gFieldUvs[18][1] = tr1;
    gFieldUvs[18][2] = C;
    gFieldUvs[18][3] = R;
    gFieldUvs[19][0] = bl1;
    gFieldUvs[19][1] = L;
    gFieldUvs[19][2] = B;
    gFieldUvs[19][3] = C;
    gFieldUvs[20][0] = C;
    gFieldUvs[20][1] = R;
    gFieldUvs[20][2] = B;
    gFieldUvs[20][3] = br1;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            v = gFieldMap[i][j].v & 0x1FFFFFF;
            hit = 0;
            for (k = 0; k < n; k++) {
                if (v == tbl[k]) {
                    hit = 1;
                    break;
                }
            }
            if (hit) {
                gFieldTexIds[i][j] = k;
            } else {
                gFieldTexIds[i][j] = n;
                tbl[n++] = v;
            }
        }
    }
    gFieldTexCount = n;
    printf("fld tex shurui:%d \n", n);
    if (n >= 11) {
        printf("Error! in hrfield.c line:%d\nfield tex shurui too many(%d)", 0x10C, n);
        return -1;
    }
    return 0;
}

typedef struct { u32 flg; s16 m[3][3]; s16 pad; s32 t[3]; u8 rest[0x2C]; } Coord2;
typedef struct { u32 tag; u32 rgb; s16 x0, y0; u32 uv0; s16 x1, y1; u32 uv1; s16 x2, y2; u32 uv2; s16 x3, y3; u32 uv3; } Ft4;
typedef struct { u16 a, b, c, d; } Uv4;
typedef struct { u32 a, b; } Cell;
typedef struct { Cell *p; s16 n; } Ent;
typedef struct { s32 length; u32 *org; } Draw5;
extern Draw5 *gOt;
extern s32 gCamera, gCameraRotY, gCameraX, gCameraY, gCameraZ, gFieldVisible, gActiveBuffer;
extern s16 gSinTable[];
extern s32 D_800DAE80[], D_800DAEB0[];
extern s32 gFieldPoints;
extern s16 gFieldPointCount;
extern u8 *gFieldQuadData;
extern s16 gScreenY;
extern Ft4 gFieldPolys[2][168];
extern u8 D_800170F0[];
extern s16 gFieldPolyOffsets[];
void GsInitCoordinate2(s32, Coord2 *);
s32 SetObjectPosition(s32, s32, s32);
void ProjectFieldPoints();

void DrawField(void) {
    s16 top; s16 hi;
    s32 *dst;
    Coord2 co;
    s32 *tbl[5];
    s16 cnt[10];
    Ent list[10][100];
    s32 vis[200];
    s32 d;
    s32 x;
    s32 z;
    s32 gx;
    s32 gz;
    s16 sn;
    s16 cs;
    s16 col;
    s16 row;
    s16 c;
    s16 k;
    s16 r;
    s16 m;
    s16 j;
    s16 n;
    s16 q;
    u16 i;
    s16 cn;
    s32 *src;
    Ft4 *poly;
    u8 *base;
    u32 *sc;
    Ent *e;
    u32 *ot;
    u32 *ix;
    Cell *cell;
    Uv4 *uv;
    u32 w;
    u32 lo;
    u32 s;
    u32 v;
    sn = gSinTable[(gCamera + 0x81) & 0xFFF];
    cs = gSinTable[((gCamera + 0x81) & 0xFFF) + 0x400];
    gFieldVisible = sn > 0;
    if (sn <= 0) {
        return;
    }
    d = (gCameraY < 0 ? -gCameraY : gCameraY) * cs / sn;
    cs = gSinTable[((gCameraRotY + 0x400) & 0xFFF) + 0x400];
    sn = gSinTable[(gCameraRotY + 0x400) & 0xFFF];
    x = d * cs / 4096 + gCameraX;
    z = d * sn / 4096 + gCameraZ;
    gx = x / 6000;
    if (x < 0) {
        gx--;
    }
    x = gx * 6000;
    gz = z / 6000;
    if (z < 0) {
        gz--;
    }
    z = gz * 6000;
    GsInitCoordinate2(0, &co);
    co.t[0] = x;
    co.t[2] = z;
    col = gx % 10 < 0 ? gx % 10 + 10 : gx % 10;
    row = gz % 10 < 0 ? gz % 10 + 10 : gz % 10;
    row = 9 - row;
    dst = (s32 *) 0x1F800358;
    tbl[1] = dst;
    src = (s32 *) gFieldUvs;
    cn = 6;
    do {
        *dst++ = *src++;
    } while (--cn > 0);
    tbl[2] = dst;
    src = D_800DAE80;
    cn = 12;
    do {
        *dst++ = *src++;
    } while (--cn > 0);
    tbl[4] = dst;
    src = D_800DAEB0;
    cn = 24;
    do {
        *dst++ = *src++;
    } while (--cn > 0);
    for (i = 0; i < 10; i++) {
        cnt[(s16) i] = 0;
    }
    for (r = 0; r < 10; r++) {
        c = col;
        for (k = 0; k < 10; k++) {
            u8 t = gFieldTexIds[row][c];
            list[t][cnt[t]].p = (Cell *) &gFieldMap[row][c];
            list[t][cnt[t]].n = r * 10 + k;
            cnt[t]++;
            if (++c >= 10) {
                c = 0;
            }
        }
        if (--row < 0) {
            row = 9;
        }
    }
    SetObjectPosition(co.t[0], 0, co.t[2]);
    ProjectFieldPoints(gFieldPoints, (u32 *) 0x1F800000, vis, gFieldPointCount);
    poly = gFieldPolys[gActiveBuffer];
    sc = (u32 *) 0x1F800000;
    base = gFieldQuadData;
    m = gFieldTexCount - 1;
    ot = gOt->org + 0x3FE;
    top = gScreenY;
    hi = top + 0xF0;
    for (; m >= 0; m--) {
        for (j = cnt[m] - 1; j >= 0; j--) {
            n = list[m][j].n;
            cell = list[m][j].p;
            q = D_800170F0[n];
            w = cell->a;
            uv = (Uv4 *) tbl[q] + q * (w >> 30);
            ix = (u32 *) (base + gFieldPolyOffsets[n]);
            lo = w & 0xFFFF;
            w &= 0x1FF0000;
            s = cell->b;
            for (; q > 0; q--, uv++, poly++, ix++) {
                v = *ix;
                if (vis[v & 0xFF] && vis[(v >> 8) & 0xFF] && vis[(v >> 16) & 0xFF] && vis[v >> 24]) {
                    *(u32 *) &poly->x0 = sc[v & 0xFF];
                    *(u32 *) &poly->x1 = sc[(v >> 8) & 0xFF];
                    *(u32 *) &poly->x2 = sc[(v >> 16) & 0xFF];
                    *(u32 *) &poly->x3 = sc[v >> 24];
                    d = s + 0x1F800000;  /* never read; the loop only compiles the same with dead code here */
                    if (((poly->y0 >= top && poly->y0 < hi) || (poly->y1 >= top && poly->y1 < hi) || (poly->y2 >= top && poly->y2 < hi) || (poly->y3 >= top && poly->y3 < hi))
                        && ((u16) poly->x0 < 0x200 || (u16) poly->x1 < 0x200 || (u16) poly->x2 < 0x200 || (u16) poly->x3 < 0x200)) {
                        poly->uv0 = s | (lo + uv->a);
                        poly->uv1 = w | (lo + uv->b);
                        poly->uv2 = lo + uv->c;
                        poly->uv3 = lo + uv->d;
                        d = w + 0x1F800000;
                        poly->tag = (*ot & 0xFFFFFF) | 0x9000000;
                        *ot = (*ot & 0xFF000000) | ((u32) poly & 0xFFFFFF);
                    }
                }
            }
        }
    }
}

typedef struct { u32 a, b, c; } XyzPair;

/* Transforms points stored as packed s16 pairs. Probably assembly in the original. */
void ProjectFieldPoints(XyzPair *v, s32 *xy, s32 *z, s32 n) {
    register u32 a __asm__("$8");
    register u32 b __asm__("$9");
    register u32 c __asm__("$10");

    if (n > 0) {
        a = v->a;
        b = v->b;
        c = v->c;
        gte_mtc2(1, a);
        gte_mtc2(3, b);
        gte_mtc2(5, c);
        a >>= 16;
        b >>= 16;
        c >>= 16;
    loop:
        gte_mtc2(0, a);
        gte_mtc2(2, b);
        gte_mtc2(4, c);
        v++;
        gte_rtpt();
        a = v->a;
        b = v->b;
        c = v->c;
        gte_mtc2(1, a);
        gte_mtc2(3, b);
        gte_mtc2(5, c);
        a >>= 16;
        b >>= 16;
        c >>= 16;
        gte_swc2(12, 0, xy);
        gte_swc2(13, 4, xy);
        gte_swc2(14, 8, xy);
        gte_swc2(17, 0, z);
        gte_swc2(18, 4, z);
        gte_swc2(19, 8, z);
        n -= 3;
        xy += 3;
        z += 3;
        if (n > 0) goto loop;
    }
}

s32 GetStackPointer(void) {
    register s32 sp __asm__("$29");

    return sp;
}

INCLUDE_RODATA("asm/nonmatchings/hrfield", D_800170F0);

INCLUDE_RODATA("asm/nonmatchings/hrfield", gFieldPolyOffsets);
