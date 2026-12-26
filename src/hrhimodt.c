#include "common.h"
#include "fighter.h"

typedef struct { s16 x, y, z, w; } SV;
typedef struct { s16 n, p2; s32 bone; SV v[2][2]; s16 id, len; s32 p2C[2]; u16 plane, p36; s32 planeBone; SV pos, normal, side; u16 ball, p56; s32 ballBone; SV center; s16 radius, p66; } Src;
typedef struct { u8 pad[0x50]; } Mat;
typedef struct { s32 f0; u32 n_vert; s32 p8[3]; u32 n_prim; } Mdl;
typedef struct { s16 id, len; u8 p4[0xA8]; SV a, b; Mdl *mdl; } Node;
typedef struct { s16 on, n; Mat *mat; Node node[2]; u16 plane, p18A; Mat *planeMat; SV pos, normal, side; u16 ball, p1AA; Mat *ballMat; SV center; s16 radius, p1BA; s32 radius2; } Himo;
extern Src gHimoInfo[][2];

void SetupHimo(Fighter *pl, Himo *h) {
    Src *s;
    s16 i;
    s16 dz, dy, dx;
    u16 d;
    register s32 x, y, z;
    Node *n;

    if ((u16) pl->id_model > 0x10) {
        printf("Error! in hrhimodt.c line:%d\nplayer buf's id_model too large(%d)", 0x234, pl->id_model);
    }
    s = gHimoInfo[pl->id_model];
    if (pl->costume != 0) {
        s++;
    }
    h->n = s->n;
    if (h->n > 0) {
        h->mat = (Mat *) (s->bone * 0x50 + (s32) pl + 0x5E0);
        for (i = 0, n = h->node; i < h->n; i++, n++) {
            n->id = s->id;
            n->len = s->len;
            n->a = s->v[i][0];
            n->b = s->v[i][1];
            dx = n->a.x - n->b.x;
            dy = n->a.y - n->b.y;
            dz = n->a.z - n->b.z;
            d = SquareRoot0(dx * dx + dy * dy + dz * dz);
            n->a.x = n->b.x + dx * n->len / d;
n->a.y = n->b.y + dy * n->len / d;
n->a.z = n->b.z + dz * n->len / d;
n->mdl = (Mdl *) (GetFighterModelBuffer(pl->player) + 0x1B0);
            if (n->mdl->n_vert > 0x14) {
                printf("Error! in hrhimodt.c line:%d\nhimo mdl n_vert too many(%d)", 0x268, n->mdl->n_vert);
            }
            if (n->mdl->n_prim > 0x2A) {
                printf("Error! in hrhimodt.c line:%d\nhimo mdl n_primitive too many(%d)", 0x26B, n->mdl->n_prim);
            }
        }
        if ((h->plane = s->plane) != 0) {
            h->pos = s->pos;
            h->normal = s->normal;
            dx = h->normal.x - h->pos.x;
            dy = h->normal.y - h->pos.y;
            dz = h->normal.z - h->pos.z;
            d = SquareRoot0(dx * dx + dy * dy + dz * dz);
            if (d != 0) {
 x = dx * 128 / d;
 y = dy * 128 / d;
 z = dz * 128 / d;
 h->normal.x = h->pos.x + x;
 h->normal.y = h->pos.y + y;
 h->normal.z = h->pos.z + z;
 }
            h->side = s->side;
            h->planeMat = (Mat *) (s->planeBone * 0x50 + (s32) pl + 0x5E0);
        }
        if ((h->ball = s->ball) != 0) {
            h->center = s->center;
            h->radius = s->radius;
            h->radius2 = h->radius * h->radius;
            h->ballMat = (Mat *) (s->ballBone * 0x50 + (s32) pl + 0x5E0);
        }
    }
}

extern s16 gLoadedStage;

void ForgetLoadedStage(void) {
    gLoadedStage = -1;
}
