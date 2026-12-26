#include "common.h"
#include "fighter.h"

typedef struct { s16 t, kind; } Me;
typedef struct { s32 x, y, z, w; s16 a, b, c; } Pos;
typedef struct { s32 x, y, z, w[17]; } Bone;
typedef struct { u8 p0[0x20]; s16 roundResult; u8 p22[0xA]; Motion *motion; s16 frame, prevFrame; u8 p34[0x40]; s16 throwDamageNow; u8 p76[0x262]; s32 rootPos[3]; u8 p2E4[0x310]; Bone bones[1]; } Fi;
extern u8 gCameraState;

void RunMotionEffects(Fi *p, Fi *q) {
    Pos pos;
    s32 unused[2];
    s16 i, t, k, c;
    s32 n;
    Me *e;
    Fi *o;

    for (i = 0, o = p; i < 2; i++, o = q) {
        e = o->motion->effects;
        if (e != 0) {
            for (; e->t != 0; e++) {
                t = e->t;
                if (o->frame >= t && o->prevFrame < t && (gCameraState != 5 || o->roundResult >= 0)) {
                    k = e->kind;
                    if (k >= 0x100) {
                        n = k & 0xFF;
                        pos.x = o->bones[n].x;
                        pos.y = o->bones[n].y;
                        pos.z = o->bones[n].z;
                        pos.a = 0;
                        pos.b = 0;
                        pos.c = 0;
                        c = k & ~0xFF;
                        switch (c) {
                        case 0x100:
                            StartHitEffect(i, 0, &pos);
                            RecordHitEffect(i, 0, &pos);
                            break;
                        case 0x200:
                            StartHitEffect(1 - i, 0, &pos);
                            RecordHitEffect(1 - i, 0, &pos);
                            break;
                        case 0x300:
                            StartHitEffect(2, 0, &pos);
                            RecordHitEffect(2, 0, &pos);
                            break;
                        case 0x400:
                            StartHitEffect(2, 1, &pos);
                            RecordHitEffect(2, 1, &pos);
                            break;
                        case 0x500:
                            StartHitEffect(2, 3, &pos);
                            RecordHitEffect(2, 3, &pos);
                            break;
                        default:
                            printf("Error! in battle.c line:%d\nmot efct2 type err(%d)\n", 0xAF7, c);
                            break;
                        }
                    } else {
                        switch (k) {
                        case 0:
                            StartCameraShake(0);
                            break;
                        case 1:
                            StartCameraShake(1);
                            break;
                        case 2:
                            StartCameraShake(2);
                            break;
                        case 3:
                            StartSmoke(o->rootPos);
                            RecordSmoke(o->rootPos);
                            break;
                        case 4:
                            o->throwDamageNow = 1;
                            break;
                        default:
                            printf("Error! in battle.c line:%d\nmot efct type err(%d)\n", 0xB18, k);
                            break;
                        }
                    }
                }
            }
        }
    }
}

s32 ChangeClearPAD();
s32 InitPAD();
s32 StartPAD();
typedef struct { u8 stat, id, b0, b1, ana[4], p[8]; } Pad;
extern Pad gPadBuffers[2];
extern u8 gPadTypes[];
extern u16 gPadHoldTimes[2][16];
extern s16 gKeysHeld;
extern u16 gKeysHeld2;
extern s16 gKeysPressed;
extern s16 gKeysPressed2;
extern u16 gPadHeld[];
extern s16 gPadHeld2;
extern u16 gPadRepeat[];
extern s16 gPadRepeat2;
extern u16 gPadPressed[];
extern s16 gPadPressed2;
extern u8 gPadsConnected;

void InitPads(void) {
    gPadsConnected = 0;
    gPadHeld2 = 0;
    gPadHeld[0] = 0;
    gPadPressed2 = 0;
    gPadPressed[0] = 0;
    gPadRepeat2 = 0;
    gPadRepeat[0] = 0;
    gKeysHeld2 = 0;
    gKeysHeld = 0;
    gKeysPressed2 = 0;
    gKeysPressed = 0;
    InitPAD(&gPadBuffers[0], 0x10, &gPadBuffers[1], 0x10);
    StartPAD();
    ChangeClearPAD(0);
}

void ReadPads(void) {
    u16 pad[4];
    u8 on[4];
    s32 i, j;
    u16 r;
    u32 b;
    u16 n, t; u16 c; u16 k;
    Pad *s;

    gPadsConnected = 0;
    for (s = gPadBuffers, i = 0; i < 2; i++, s++) {
        if (s->stat == 0) {
            b = ~(s->b1 | s->b0 << 8);
            switch (s->id) {
            case 0x41:
                pad[i] = b;
                gPadsConnected |= 1 << i;
                gPadTypes[i] = 0x41;
                break;
            case 0x23:
                for (j = 0; j < 4; j++) {
                    on[j] = s->ana[j] > 0x80;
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
                if (on[3] && (b & 8)) {
                    pad[i] |= 0x100;
                }
                gPadsConnected |= 1 << i;
                gPadTypes[i] = 0x23;
                break;
            default:
                pad[i] = 0;
                gPadTypes[i] = 0;
                break;
            }
        } else {
            pad[i] = 0;
            gPadTypes[i] = 0;
        }
    }
    ApplyKeyMaps(pad);
    for (i = 0; i < 2; i++) {
        gPadPressed[i] = (gPadHeld[i] ^ pad[i]) & pad[i];
        gPadHeld[i] = pad[i];
        t = gPadPressed[i];
        n = pad[i];
        for (j = 0; j < 16; j++) {
            r <<= 1;
            if (!(n & 0x8000)) {
                gPadHoldTimes[i][j] = 0;
            } else if (t & 0x8000) {
                gPadHoldTimes[i][j] = 1;
                r |= 1;
            } else {
                gPadHoldTimes[i][j]++;
                if (gPadHoldTimes[i][j] >= 20 && gPadHoldTimes[i][j] % 4 == 0) {
                    r |= 1;
                }
            }
            n <<= 1;
            t <<= 1;
        }
        gPadRepeat[i] = r;
    }
}

extern u16 gKeyMaps[][16];

void ApplyKeyMaps(u16 *src) {
    s32 i, j;
    u16 in, out;

    for (i = 0; i < 2; i++) {
        in = src[i];
        out = 0;
        for (j = 0; j < 16; j++) {
            if (in & 1) {
                out |= gKeyMaps[i][j];
            }
            in >>= 1;
        }
        ((u16 *) &gKeysPressed)[i] = out & (out ^ ((u16 *) &gKeysHeld)[i]);
        ((u16 *) &gKeysHeld)[i] = out;
    }
}

void ClearInputHistory(Fighter *p) {
    u8 *log = p->inputLog;
    u16 *raw = p->rawInputLog;
    s32 i;

    for (i = 60; i > 0; i--) {
        *log++ = 5;
        *raw++ = 0;
    }
    p->inputPos = 0;
    p->heldButton1 = 0;
    p->heldButton2 = 0;
    p->heldButton3 = 0;
    p->heldButton4 = 0;
}

extern u16 D_800B74B8;
extern u16 D_800B74BA;

void UpdateFighterInput(Fighter *p) {
    u16 held, trig;
    s16 r;

    switch (p->controller) {
    case 1:
        r = GetScreenSide(0);
        held = *(u16 *) &gKeysHeld;
        trig = held & (held ^ D_800B74B8);
        D_800B74B8 = held;
        break;
    case 2:
        r = GetScreenSide(1);
        held = gKeysHeld2;
        trig = held & (held ^ D_800B74BA);
        D_800B74BA = held;
        break;
    case -1:
        r = -1;
        held = 0;
        trig = 0;
        break;
    default:
        r = 0;
        UpdateCpu(p, &held, &trig);
        break;
    }
    UpdateInputHistory(p, r, held, trig);
}
