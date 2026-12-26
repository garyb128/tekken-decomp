#include "common.h"

s32 printf();
extern s32 *gHitEffectFrame;
extern s32 *gHitEffectReplayFrame;
extern s32 gHitEffectFrames[];

void StartHitEffectReplay(frames) s16 frames; {
    if (frames < 0 || frames >= 300) {
        printf("Error! in hrefctrp.c line:%d\nreplay frame too large.(%d)\n", 158, frames);
    }
    gHitEffectReplayFrame = gHitEffectFrame - frames;
    if (gHitEffectReplayFrame - gHitEffectFrames < 0) {
        gHitEffectReplayFrame += 300;
    }
}

typedef struct { s32 x, y, z; u16 a, b, c; u8 r, g; } Ent;
typedef struct { s32 x, y, z, w; u16 a, b, c; } Pos;
extern Ent gHitEffectLog[];

void ReplayHitEffects(flag) s16 flag; {
    Pos pos;
    Ent *p;
    s16 n;
    s32 unused[2];

    if (flag != 0) {
        p = (Ent *) ((*gHitEffectReplayFrame & 0xFFFFFF) | ((u32) gHitEffectLog & 0xFF000000));
        for (n = ((P_TAG *) gHitEffectReplayFrame)->len; n > 0; n--) {
            pos.x = p->x;
            pos.y = p->y;
            pos.z = p->z;
            pos.a = p->a;
            pos.b = p->b;
            pos.c = p->c;
            StartHitEffect(p->r, p->g, &pos);
            p++;
            if ((u32) (p - gHitEffectLog) >= 20) {
                p = gHitEffectLog;
            }
        }
        gHitEffectReplayFrame++;
        if ((u32) (gHitEffectReplayFrame - gHitEffectFrames) >= 300) {
            gHitEffectReplayFrame = gHitEffectFrames;
        }
    }
    DrawHitEffects(flag);
}

typedef struct { s16 a, time; u8 pad0[0x14]; u16 start; u8 pad1[0x12]; s32 v[3]; s16 end; } Part;
typedef struct { s16 on, time; u8 pad[0xC]; Part part[6]; u8 poly[2][6][0x28]; } Effect_EB34;
extern Effect_EB34 gSmokes[];
extern s16 gNextSmoke;

void InitSmoke(void) {
    Effect_EB34 *e;
    s16 i, j, k;

    ResetGraph(1);
    gNextSmoke = 0;
    for (i = 0, e = gSmokes; i < 2; i++, e++) {
        Part *p;

        for (j = 0, p = e->part; j < 6; j++, p++) {
            InitEffect(p, 2, 3);
            p->time = 0;
            p->v[2] = 0;
            p->v[1] = 0;
            p->v[0] = 0;
            p->end = 0;
        }
        e->on = 0;
        e->time = gSmokes[0].part[0].start;
        for (k = 0; k < 2; k++) {
            u8 *q = e->poly[k][0];

            for (j = 0; j < 6; j++, q += 0x28) {
                SetPolyFT4(q);
                SetSemiTrans(q, 1);
                SetShadeTex(q, 1);
            }
        }
    }
}

extern s32 gSmokeOffsets;
extern s16 gSmokeOffsetsY[];
extern s32 gSmokeOffsetsZ;

typedef struct { s16 unk0, on, unk4[5], frame, unk10, unk12; u16 texX, texY, texX2, texY2; s16 unk1C[2]; s32 x, y, z; } SmokePuff;
typedef struct { s16 unk0; u16 texX; s32 x, y, z; } SmokeSource;

void StartSmokePuff(SmokeSource *source, SmokePuff *puff, s32 index) {
    s32 offset;
    u16 texX;

    puff->on = 1;
    puff->unk12 = 0;
    puff->frame = 0;
    texX = source->texX;
    offset = (s16) index * 8;
    puff->texX = texX;
    puff->texX2 = texX;
    puff->texY2 = puff->texY;
    puff->x = (*(s16 *) ((s8 *) &gSmokeOffsets + offset) << 7) + source->x;
    puff->y = (*(s16 *) ((s8 *) gSmokeOffsetsY + offset) << 7) + source->y;
    puff->z = (*(s16 *) ((s8 *) &gSmokeOffsetsZ + offset) << 7) + source->z;
}

typedef struct { s16 on, pad; s32 x, y, z; u8 rest[840]; } Effect;
extern Effect_EB34 gSmokes[];
extern s16 gNextSmoke;

void StartSmoke(s32 *pos) {
    Effect *e = &gSmokes[gNextSmoke];

    gNextSmoke++;
    if (gNextSmoke >= 2) {
        gNextSmoke = 0;
    }
    e->on = 1;
    e->x = pos[0] << 7;
    e->y = -0x7D00;
    e->z = pos[2] << 7;
    StartSmokePuff(e, e->rest, 0);
}

typedef struct { s16 tick; u8 p2[0xE]; u8 puffs[6][60]; u8 polys[2][240]; } Ent_EDB8;
extern s32 gActiveBuffer;

void UpdateSmoke(a) s16 a; {
    s16 i;
    s32 fl;
    s16 k;
    s16 t;
    Ent_EDB8 *p;

    for (i = 0, p = (Ent_EDB8 *) &gSmokes; i < 2; i++, p++) {
        t = p->tick;
        if (t > 0) {
            fl = 0;
            if (a) {
                if (!(p->tick % 2)) {
                    k = t;
                    k /= 2;
                    if (k < 6) {
                        StartSmokePuff(p, p->puffs[k], k);
                    }
                }
                p->tick++;
            }
            if (a) {
                fl |= 1;
            }
            if ((s16) DrawEffects(6, p->puffs, p->polys[gActiveBuffer], fl | 2) == 1) {
                p->tick = 0;
            }
        }
    }
}

void UpdateSmoke();

void DrawSmoke(step) s16 step; {
    UpdateSmoke(step);
}

extern s16 gSmokeRecording;
extern u8 *gSmokeFrame;
extern u16 gSmokesRecorded;
typedef struct { s32 x, y, z, pad; } Vec;
extern Vec *gSmokeWritePtr;
extern s32 gSmokeFrames;
extern s8 D_800DDADB;
extern Vec gSmokeLog[];

void StartSmokeRecording(void) {
    gSmokeRecording = 1;
    gSmokeFrame = &gSmokeFrames;
    (*(s32 * *) &gSmokeWritePtr) = &gSmokeLog;
    gSmokesRecorded = 0;
    D_800DDADB = 0;
    ((P_TAG *) &gSmokeFrames)->addr = &gSmokeLog;
}

void RecordSmoke(Vec *v) {
    if (gSmokeRecording != 0) {
        gSmokesRecorded++;
        if (gSmokesRecorded < 11) {
            gSmokeFrame[3]++;
            *gSmokeWritePtr = *v;
            gSmokeWritePtr++;
            if ((u32) (gSmokeWritePtr - gSmokeLog) >= 10) {
                gSmokeWritePtr = gSmokeLog;
            }
        }
    }
}

extern s16 gSmokeRecording;
extern u8 *gSmokeFrame;
extern u16 gSmokesRecorded;
extern Vec *gSmokeWritePtr;
extern s32 gSmokeFrames;

void AdvanceSmokeRecording(void) {
    if (gSmokeRecording != 0) {
        gSmokeFrame = (u32 *) gSmokeFrame + 1;
        if ((u32) ((u32 *) gSmokeFrame - (u32 *) &gSmokeFrames) >= 300) {
            gSmokeFrame = &gSmokeFrames;
            gSmokesRecorded = 0;
        }
        ((P_TAG *) gSmokeFrame)->len = 0;
        ((P_TAG *) gSmokeFrame)->addr = (u32) gSmokeWritePtr;
    }
}

void StopSmokeRecording(void) {
    gSmokeRecording = 0;
}

INCLUDE_RODATA("asm/nonmatchings/hrefctrp", gSmokeOffsets);

INCLUDE_RODATA("asm/nonmatchings/hrefctrp", gSmokeOffsetsZ);
