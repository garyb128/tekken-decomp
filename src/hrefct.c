#include "common.h"
#include "fighter.h"

s32 LoadTintedTims();
typedef struct { u16 clutX, clutY, texX, texY; } Pt4;
extern const Pt4 gEffectRects[][4];
extern s32 gEffectTints;
extern s16 gEffectTintClutY[];

void LoadEffectTexture(s16 *p, s32 buffer) {
    LoadTintedTims(buffer, gEffectRects[p[0]], &((s16 (*)[10]) &gEffectTints)[p[10]], ((s16 (*)[10]) gEffectTintClutY)[p[10]][0]);
}

INCLUDE_RODATA("asm/nonmatchings/hrefct", gEffectRects);

INCLUDE_RODATA("asm/nonmatchings/hrefct", gHitEffectRects);

typedef struct { u8 b[0x28]; } Poly;
typedef struct { s32 tim, pad[2]; s16 r[4]; } Tex;
typedef struct { u8 p0[4]; u16 duration; s16 w, h; u16 abr; u8 pC[8]; } Mdl;
typedef struct { s16 on; u8 pad[0x3A]; } Eff;
typedef struct { u8 b[8]; } Rc;
extern Rc gHitEffectRects[];
extern Mdl gFighterEffectInfo[];
extern Tex gCommonEffectInfo[];
extern Tex gMetalHitEffectInfo[];
extern s16 gNextHitEffect;
extern s16 gHasMetalFighter;
extern Eff gHitEffectsOn[];
extern Poly gHitEffectPolys[][3];
extern Mdl *gHitEffectInfo[][4];
extern Tex *gHitEffectTims[];

void InitHitEffects(Fighter *a, Fighter *b) {
    s16 i, j;
    Fighter *f;

    ResetGraph(1);
    gHasMetalFighter = 0;
    for (i = 0, f = a; i < 2; i++, f = b) {
        if ((u16) f->id_model > 16) {
            printf("Error! in hrefct.c line:%d\nplayer buf's id_model too large(%d)", 0x20F, f->id_model);
        }
        if (f->id_model == 3 || f->id_model == 11) {
            gHasMetalFighter = 1;
        }
        gHitEffectInfo[i][0] = &gFighterEffectInfo[f->id_model];
    }
    for (j = 0; j < 4; j++) {
        if (gHasMetalFighter == 1 && j == 0) {
            LoadTintedTims(gMetalHitEffectInfo[0].tim, gHitEffectRects, gMetalHitEffectInfo[0].r, gMetalHitEffectInfo[0].r[3]);
            gHitEffectTims[0] = gMetalHitEffectInfo;
        } else {
            LoadTintedTims(gCommonEffectInfo[j].tim, &gHitEffectRects[j], gCommonEffectInfo[j].r, gCommonEffectInfo[j].r[3]);
            gHitEffectTims[j] = &gCommonEffectInfo[j];
        }
    }
    gNextHitEffect = 0;
    for (j = 0; j < 2; j++) {
        Poly *p;

        for (i = 0, p = gHitEffectPolys[j]; i < 3; i++, p++) {
            gHitEffectsOn[i].on = 0;
            SetPolyFT4(p);
            SetSemiTrans(p, 1);
            SetShadeTex(p, 1);
        }
    }
}

extern s16 gNextHitEffect;
extern Eff gHitEffectsOn[];

void ClearHitEffects(void) {
    s16 i;

    gNextHitEffect = 0;
    for (i = 0; i < 3; i++) {
        gHitEffectsOn[i].on = 0;
    }
}

typedef struct { u16 tick, p2, duration, w, h, cellWidth, columns, column, rows, row, startTexX, startTexY, texX, texY, clutX, clutY; u8 p20[0x1A]; u16 abr; } Dst;

void InitEffect(Dst *o, s32 a, s32 b) {
    Dst *p = o;
    Mdl *q = gHitEffectInfo[a][b];
    const Pt4 *r = gEffectRects[a] + b;
    s16 n;

    p->tick = 0;
    p->duration = q->duration;
    p->w = q->w;
    p->h = q->h;
    n = q->w / 4;
    p->cellWidth = n;
    p->columns = 0x80 / n;
    p->column = 0;
    p->rows = 0x40 / q->h;
    p->row = 0;
    p->abr = q->abr;
    p->startTexX = p->texX = r->texX;
    p->startTexY = p->texY = r->texY;
    p->clutX = r->clutX;
    p->clutY = r->clutY;
}

typedef struct { s16 tick, age; u8 p4[0x1C]; s32 x, y, z, dx, dy, dz; s16 side, abr; } Ef;
typedef struct { s32 x, y, z, w; s16 a, b, c; } Pos_DD08;
extern s32 gHitEffects;
extern s32 gCameraX;
extern s32 gCameraZ;

void StartHitEffect(s32 a, s32 no, Pos_DD08 *p) {
    Ef *e;
    s32 n, x;

    if ((s16) no >= 4) {
        printf("Error! in hrefct.c line:%d\nefct no err(%d)\n", 0x28E, (s16) no);
    }
    e = &((Ef *) &gHitEffects)[gNextHitEffect];
    gNextHitEffect++;
    if (gNextHitEffect >= 3) {
        gNextHitEffect = 0;
    }
    InitEffect(e, (s16) a, (s16) no);
    e->age = 1;
    e->x = p->x << 7;
    e->y = p->y << 7;
    e->z = p->z << 7;
    n = SquareRoot0(p->a * p->a + p->b * p->b + p->c * p->c);
    if (n != 0) {
        e->dx = p->a * 0x1900 / n;
        e->dy = p->b * 0x1900 / n;
        e->dz = p->c * 0x1900 / n;
    } else {
        e->dx = 0;
        e->dy = 0;
        e->dz = 0;
    }
    x = p->x;
    e->side = (u32) ((p->z - p->c - gCameraZ) * (x - gCameraX) + (gCameraX - (x - p->a)) * (p->z - gCameraZ)) >> 31;
}

void StartDamageEffect(a, b, c, p) s16 a; s32 b; s16 c; s16 *p; {
    StartHitEffect(2, 0, p);
    RecordHitEffect(2, 0, p);
    if (a >= 0x15) {
        p[8] = 0;
        p[9] = 0;
        p[10] = 0;
        StartHitEffect(c, 0, p);
        RecordHitEffect(c, 0, p);
    }
}

typedef struct { s16 x, y, z, pad; } Sv;
typedef struct { s16 tick, age, duration, w, h, cellWidth, columns, column, rows, row, startTexX, startTexY, texX, texY, clutX, clutY; s32 x, y, z, dx, dy, dz; s16 side, abr; } Pt5;
typedef struct { u32 tag; u32 rgb; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } Ft4;
typedef struct { s32 length; u32 *org; } Draw5;
extern const Sv gEffectNoRotation;
extern Draw5 *gOt;

s16 DrawEffects(n, p, poly, flags) s16 n; Pt5 *p; Ft4 *poly; s32 flags; {
    s16 ret = 1;
    Sv v = gEffectNoRotation;
    Sv o;
    s16 i;
    s32 z, adv;
    s16 w, h;
    s16 x;
    s32 y;
    u16 yy;
    u32 ot;
    u32 idx;
    s16 u;
    s16 vv;

    for (i = 0; i < n; i++, p++, poly++) {
        if (p->age > 0) {
            SetObjectPosition(p->x / 128, p->y / 128, p->z / 128);
            z = ProjectPoint(&v, &o);
            if (z != 0) {
                w = p->w * 22515 / (z * 4);
                x = o.x;
                y = o.y;
                h = p->h * 22515 * 2560 / 4096 / (z * 4);
                x = x - w / 2;
                poly->x0 = x;
                poly->x1 = x + w;
                poly->x2 = x;
                poly->x3 = x + w;
                yy = y - h / 2;
                poly->y0 = yy;
                poly->y1 = yy;
                poly->y2 = yy + h;
                poly->y3 = yy + h;
                poly->tpage = GetGraphType() == 1 || GetGraphType() == 2 ? ((p->abr & 3) << 7) | ((p->texY & 0x300) >> 3) | ((p->texX & 0x3FF) >> 6) : ((p->abr & 3) << 5) | ((p->texY & 0x100) >> 4) | ((p->texX & 0x3FF) >> 6) | ((p->texY & 0x200) << 2);
                poly->clut = (p->clutY << 6) | ((p->clutX >> 4) & 0x3F);
                u = (p->texX % 64) * 4;
                vv = p->texY % 256;
                if (p->side != 0) {
                    poly->u0 = u + p->w - 1;
                    poly->v0 = vv;
                    poly->u1 = u;
                    poly->v1 = vv;
                    poly->u2 = u + p->w - 1;
                    poly->v2 = vv + p->h - 1;
                    poly->u3 = u;
                    poly->v3 = vv + p->h - 1;
                } else {
                    poly->u0 = u;
                    poly->v0 = vv;
                    poly->u1 = u + p->w - 1;
                    poly->v1 = vv;
                    poly->u2 = u;
                    poly->v2 = vv + p->h - 1;
                    poly->u3 = u + p->w - 1;
                    poly->v3 = vv + p->h - 1;
                }
                if (flags & 2) ot = 1; else ot = (z - 0x6E) >> 3;
                idx = ot; ot = idx & 0x3FF; idx = ot;
                poly->tag = (poly->tag & 0xFF000000) | (gOt->org[idx] & 0xFFFFFF);
                gOt->org[idx] = (gOt->org[idx] & 0xFF000000) | ((u32) poly & 0xFFFFFF);
            }
            if (flags & 1) {
                adv = 0;
                p->dx = p->dx * 118 / 128;
                p->dy = p->dy * 118 / 128;
                p->dz = p->dz * 118 / 128;
                p->x += p->dx;
                p->y += p->dy;
                p->z += p->dz;
                p->tick++;
                if (p->tick > 0) {
                    p->tick = 0;
                    adv = 1;
                }
                if (adv) {
                    p->age++;
                    p->texX += p->cellWidth;
                    p->column++;
                    if (p->column >= p->columns) {
                        p->texY += p->h;
                        p->row++;
                        if (p->row >= p->rows) {
                            p->row = 0;
                            p->texY = p->startTexY;
                            p->startTexX += p->cellWidth * p->columns;
                        }
                        p->column = 0;
                        p->texX = p->startTexX;
                    }
                }
                if (p->age > p->duration) {
                    p->age = 0;
                }
            }
            if (p->age > 0) {
                ret = 0;
            }
        }
    }
    return ret;
}

s16 DrawEffects();
extern s32 gHitEffects;
extern Poly gHitEffectPolys[][3];
extern s32 gActiveBuffer;

void DrawHitEffects(s32 advance) {
    DrawEffects(3, &gHitEffects, (s8 *) &gHitEffectPolys + (gActiveBuffer * 0x78), (advance << 0x10) != 0);
}

typedef struct { s32 x, y, z; u16 a, b, c; u8 r, g; } Ent;
extern s16 gHitEffectRecording;
extern u32 *gHitEffectFrame;
extern u16 gHitEffectsRecorded;
extern Ent *gHitEffectWritePtr;
extern u32 gHitEffectFrames[];
extern s8 D_800DCDEB;
extern Ent gHitEffectLog[];

void StartHitEffectRecording(void) {
    gHitEffectRecording = 1;
    gHitEffectFrame = gHitEffectFrames;
    gHitEffectWritePtr = gHitEffectLog;
    gHitEffectsRecorded = 0;
    D_800DCDEB = 0;
    ((P_TAG *) gHitEffectFrames)->addr = gHitEffectLog;
}

typedef struct { s16 a; s32 b, c, d; } E7;
typedef struct { s32 x, y, z, w; u16 a, b, c; } Pos;

void RecordHitEffect(a, b, p) u8 a; u8 b; Pos *p; {
    if (gHitEffectRecording != 0) {
        gHitEffectsRecorded++;
        if (gHitEffectsRecorded < 21) {
            ((u8 *) gHitEffectFrame)[3]++;
            gHitEffectWritePtr->x = p->x;
            gHitEffectWritePtr->y = p->y;
            gHitEffectWritePtr->z = p->z;
            gHitEffectWritePtr->a = p->a;
            gHitEffectWritePtr->b = p->b;
            gHitEffectWritePtr->c = p->c;
            gHitEffectWritePtr->r = a;
            gHitEffectWritePtr->g = b;
            gHitEffectWritePtr++;
            if ((u32) (gHitEffectWritePtr - gHitEffectLog) >= 20) {
                gHitEffectWritePtr = gHitEffectLog;
            }
        }
    }
}

void AdvanceHitEffectRecording(void) {
    if (gHitEffectRecording != 0) {
        gHitEffectFrame++;
        if ((u32) (gHitEffectFrame - gHitEffectFrames) >= 300) {
            gHitEffectFrame = gHitEffectFrames;
            gHitEffectsRecorded = 0;
        }
        ((P_TAG *) gHitEffectFrame)->len = 0;
        *gHitEffectFrame = (*gHitEffectFrame & 0xFF000000) | ((u32) gHitEffectWritePtr & 0xFFFFFF);
    }
}

void StopHitEffectRecording(void) {
    gHitEffectRecording = 0;
}
