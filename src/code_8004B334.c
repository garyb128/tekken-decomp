#include "common.h"
#include "fighter.h"
#include "gte.h"

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
extern MATRIX GsWSMATRIX;

extern s32 gReplayCostumes[][1], gReplayCharacters[][1];

extern u16 gPadPressed;
extern u16 gPadHeld;
extern u16 gFrameCount;
extern s32 gDebugLevelIndex;
extern s16 gDebugLevels[];

void EditDebugLevels(n) s16 n; {
    if (n == 1) {
        if (gPadPressed & 0x80) {
            gDebugLevelIndex++;
        }
        gDebugLevelIndex %= 3;
        if ((gPadHeld & 0x2000) && (gFrameCount & 1)) {
            gDebugLevels[gDebugLevelIndex]++;
        }
        if ((gPadHeld & 0x8000) && (gFrameCount & 1)) {
            gDebugLevels[gDebugLevelIndex]--;
        }
    }
    if (gDebugLevelIndex != 0 || (gFrameCount & 1)) {
        DebugPrintf("%h%vLvl1:%04d", 1, 0x1B, gDebugLevels[0]);
    }
    if (gDebugLevelIndex != 1 || (gFrameCount & 1)) {
        DebugPrintf("%h%vLvl2:%04d", 14, 0x1B, gDebugLevels[1]);
    }
    if (gDebugLevelIndex != 2 || (gFrameCount & 1)) {
        DebugPrintf("%h%vLvl3:%04d", 27, 0x1B, gDebugLevels[2]);
    }
}

typedef struct { s16 limit, value; } Step;
extern Step gHitMashLimits[];
extern s16 gHitMashCounts[];

s16 GetHitMash(s32 fighter) {
    Step *p = gHitMashLimits;
    s32 x = ((Fighter *) fighter)->damageTaken;

    while (p->limit < x && p->limit >= 0) {
        p++;
    }
    return gHitMashCounts[p->value];
}

typedef struct { s16 lim, idx; } Step_B58C;
typedef struct { u8 p0[0x2C]; u8 *motion; u8 p30[0x1C0]; s16 controller; } Ft;
extern const Step_B58C gThrowMashLimits[];
extern const s16 gThrowMashCounts[];
extern s16 gThrowDamages[];

s16 GetThrowMash(Ft *p, Ft *q) {
    s16 v;
    const Step_B58C *t;
    s32 k;

    gThrowDamages[(p->controller + 1) & 1] = v = q->motion[0xC];
    t = gThrowMashLimits;
    while (t->lim < v && t->lim >= 0) {
        t++;
    }
    return gThrowMashCounts[t->idx];

}

typedef struct { u8 p0[0x2C]; u8 *motion; u8 p30[0x2C]; s16 juggleCount, airVelY; s32 airVelBack; u8 p64[0x4E]; s16 nextFrame; u8 pB4[4]; u8 *nextMotion; u8 pBC[0x220]; s32 rootY; } Jumper;

void StartAirReaction(Jumper *a, Jumper *b) {
    s32 n = b->motion[0xC];
    s32 v, h, t, k;
    s32 y;
    s32 g; s32 y2;

    switch (a->juggleCount) {
    case 0:
        v = n;
        h = 0x10;
        break;
    case 1:
        v = n >> 1;
        h = 0x18;
        break;
    case 2:
        v = n >> 2;
        h = 0x20;
        break;
    default:
        v = 0;
        h = 0x38;
        break;
    }
    a->airVelBack = n * 96 / 100 + h;
    y = v * 100 / 40 + 0x400;
    g = 6;
    t = IntSqrt(g * (y << 1));
    h = a->nextMotion[0x11];
    k = h - 1;
    y = a->rootY;
    if (t * k - (k * g * k) / 2 - y < 0x1B8) {
        k = h;
        g = 6;
        t = ((y += 0x1B8) + k * g * k / 2) / k;
        a->nextFrame = 1;
        a->airVelY = -t;
    } else {
        a->airVelY = -t;
        k = 1;
        a->nextFrame = k;
    }
}

typedef struct { s16 id, a, b; u8 c, lo, hi, d; } Rule;

Rule *FindCancel(p, v, a, b) Rule *p; s16 v; s32 a; s32 b; {
    for (; p->id != -1; p++) {
        if (v >= p->lo && v <= p->hi && (CheckKeyCondition(a, p) & 0xFFFF) && CheckCancelCondition(p, a, b)) {
            return p;
        }
    }
    return p;
}

INCLUDE_RODATA("asm/nonmatchings/code_8004B334", gHitMashLimits);

INCLUDE_RODATA("asm/nonmatchings/code_8004B334", gHitMashCounts);

INCLUDE_RODATA("asm/nonmatchings/code_8004B334", gThrowMashLimits);

INCLUDE_RODATA("asm/nonmatchings/code_8004B334", gThrowMashCounts);

extern u32 gFightDistance;
extern u32 gRoundTimer;
extern u8 gCharacters[];
extern u8 gRoundsToWin;
extern s16 gFinishTime;

s32 CheckCancelCondition(Rule *p, Fighter *a, Fighter *b) {
    s32 r = 0;

    switch (p->c) {
    case 1:
        r = 0;
        if ((u32) p->a >= gFightDistance && b->inAir == 0 && !(b->stateFlags & STANCE_DOWN) && a->foeAngleAbs < 0x1555 && b->foeAngleAbs < 0x1555) {
            if (b->frame > b->motion->hitEnd) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 2:
        r = 0;
        if ((u32) p->a >= gFightDistance && b->inAir == 0 && HAS_STANCE(b, STANCE_CROUCH) && a->foeAngleAbs < 0x1555 && b->foeAngleAbs < 0x1555) {
            if (b->frame > b->motion->hitEnd) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 3:
        r = 0;
        if ((u32) p->a >= gFightDistance && b->inAir == 0 && HAS_STANCE(b, STANCE_CROUCH) && a->foeAngleAbs < 0x1555 && b->foeAngleAbs >= 0x7000) {
            if (b->frame > b->motion->hitEnd) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 4:
        r = 0;
        if ((u32) p->a >= gFightDistance && b->inAir == 0 && HAS_STANCE(b, STANCE_STAND) && a->foeAngleAbs < 0x1555 && b->foeAngleAbs < 0x1555) {
            if (b->frame > b->motion->hitEnd) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 5:
        r = 0;
        if ((u32) p->a >= gFightDistance && b->inAir == 0 && HAS_STANCE(b, STANCE_STAND) && a->foeAngleAbs < 0x1555 && b->foeAngleAbs >= 0x6AAB) {
            if (b->frame > b->motion->hitEnd) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 6:
        r = 0;
        if ((u32) p->a < gFightDistance || b->inAir != 0 || a->foeAngleAbs >= 0x1555 || b->foeAngleAbs >= 0x1555 || (b->stateFlags & (STANCE_CROUCH | STANCE_DOWN))) {
            goto one;
        }
        break;
    case 7:
        if ((u32) p->a >= gFightDistance) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 8:
        if ((u32) p->a <= gFightDistance) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 9:
        if ((p->a << 16) >= a->life) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 10:
        if ((u32) p->a >= gRoundTimer) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 11:
        r = 0;
        if (a->hasHit != 0) {
            if ((a->attackFlags & b->guardFlags) == 0) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 12:
        r = 0;
        if (a->hasHit != 0) {
            if ((a->attackFlags & b->guardFlags) != 0) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 13:
        if (a->hasMissed != 0) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 14:
        r = 0;
        if (a->hasHit != 0 && !(a->attackFlags & b->guardFlags)) {
            if (b->inAir == 0) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 15:
        if (b->damage != 0) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 16:
        r = 0;
        if (b->damage != 0) {
            if ((b->stateFlags & STANCE_CROUCH) != 0) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 17:
        r = 0;
        if (b->damage != 0) {
            if ((b->stateFlags & STANCE_STAND) != 0) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 18:
        if (b->damage == 0) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 19:
        if (b->inAir != 0) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 20:
        if (b->inAir == 0) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 21:
    case 22:
    case 23:
        r = b->stateFlags & GUARD_STAND;
        break;
    case 24:
        if ((b->stateFlags & GUARDS) == 0) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 25:
        r = 0;
        if (a->foeAngleAbs < 0x4000) {
            break;
        }
    case 0:
    one:
        r = 1;
        break;
    case 26:
        r = 0;
        if (a->foeAngleAbs >= 0x4000) {
            if ((u16) (a->foeDir - a->rotY) > 0x7FFF) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 28:
        if (a->endPose > 0) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 29:
        if (a->endPose < 0) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 30:
        if (a->playDir < 0) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 31:
        r = a->playDir >= 0;
        break;
    case 32:
        r = 0;
        if (b->damage != 0 && (b->stateFlags & STANCE_CROUCH) && b->motion->hitEnd >= b->frame) {
            if (gFightDistance < 0x700) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 33:
        if (a->mashLeft == 0) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 34:
        r = 0;
        if (a->roundsWon == gRoundsToWin && a->roundResult > 0) {
            if (gFinishTime == 0) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 35:
        r = 0;
        if (b->roundsWon == gRoundsToWin && b->roundResult > 0) {
            if (gFinishTime == 0) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 36:
        r = 0;
        if ((b->stateFlags & STANCE_DOWN) && b->inAir == 0 && a->foeAngleAbs < 0x1555 && b->foeAngleAbs < 0x1555) {
            if (b->frame > b->motion->hitEnd) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 37:
        r = 0;
        if ((b->stateFlags & STANCE_DOWN) && b->inAir == 0 && a->foeAngleAbs < 0x1555 && b->foeAngleAbs >= 0x6AAB) {
            if (b->frame > b->motion->hitEnd) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 38:
        r = 0;
        if (a->separateX != 0 || a->separateY != 0 || a->separateZ != 0) {
            goto one;
        }
        break;
    case 40:
        if (a->endPose == 1) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 41:
        if (a->endPose == 2) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 42:
        r = b->stateFlags & STANCE_DOWN;
        break;
    case 43:
        r = 0;
        if (b->stateFlags & STANCE_DOWN) {
            if (a->foeAngleAbs >= 0x4000) {
                r = 1;
            } else {
                r = 0;
            }
        }
        break;
    case 27:
    case 39:
        if (a->foeAngleAbs >= 0x4000) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 44:
        if (gCharacters[(a->controller + 1) & 1] == 0) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 45:
        if (gCharacters[(a->controller + 1) & 1] == 1) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 46:
        if (gCharacters[(a->controller + 1) & 1] == 2) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 47:
        if (gCharacters[(a->controller + 1) & 1] == 3) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 48:
        if (gCharacters[(a->controller + 1) & 1] == 4) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 49:
        if (gCharacters[(a->controller + 1) & 1] == 5) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 50:
        if (gCharacters[(a->controller + 1) & 1] == 6) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 51:
        if (gCharacters[(a->controller + 1) & 1] == 7) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 52:
        if (gCharacters[(a->controller + 1) & 1] == 8) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 53:
        if (gCharacters[(a->controller + 1) & 1] == 9) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 54:
        if (gCharacters[(a->controller + 1) & 1] == 10) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 55:
        if (gCharacters[(a->controller + 1) & 1] == 11) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 56:
        if (gCharacters[(a->controller + 1) & 1] == 12) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 57:
        if (gCharacters[(a->controller + 1) & 1] == 13) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 58:
        if (gCharacters[(a->controller + 1) & 1] == 14) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 59:
        if (gCharacters[(a->controller + 1) & 1] == 15) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 60:
        if (gCharacters[(a->controller + 1) & 1] == 16) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    case 61:
        r = gCharacters[(a->controller + 1) & 1] >= 8;
        break;
    case 62:
        r = gCharacters[(a->controller + 1) & 1] < 8;
        break;
    case 63:
        if (b->counterHit != 0) {
            r = 1;
        } else {
            r = 0;
        }
        break;
    }
    return r;
}

typedef struct { s16 *anim; u8 p4[6]; u16 turn; u32 damage : 8, airStart : 8, airEnd : 8, : 1, movesBody : 1; u8 p10; u8 holdFrame; u16 stateFlags; u8 p14[0xC]; u8 hitStart; u8 p21[7]; u16 attackFlags; } LocalMotion;
typedef struct { u8 p0[4]; s16 rotY; s16 p6; s32 posX, pC, posZ; u8 p14[0x10]; LocalMotion *rootMotion; s16 rootFrame, p2A; LocalMotion *motion; s16 frame, p32, damage, stateFlags, attackFlags, guardFlags, inHitReaction, hitLanded, holdFrames, nextHoldFrames, hitDone, inThrow, isThrowing, playDir, isThrown, p4E, homingState, p52; s32 homingX, homingZ; s16 juggleCount, p5E[3], rootMode, f66, turnMode, hitStop, wasHit, p6E[9]; u16 foeAngleAbs; s16 p82[3], motionStarted, turnFrom, p8C[8], pushFrames, pushSpeed, knockbackFrames, pA2; s16 *knockback; s16 turnFrames, turnSpeed, mashLeft, pAE[2], nextFrame, nextShift, pB6; LocalMotion *nextMotion; s16 *reaction; s16 foeDir, foeDirSide, drawRotY; u8 pC6[0x212]; s32 rootX, rootY, rootZ; } LocalFighter;
s32 printf();

void ShiftMotion(LocalFighter *a, LocalFighter *b) {
    s32 pad[2];

    if (a->nextMotion == 0 || (a->frame < a->nextFrame && a->frame < a->motion->anim[0])) {
        a->motionStarted = 0;
        if (a->hitStop > 0) {
            a->hitStop--;
            if (a->hitStop == 0) {
                a->hitStop = 0;
                a->rootFrame = a->frame = a->frame + 1;
                a->rootMotion = a->motion;
            }
        } else if (a->holdFrames >= 0) {
            if (a->frame == a->motion->holdFrame) {
                if (a->holdFrames > 0) {
                    a->holdFrames--;
                    a->rootFrame++;
                } else if (a->holdFrames == 0) {
                    a->rootFrame = a->frame = a->frame + 1;
                    a->rootMotion = a->motion;
                }
            } else {
                a->frame++;
                a->rootFrame++;
            }
        } else if (a->juggleCount != 0) {
            if (a->frame != a->motion->holdFrame) {
                a->rootFrame = a->frame = a->frame + 1;
            }
        } else {
            a->frame += a->playDir;
            if (a->frame <= 0) {
                a->frame = 1;
            }
            a->rootFrame = a->frame;
        }
        return;
    }
    a->rotY = a->drawRotY;
    a->damage = a->nextMotion->damage;
    a->stateFlags = a->nextMotion->stateFlags;
    a->attackFlags = a->nextMotion->attackFlags;
    a->guardFlags = a->stateFlags & GUARDS;
    a->f66 = 0;
    a->hitLanded = 0;
    a->isThrowing = 0;
    a->hitDone = 0;
    a->inThrow = 0;
    a->isThrown = 0;
    a->rootMode = 0;
    a->homingState = 0;
    a->turnMode = 0;
    a->holdFrames = -1;
    a->motionStarted = 1;
    if (a->wasHit != 0) {
        if (a->knockbackFrames < 0) {
            a->pushFrames = *a->knockback++;
            a->pushSpeed = *a->knockback++;
            a->knockbackFrames = 8;
        }
    } else {
        a->pushFrames = 0;
        a->pushSpeed = 0;
        a->knockbackFrames = 0;
        a->turnFrames = 0;
        a->turnSpeed = 0;
        a->inHitReaction = 0;
        a->juggleCount = 0;
        a->hitStop = 0;
    }
    switch (a->nextShift) {
    case 0:
        a->frame = 1;
        a->rootFrame = 1;
        a->f66 = 1;
        a->rootMotion = a->nextMotion;
        a->rotY = a->foeDir;
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 1:
        a->frame = 1;
        a->rootFrame = 1;
        a->isThrowing = 1;
        a->inThrow = 1;
        a->rootMotion = a->nextMotion;
        a->rotY = b->rotY + 0x8000;
        a->posX = b->rootX;
        a->posZ = b->rootZ;
        a->playDir = 1;
        break;
    case 2:
        a->frame = 1;
        a->rootFrame = 1;
        a->rootMotion = a->nextMotion;
        a->rotY = a->rotY + a->motion->turn;
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 3:
        a->frame = 1;
        a->rootFrame = 1;
        a->isThrowing = 1;
        a->inThrow = 1;
        a->rootMotion = a->nextMotion;
        a->playDir = 1;
        break;
    case 4:
        a->frame = 1;
        a->rootFrame = 1;
        a->inThrow = 1;
        a->isThrown = 1;
        a->rootMotion = a->nextMotion;
        a->mashLeft = GetThrowMash(a, b);
        a->playDir = 1;
        break;
    case 5:
        a->frame = 1;
        a->rootFrame = 1;
        a->inThrow = 1;
        a->isThrown = 1;
        a->rootMotion = a->nextMotion;
        { s16 q = a->motion->turn; s16 r = a->rotY + 0x8000; a->rotY = r + q; }
        a->mashLeft = GetThrowMash(a, b);
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 6:
        if (a->nextMotion->hitStart == 0 || a->frame + 1 >= a->nextMotion->hitStart) {
            a->frame++;
            a->rootFrame++;
            if (a->frame > a->nextMotion->anim[0]) {
                a->rootFrame = a->frame = a->nextMotion->anim[0];
            }
            a->rootMotion = a->nextMotion;
            a->playDir = 1;
            break;
        }
        if (a->nextMotion->anim[0] < a->nextMotion->hitStart) {
            goto error;
        }
        a->frame++;
        a->rootFrame++;
        if (a->frame > a->nextMotion->anim[0]) {
            a->rootFrame = a->frame = a->nextMotion->anim[0];
        }
        a->f66 = 1;
        a->turnMode = 1;
        a->rootMotion = a->nextMotion;
        a->playDir = 1;
        break;
    case 7:
        a->rootMotion = a->nextMotion;
        a->playDir = 1;
        break;
    case 8:
        a->frame = 1;
        a->rootFrame++;
        if (a->rootFrame > a->rootMotion->anim[0]) {
            a->rootFrame = a->rootMotion->anim[0];
        }
        a->holdFrames = a->nextHoldFrames;
        a->turnMode = 1;
        a->playDir = 1;
        break;
    case 9:
        a->frame = 1;
        a->rootFrame = 1;
        a->rootMotion = a->nextMotion;
        a->rotY = a->rotY + a->motion->turn;
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 10:
        a->rootFrame = a->frame = a->nextMotion->anim[0] - 1;
        a->rootMotion = a->nextMotion;
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = -1;
        break;
    case 11:
        a->frame--;
        if (a->frame <= 0) {
            a->frame = 1;
        }
        a->rootFrame = a->rootFrame;
        a->rootMotion = a->nextMotion;
        a->playDir = -1;
        break;
    case 12:
        a->rootMotion = a->nextMotion;
        a->playDir = -1;
        break;
    case 13:
        a->frame = 1;
        a->rootFrame = 1;
        a->rootMotion = a->nextMotion;
        a->rotY = a->foeDir;
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 14:
        a->frame = 1;
        a->rootFrame = 1;
        a->rootMotion = a->nextMotion;
        a->rotY = a->foeDir;
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 15:
        a->frame = 1;
        a->rootFrame = 1;
        a->turnMode = 3;
        a->rootMotion = a->nextMotion;
        a->turnFrom = a->rotY;
        a->rotY = a->foeDirSide;
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 16:
        a->frame = 1;
        a->rootFrame = 1;
        a->turnMode = 4;
        a->rootMotion = a->nextMotion;
        a->rotY = a->rotY + a->motion->turn;
        a->turnFrom = a->rotY + 0x8000;
        a->rotY = a->foeDir;
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 17:
        if (a->nextMotion->hitStart == 0 || a->nextMotion->anim[0] < a->nextMotion->hitStart) {
            goto error;
        }
        a->frame = 1;
        a->rootFrame = 1;
        a->f66 = 1;
        a->turnMode = 1;
        a->rootMotion = a->nextMotion;
        a->turnFrames = a->nextMotion->hitStart;
        if (a->foeAngleAbs < 0x4000) {
            a->turnSpeed = (s16) (a->foeDir - a->rotY) / a->turnFrames;
        } else {
            a->turnSpeed = (s16) (a->foeDir - (s16) (a->rotY + 0x8000)) / a->turnFrames;
        }
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 18:
        if (a->nextMotion->hitStart == 0 || a->nextMotion->anim[0] < a->nextMotion->hitStart) {
            goto error;
        }
        a->frame = 1;
        a->rootFrame = 1;
        a->f66 = 1;
        a->rootMotion = a->nextMotion;
        a->turnFrames = a->nextMotion->hitStart;
        a->turnSpeed = (s16) (a->foeDir - a->rotY) / a->turnFrames;
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 19:
        a->frame = a->nextFrame;
        a->rootFrame = a->nextFrame;
        a->rootMotion = a->nextMotion;
        a->rotY = a->foeDir + a->reaction[0];
        a->rootMode = 1;
        a->turnMode = 2;
        a->juggleCount++;
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 20:
        a->frame = 1;
        a->rootFrame = 1;
        a->homingState = 1;
        a->homingX = 0;
        a->homingZ = 0;
        a->rootMotion = a->nextMotion;
        a->turnFrames = a->nextMotion->hitStart;
        if (a->foeAngleAbs < 0x4000) {
            a->turnSpeed = (s16) (a->foeDir - a->rotY) / a->turnFrames;
        } else {
            a->turnSpeed = (s16) (a->foeDir - (s16) (a->rotY + 0x8000)) / a->turnFrames;
        }
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 21:
        a->frame = 1;
        a->rootFrame = 1;
        a->homingState = 1;
        a->turnMode = 0;
        a->homingX = 0;
        a->homingZ = 0;
        a->rootMotion = a->nextMotion;
        a->turnFrames = a->nextMotion->hitStart;
        if (a->foeAngleAbs < 0x4000) {
            a->turnSpeed = (s16) (a->foeDir - (s16) (a->rotY + 0x8000)) / a->turnFrames;
        } else {
            a->turnSpeed = (s16) (a->foeDir - a->rotY) / a->turnFrames;
        }
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 22:
        a->homingState = 1;
        a->turnMode = 0;
        a->homingX = 0;
        a->homingZ = 0;
        a->frame++;
        a->rootFrame++;
        a->rootMotion = a->nextMotion;
        a->turnFrames = a->nextMotion->hitStart - a->frame;
        if (a->foeAngleAbs < 0x4000) {
            a->turnSpeed = (s16) (a->foeDir - a->rotY) / a->turnFrames;
        } else {
            a->turnSpeed = (s16) (a->foeDir - (s16) (a->rotY + 0x8000)) / a->turnFrames;
        }
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 23:
        a->homingState = 1;
        a->turnMode = 0;
        a->homingX = 0;
        a->homingZ = 0;
        a->frame++;
        a->rootFrame++;
        a->rootMotion = a->nextMotion;
        a->rotY += 0x8000;
        a->turnFrames = a->nextMotion->hitStart - a->frame;
        if (a->foeAngleAbs < 0x4000) {
            a->turnSpeed = (s16) (a->foeDir - a->rotY) / a->turnFrames;
        } else {
            a->turnSpeed = (s16) (a->foeDir - (s16) (a->rotY + 0x8000)) / a->turnFrames;
        }
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 24:
        a->frame = 1;
        a->rootFrame = 1;
        a->turnMode = 2;
        a->rootMotion = a->nextMotion;
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    case 25:
        if (a->nextMotion->hitStart > a->nextMotion->anim[0] || a->nextMotion->hitStart == 0 || a->frame + 1 >= a->nextMotion->hitStart) {
            goto error;
        }
        a->frame++;
        a->f66 = 1;
        a->turnMode = 1;
        a->rootFrame++;
        a->rootMotion = a->nextMotion;
        a->turnFrames = a->nextMotion->hitStart - a->frame;
        if (a->foeAngleAbs < 0x4000) {
            a->turnSpeed = (s16) (a->foeDir - a->rotY) / a->turnFrames;
        } else {
            a->turnSpeed = (s16) (a->foeDir - (s16) (a->rotY + 0x8000)) / a->turnFrames;
        }
        a->playDir = 1;
        break;
    case 26: {
        s32 v;
        s32 o;
        u16 c;

        a->frame = 1;
        a->rootFrame = 1;
        a->f66 = 1;
        a->rootMotion = a->nextMotion;
        o = a->rotY;
        a->rotY = o + 0x8000;
        c = a->foeDir;
        v = (u16) o;
        v = c - v;
        a->turnFrames = a->nextMotion->anim[0];
        if (v < 0) {
            v += 0x10000;
        }
        v -= 0x8000;
        a->turnSpeed = v / a->turnFrames;
        if (a->motion->movesBody) {
            a->posX = a->rootX;
            a->posZ = a->rootZ;
        }
        a->playDir = 1;
        break;
    }
    default:
    error:
        printf("Error!!:Inside Battle shift <defalut error>");
        for (;;) {
        }
    }
    a->motion = a->nextMotion;
    a->nextMotion = 0;
    a->nextShift = 0;
}

typedef struct { s32 m[5]; s32 t[3]; } Mtx;
extern Mtx GsIDMATRIX;

void InitCoordinate(void *parent, FighterCoord *p) {
    *(Mtx *) &p->coord = GsIDMATRIX;
    p->super = parent;
    p->flg = 0;
    if (parent != 0 && parent != (void *) 1) {
        ((FighterCoord *) p->super)->sub = p;
    }
}

s32 SetRotMatrix();
s32 SetTransMatrix();

void SetRotTransMatrix(s32 matrix) {
    SetRotMatrix();
    SetTransMatrix(matrix);
}

void MulCoord3(Mtx *a, Mtx *b) {
    s32 x, y, z;

    gte_apply_matrixl(a, b->t[0], b->t[1], b->t[2], &x, &y, &z);
    MulMatrix2(a, b);
    b->t[0] = x + a->t[0];
    b->t[1] = y + a->t[1];
    b->t[2] = z + a->t[2];
}

void MulCoord2(Mtx *a, Mtx *b) {
    s32 x, y, z;

    gte_apply_matrixl(a, b->t[0], b->t[1], b->t[2], &x, &y, &z);
    MulMatrix(a, b);
    a->t[0] = x + a->t[0];
    a->t[1] = y + a->t[1];
    a->t[2] = z + a->t[2];
}

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s32 vpx, vpy, vpz, vrx, vry, vrz, rz; void *super; } RVIEW2;
extern MATRIX GsIDMATRIX2;

s32 SetRefView(RVIEW2 *v) {
    MATRIX m, m2, m3;
    VECTOR d, n;
    s32 x, y, z, a, b, c;
    s32 r;
    s16 t;

    GsWSMATRIX = GsIDMATRIX2;
    gte_rotate_z_matrix(&GsWSMATRIX, -v->rz);
    d.vx = v->vrx - v->vpx;
    d.vy = v->vry - v->vpy;
    d.vz = v->vrz - v->vpz;
    VectorNormal(&d, &n);
    t = -n.vy;
    r = SquareRoot0(n.vx * n.vx + n.vz * n.vz);
    Gssub_make_matrix(&m, t, (s16) r, 'x');
    MulMatrix(&GsWSMATRIX, &m);
    if (r != 0) {
        Gssub_make_matrix(&m, (s16) -((n.vx << 12) / r), (s16) ((n.vz << 12) / r), 'y');
        MulMatrix(&GsWSMATRIX, &m);
    }
    gte_apply_matrixl(&GsWSMATRIX, -v->vpx, -v->vpy, -v->vpz, &x, &y, &z);
    GsWSMATRIX.t[0] = x;
    GsWSMATRIX.t[1] = y;
    GsWSMATRIX.t[2] = z;
    if (v->super != 0) {
        GsGetLw(v->super, &m);
        TransposeMatrix(&m, &m2);
        gte_apply_matrixl(&m2, m.t[0], m.t[1], m.t[2], &a, &b, &c);
        m2.t[0] = -a;
        m2.t[1] = -b;
        m2.t[2] = -c;
        MulCoord3(&GsWSMATRIX, &m2);
        GsWSMATRIX = m2;
    }
    return 0;
}

typedef struct { MATRIX m; s32 parent; } Node;

s32 SetViewMatrix(Node *n) {
    MATRIX a, b;
    s32 x, y, z;

    GsWSMATRIX = n->m;
    if (n->parent == 0) {
        return 0;
    }
    GetWorldMatrix(n->parent, &a);
    TransposeMatrix(&a, &b);
    gte_apply_matrixl(&b, a.t[0], a.t[1], a.t[2], &x, &y, &z);
    b.t[0] = -x;
    b.t[1] = -y;
    b.t[2] = -z;
    MulCoord3(&GsWSMATRIX, &b);
    GsWSMATRIX = b;
    return 0;
}

typedef struct Coord { u32 flg; MATRIX coord, workm; void *param; struct Coord *super, *sub; } Coord;
extern Coord *gCoordStack[];

void GetWorldMatrix(Coord *c, MATRIX *m) {
    Coord **v = gCoordStack;
    s32 n, k;

    *v = c;
    n = 0;
    k = 100;
    while (c->super != 0) {
        if (c->flg == 0) {
            k = n;
        }
        v++;
        *v = c = c->super;
        n++;
    }
    if (n == 0) {
        *m = gCoordStack[0]->coord;
    } else if (k == 100) {
        *m = gCoordStack[0]->workm;
        n = 0;
    } else {
        if (k + 1 == n) {
            *m = gCoordStack[k + 1]->coord;
        } else {
            *m = gCoordStack[k + 1]->workm;
        }
        n = k + 1;
    }
    for (; n > 0; n--) {
        MulCoord2(m, &gCoordStack[n - 1]->coord);
        gCoordStack[n - 1]->workm = *m;
        gCoordStack[n - 1]->flg = 1;
    }
}

void GetScreenMatrix(Coord *c, MATRIX *m, MATRIX *o) {
    Coord **v = gCoordStack;
    s32 n, k;

    *v = c;
    n = 0;
    k = 100;
    while (c->super != 0) {
        if (c->flg == 0) {
            k = n;
        }
        v++;
        *v = c = c->super;
        n++;
    }
    if (n == 0) {
        *m = gCoordStack[0]->coord;
    } else if (k == 100) {
        *m = gCoordStack[0]->workm;
        n = 0;
    } else {
        if (k + 1 == n) {
            *m = gCoordStack[k + 1]->coord;
        } else {
            *m = gCoordStack[k + 1]->workm;
        }
        n = k + 1;
    }
    for (; n > 0; n--) {
        MulCoord2(m, &gCoordStack[n - 1]->coord);
        gCoordStack[n - 1]->workm = *m;
        gCoordStack[n - 1]->flg = 1;
    }
    MulCoord3(o, m);
}

s32 DrawOTag();

/* PsyQ GsOT */
typedef struct { u32 length, *org, offset, point, *tag; } GsOT;

void DrawOrderingTable(GsOT *ot) {
    DrawOTag(ot->tag);
}

s32 DrawPrim();
s32 SetDrawMode();

void SetTexWindowWidth(width) s16 width; {
    s32 prim[4];
    s32 rect[2];

    ((RECT *) rect)->x = 0;
    ((RECT *) rect)->y = 0;
    ((RECT *) rect)->w = width;
    ((RECT *) rect)->h = 0;
    SetDrawMode(prim, 0, 0, 0, rect);
    DrawPrim(prim);
}

extern s32 gGpuMode;

void SetGpuMode(s32 mode) {
    gGpuMode = mode;
}

s32 LoadClut();

u16 LoadClutForGpu(s32 data, s32 x, s32 y) {
    u16 clut;

    if (gGpuMode == 0) {
        clut = LoadClut(data, x);
    } else {
        clut = LoadClut(data, x, y);
    }
    return clut;
}

s32 LoadTPage();
s32 LoadTPageA();

u16 LoadTPageForGpu(s32 data, s32 depth, s32 blend, s32 x, s32 y, s32 w, s32 h) {
    u16 tpage;

    if (gGpuMode == 0) {
        tpage = LoadTPage(data, depth, blend, x, y, w, h);
    } else {
        tpage = LoadTPageA(data, depth, blend, x, y, w, h);
    }
    return tpage;
}

extern s32 gLastImageWidth;

void LoadImageForGpu(RECT *r, void *data) {
    if (r->h == 1) {
        gLastImageWidth = r->w;
        LoadImage(r, data);
    } else if (gLastImageWidth == 0x100) {
        LoadTPageForGpu(data, 1, 0, r->x, r->y, r->w * 2, r->h);
    } else if (gLastImageWidth == 0x10) {
        LoadTPageForGpu(data, 0, 0, r->x, r->y, r->w * 4, r->h);
    } else {
        LoadImage(r, data);
    }
}

s32 printf();
extern s32 sBadTexPrim;
extern s32 sTexCoords;
extern s32 (*GPU_printf)();

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; } POLY_FT3;

s32 FixTriangleTPage(POLY_FT3 *p) {
    if (gGpuMode != 0 && (p->tpage & 0x200)) {
        if ((p->tpage & 1) && p->u0 > 0x80) {
            printf(&sBadTexPrim, p->tpage);
            GPU_printf(&sTexCoords, p->u0, p->v0, p->u1, p->v1, p->u2, p->v2);
        }
        p->tpage |= 0x2000;
        if (p->tpage & 1) {
            p->tpage &= ~1;
            p->u0 += 0x80;
            p->u1 += 0x80;
            p->u2 += 0x80;
        }
    }
}

extern s32 (*GPU_printf)();

s32 FixQuadTPage(POLY_FT4 *p) {
    if (gGpuMode != 0 && (p->tpage & 0x200)) {
        if ((p->tpage & 1) && p->u0 > 0x80) {
            printf(&sBadTexPrim, p->tpage);
            GPU_printf(&sTexCoords, p->u0, p->v0, p->u1, p->v1, p->u2, p->v2);
        }
        p->tpage |= 0x2000;
        if (p->tpage & 1) {
            p->tpage &= ~1;
            p->u0 += 0x80;
            p->u1 += 0x80;
            p->u2 += 0x80;
            p->u3 += 0x80;
        }
    }
}

void CopyPixelBlock(u16 *src, s32 stride, s32 left, s32 top, u16 *dst, s32 w, s32 h) {
    s32 x, y;

    for (y = top; y < top + h; y++) {
        for (x = left; x < left + w; x++) {
            *dst++ = src[y * stride + x];
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/code_8004B334", sBadTexPrim);

INCLUDE_RODATA("asm/nonmatchings/code_8004B334", sTexCoords);

extern s32 (*GPU_printf)();

void GetTPageRect(r, tp, w, x, y, h) RECT *r; s32 tp; s32 w; s16 x; s32 y; s32 h; {
    h += y % 256;
    y &= ~0xFF;
    switch (tp) {
    case 0:
        r->x = x;
        r->y = y + h;
        r->w = 0x40;
        r->h = w / 8;
        return;
    case 1:
        r->x = x;
        r->y = y + h;
        r->w = 0x80;
        r->h = w / 16;
        return;
    case 2:
        r->x = x;
        r->y = y + h;
        r->w = 0x100;
        r->h = w / 32;
        return;
    default:
        GPU_printf("LoadTPageA: bad tp(%d)\n");
        return;
    }
}

s32 LoadTPageA(void *pix, s32 tp, s32 abr, s32 x, s32 y, s32 w, s32 h) {
    u32 buf[1024];
    RECT r;
    s32 i, j, bw, bh;
    s32 bad = 0;
    u32 *p;

    if (GetGraphType() == 0) {
        return (u16) LoadTPage(pix, tp, abr, x, y, w, h);
    }
    switch (tp) {
    case 0:
        bad = 1;
        break;
    case 1:
        if (h & 7 || x & 0x7F || y & 0xF || w & 0x1F) {
            bad = 1;
        }
        break;
    case 2:
        if (h & 7 || x & 0xFF || y & 0xF || w & 0x1F) {
            bad = 1;
        }
        break;
    }
    if (bad) {
        return (u16) func_8007F8C8(pix, tp, abr, x, y, w, h);
    }
    switch (tp) {
    case 0:
        bw = 4;
        bh = 16;
        w /= 4;
        break;
    case 1:
        bw = 8;
        bh = 8;
        w /= 2;
        break;
    case 2:
        bw = 8;
        bh = 8;
        break;
    }
    for (j = 0; j < h; j += bh) {
        p = buf;
        for (i = 0; i < w; i += bw, p += bw * bh / 2) {
            CopyPixelBlock(pix, w, i, j, p, bw, bh);
        }
        GetTPageRect(&r, tp, w, x, y, j);
        LoadImage(&r, buf);
    }
    return getTPage(tp, abr, x, y);
}

extern s32 gFlatPackets;
typedef struct { u32 w[8]; } Ft3;
extern Ft3 *gTrianglePackets[];
typedef struct { u32 w[10]; } Ft4;
extern Ft4 *gQuadPackets[];
extern u8 gPacketBuffers[2][0x18DA8];

void InitPacketBuffers(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        (&gFlatPackets)[i] = gPacketBuffers[i];
        gTrianglePackets[i] = &gPacketBuffers[i][0x12C0];
        gQuadPackets[i] = &gPacketBuffers[i][0x5140];
    }
}

void func_8004E4DC(void) {
}

void func_8004E4E4(void) {
}

typedef struct { s32 p0[5]; s32 n; s32 p18; } Tmd;
typedef struct { s32 p0[2]; Tmd *obj; s32 pC[2]; POLY_F4 *pkt[2]; } Dobj;

void InitFlatObject(Tmd *tmd, Dobj *o, s32 n, u32 rgb) {
    s32 i, j, cnt;
    u32 c;

    tmd = &tmd[n];
    o->obj = tmd;
    cnt = tmd->n;
    for (i = 0; i < 2; i++) {
        o->pkt[i] = ((POLY_F4 * *) &gFlatPackets)[i];
    }
    for (j = 0; j < cnt; j++) {
        c = rgb;
        for (i = 0; i < 2; i++) {
            SetPolyF4(((POLY_F4 * *) &gFlatPackets)[i]);
            *(u32 *) ((POLY_F4 * *) &gFlatPackets)[i] = ((u32) (((POLY_F4 * *) &gFlatPackets)[i] + 1) & 0xFFFFFF) | 0x5000000;
            ((u32 *) ((POLY_F4 * *) &gFlatPackets)[i])[1] = c | 0x29000000;
            ((POLY_F4 * *) &gFlatPackets)[i]++;
        }
        c = 0;
    }
}

extern s32 gFlatPackets;

s32 GetFlatPacket(s32 buffer) {
    return ((s32 *) &gFlatPackets)[buffer];
}

typedef struct { u8 p0[8]; s32 *normals; u8 pC[0x10]; } Obj;
typedef struct { u8 p0[8]; Obj *tmd; u8 pC[8]; Ft3 *triangles[2]; Ft4 *quads[2]; } Hnd;

void InitTexturedObject(Obj *o, Hnd *h, s32 k, u32 col, s32 on) {
    s32 *s;
    s32 n;

    o += k;
    h->tmd = o;
    h->triangles[0] = gTrianglePackets[0];
    h->triangles[1] = gTrianglePackets[1];
    h->quads[0] = gQuadPackets[0];
    h->quads[1] = gQuadPackets[1];
    s = o->normals;
    for (n = *s++; n > 0; n--) {
        SetPolyFT3(gTrianglePackets[0]);
        SetPolyFT3(gTrianglePackets[1]);
        gTrianglePackets[0]->w[3] = gTrianglePackets[1]->w[3] = *s++;
        gTrianglePackets[0]->w[5] = gTrianglePackets[1]->w[5] = *s++;
        gTrianglePackets[0]->w[7] = gTrianglePackets[1]->w[7] = *s++;
        if (on) {
            gTrianglePackets[0]->w[3] = gTrianglePackets[1]->w[3] |= 0x02008000;
            gTrianglePackets[0]->w[7] = gTrianglePackets[1]->w[7] |= 0x8000;
            gTrianglePackets[0]->w[5] = gTrianglePackets[1]->w[5] |= 0x8000;
        }
        gTrianglePackets[0]->w[1] = gTrianglePackets[1]->w[1] = col | 0x24000000;
        FixTriangleTPage(gTrianglePackets[0]);
        FixTriangleTPage(gTrianglePackets[1]);
        gTrianglePackets[0]++;
        gTrianglePackets[1]++;
    }
    for (n = *s++; n > 0; n--) {
        SetPolyFT4(gQuadPackets[0]);
        SetPolyFT4(gQuadPackets[1]);
        gQuadPackets[0]->w[3] = gQuadPackets[1]->w[3] = *s++;
        gQuadPackets[0]->w[5] = gQuadPackets[1]->w[5] = *s++;
        gQuadPackets[0]->w[7] = gQuadPackets[1]->w[7] = *s++;
        gQuadPackets[0]->w[9] = gQuadPackets[1]->w[9] = *s++;
        if (on) {
            gQuadPackets[0]->w[3] = gQuadPackets[1]->w[3] |= 0x02008000;
            gQuadPackets[0]->w[7] = gQuadPackets[1]->w[7] |= 0x8000;
            gQuadPackets[0]->w[9] = gQuadPackets[1]->w[9] |= 0x8000;
            gQuadPackets[0]->w[5] = gQuadPackets[1]->w[5] |= 0x8000;
        }
        gQuadPackets[0]->w[1] = gQuadPackets[1]->w[1] = col | 0x2C000000;
        FixQuadTPage(gQuadPackets[0]);
        FixQuadTPage(gQuadPackets[1]);
        gQuadPackets[0]++;
        gQuadPackets[1]++;
    }
}

/* PsyQ GsDOBJ2 */
typedef struct { u32 attribute; void *coord2; u32 *tmd; u32 id; } GsDOBJ2;

void LinkModel(s32 models, GsDOBJ2 *object, s32 index) {
    object->tmd = (u32 *) (models + index * 0x1C);
}

extern void *gModelPacketPtr;
extern s32 gModelPackets;
extern s32 gActiveBuffer;

void ResetModelPackets(void) {
    gModelPacketPtr = (s8 *) &gModelPackets + (gActiveBuffer * 0x18DA8);
}

typedef struct { s32 *vertices; s32 numVertices; u32 *normals; s32 numNormals; u32 *primitives; } Ms;
typedef struct { s32 attribute, coord2; Ms *tmd; } Hn;
typedef struct { s32 length; u32 *org; } Ot;
extern u32 *gModelPacket;
void ProjectPoints();
#define XY(o) (*(u32 *) ((o) + (u32) xy))
#define ZZ(o) (*(u16 *) ((o) + (u32) zz))

void DrawModel(Hn *h, Ot *o, u32 col) {
    Ms *m;
    s32 *vt;
    u32 *ot, *idx, *uv, *p, *q, *e, *xy;
    u16 *zz;
    u32 a, b, c, d, z;
    s32 n, f;

    m = h->tmd;
    ot = o->org;
    vt = m->vertices;
    n = *vt++;
    ProjectPoints(vt, (void *) 0x1F800000, (void *) 0x1F8002AA, n);
    zz = (u16 *) 0x1F8002AA;
    idx = m->primitives;
    xy = (u32 *) 0x1F800000;
    uv = m->normals;
    p = gModelPacket;
    n = *idx++;
    uv++;
    while (n != 0) {
        u32 za, zc, xc;

        a = *idx++;
        b = a >> 16 & 0xFF;
        zc = b << 1;
        xc = b << 2;
        b = XY(a >> 6 & 0x3FC);
        a &= 0xFF;
        za = a << 1;
        a = XY(a << 2);
        c = XY(xc);
        f = (s16) (b - a) * (s16) ((c >> 16) - (b >> 16)) - (s16) ((b >> 16) - (a >> 16)) * (s16) (c - b);
        z = ZZ(zc);
        z += ZZ(za);
        z = z >> 1 & 0x3FF;
        if (f > 0) {
            e = (u32 *) (z << 2);
            e = (u32 *) ((u32) e + (u32) ot);
            p[0] = *e & 0xFFFFFF;
            p[0] |= 0x07000000;
            *e = (*e & 0xFF000000) | ((u32) p & 0xFFFFFF);
            p[2] = b;
            p[4] = a;
            p[6] = c;
            p[1] = col | 0x24000000;
            p[3] = uv[0] | 0x78060000;
            p[5] = (u16) uv[1] | getTPage(0, 0, 0x280, 0) << 16;
            p[7] = uv[2];
        }
        n--;
        p += 8;
        uv += 3;
    }
    n = *idx++;
    q = p;
    uv++;
    while (n != 0) {
        u32 za, zd, xd;

        a = *idx++;
        b = a >> 24;
        zd = b << 1;
        xd = b << 2;
        c = XY(a >> 14 & 0x3FC);
        b = XY(a >> 6 & 0x3FC);
        a &= 0xFF;
        za = a << 1;
        a = XY(a << 2);
        f = (s16) (b - a) * (s16) ((c >> 16) - (b >> 16)) - (s16) ((b >> 16) - (a >> 16)) * (s16) (c - b);
        z = ZZ(zd);
        z += ZZ(za);
        d = XY(xd);
        z = z >> 1 & 0x3FF;
        if (f > 0) {
            e = (u32 *) (z << 2);
            e = (u32 *) ((u32) e + (u32) ot);
            q[0] = (*e & 0xFFFFFF) | 0x09000000;
            *e = (*e & 0xFF000000) | ((u32) q & 0xFFFFFF);
            q[2] = a;
            q[4] = b;
            q[6] = c;
            q[8] = d;
            q[1] = col;
            q[1] |= 0x2C000000;
            q[3] = uv[0] | 0x78060000;
            q[5] = (u16) uv[1] | getTPage(0, 0, 0x280, 0) << 16;
            q[7] = uv[2];
            q[9] = uv[3];
        }
        n--;
        q += 10;
        uv += 4;
    }
    gModelPacket = q;
}

extern s32 gBlendHold;

void ResetMotionBlend(Fighter *p) {
    p->blendMode = 0;
    p->blendWeight = 0;
    gBlendHold = 0x14;
}

typedef struct { s16 vx, vy, vz, pad; } SV;
extern s16 gRootPose[];
extern Motion **gMotions[];
extern s16 gBodyJointAngles[];

void UpdateMotionBlend(Fighter *p) {
    s32 n = *p->motion->anim;
    s32 i;
    s16 *a, *b;

    if (gBlendHold != 0) {
        gBlendHold--;
        p->blendMode = 0;
    } else if (n == 10) {
        p->blendMode = 0;
    } else if (p->frame < 4 && !(p->motion->flags & 1)) {
        p->blendWeight = (4 - p->frame) * 4;
        if (p->motion != p->blendMotion || p->blendMode != 1) {
            for (i = 0; i < 3; i++) {
                p->rootBlendStep[i] = p->rootPose[i] - gRootPose[i];
            }
            a = gBodyJointAngles;
            for (i = 1; i < 18; i++) {
                p->blendStep[i].vx = p->jointAngles[i].vx - *a++;
                p->blendStep[i].vy = p->jointAngles[i].vy + *a++;
                p->blendStep[i].vz = p->jointAngles[i].vz + *a++;
            }
        }
        p->blendMode = 1;
    } else if (n - p->frame < 16 && p->motion->next == 1) {
        p->blendWeight = p->frame + 15;
        p->blendWeight -= n;
        if (p->blendMode != 2) {
            DecodePose(p->motion->anim, 0x1F800000, n - 1);
            a = (s16 *) 0x1F800000;
            b = (s16 *) 0x1F800072;
            DecodePose(gMotions[p->player][p->motion->next]->anim, 0x1F800072, 0);
            for (i = 0; i < 3; i++) {
                p->rootBlendStep[i] = *b++ - *a++;
            }
            for (i = 0; i < 18; i++) {
                p->blendStep[i].vx = b[0] - a[0];
                p->blendStep[i].vy = a[1] - b[1];
                p->blendStep[i].vz = a[2] - b[2];
                a += 3;
                b += 3;
            }
        }
        p->blendMode = 2;
    } else {
        p->blendMode = 0;
    }
    p->blendMotion = p->motion;
}

s16 BlendRootPosition(p, v, i) Fighter *p; s16 v; s32 i; {
    if (p->blendMode == 0) {
        p->rootPose[i] = v;
        return v;
    }
    return p->rootPose[i] = ((v << 16) + (p->rootBlendStep[i] << 16) / 16 * p->blendWeight) >> 16;
}

void BlendJointAngles(Fighter *p, s16 *src, s32 i) {
    s16 *dst = (s16 *) ((u8 *) p + (i * 8 + 0xC00));
    s16 *add = (s16 *) ((u8 *) p + (i * 8 + 0xC90));
    s32 j;

    if (p->blendMode == 0) {
        for (j = 0; j < 3; j++) {
            *dst++ = *src++;
        }
    } else {
        for (j = 0; j < 3; j++) {
            s16 v = ((*src << 16) + (*add++ << 16) / 16 * p->blendWeight) >> 16;

            *dst = v;
            *src++ = v;
            dst++;
        }
    }
}

void PlaceFighter();
void DrawFighter();
void DecodePose();
void DecodeRootMotion();
void RecordMotion();
void ReplayMotion();
extern s16 gRootPose[];
extern s32 gPose;

void AnimateFighter(Fighter *p) {
    ReplayMotion();
    DecodeRootMotion(*((s32 *) p->rootMotion), gRootPose, p->rootFrame - 1);
    DecodePose(*((s32 *) p->motion), &gPose, p->frame - 1);
    RecordMotion(p);
    PlaceFighter(p);
    DrawFighter(p);
}

s16 GetFighterModelIndex(s32 p) {
    s16 n = ((u16) ((Fighter *) p)->id_model) + (((u16) ((Fighter *) p)->costume) & 1) * 0x11;

    if (n == 0x11 && ((Fighter *) p)->isDevil != 0) {
        n = 0x22;
    }
    return n;
}

#define SAVE_BONE(segment, bone) { \
        Fighter *joint = (Fighter *) ((s8 *) p + (bone) * 0x50); \
        p->hitSegments[segment].x0 = joint->joints[0].workm.t[0]; \
        p->hitSegments[segment].y0 = joint->joints[0].workm.t[1]; \
        p->hitSegments[segment].z0 = joint->joints[0].workm.t[2]; }

void SaveOldHitPoints(Fighter *p) {
    switch (p->numHitSegments) {
    case 0:
        break;
    case 1:
        if (p->motion->hitTo1 == 0) {
            SAVE_BONE(0, p->motion->hitFrom1);
        }
        break;
    case 2:
        if (p->motion->hitTo1 == 0) {
            SAVE_BONE(0, p->motion->hitFrom1);
        }
        if (p->motion->hitTo2 == 0) {
            SAVE_BONE(1, p->motion->hitFrom2);
        }
        break;
    }
}

typedef struct { s32 x, y, z; } P3;
#define FV(o) (*(P3 *) ((u8 *) p + (o)))
#define FW(o) (*(s32 *) ((u8 *) p + (o)))
#define SW (*(Motion **) ((u8 *) p + 0x2C))
#define COPY(d, n) { \
        u8 *q = (u8 *) p + (n) * 0x50; \
        FV(d).x = ((P3 *) (q + 0x5F4))->x; \
        FV(d).y = ((P3 *) (q + 0x5F4))->y; \
        FV(d).z = ((P3 *) (q + 0x5F4))->z; }
s32 ApplyMatrix();
extern s32 gHeadHitOffset;

void UpdateHitPoints(void *p) {
    ApplyMatrix((u8 *) p + 0x900, &gHeadHitOffset, (u8 *) p + 0xB94);
    FW(0xB94) += FW(0x914);
    FW(0xB98) += FW(0x918);
    FW(0xB9C) += FW(0x91C);
    FW(0x128) = FW(0x694);
    FW(0x12C) = FW(0x698);
    FW(0x130) = FW(0x69C);
    FW(0x13C) = FW(0x5F4);
    FW(0x140) = FW(0x5F8);
    FW(0x144) = FW(0x5FC);
    FW(0x150) = FW(0xAF4);
    FW(0x154) = FW(0xAF8);
    FW(0x158) = FW(0xAFC);
    FW(0x164) = FW(0xA04);
    FW(0x168) = FW(0xA08);
    FW(0x16C) = FW(0xA0C);
    FW(0x178) = FW(0x694);
    FW(0x17C) = FW(0x698);
    FW(0x180) = FW(0x69C);
    FW(0x188) = FW(0x5F4);
    FW(0x18C) = FW(0x5F8);
    FW(0x190) = FW(0x5FC);
    FW(0x198) = FW(0xAF4);
    FW(0x19C) = FW(0xAF8);
    FW(0x1A0) = FW(0xAFC);
    FW(0x1A8) = FW(0xA04);
    FW(0x1AC) = FW(0xA08);
    FW(0x1B0) = FW(0xA0C);
    if (*(s16 *) ((u8 *) p + 0x72) != 0) {
        if (SW->hitTo1 == 0) {
            COPY(0xD4, SW->hitFrom1);
        } else {
            COPY(0xC8, SW->hitFrom1);
            COPY(0xD4, SW->hitTo1);
        }
        if (SW->hitTo2 == 0) {
            COPY(0xEC, SW->hitFrom2);
        } else {
            COPY(0xE0, SW->hitFrom2);
            COPY(0xEC, SW->hitTo2);
        }
    }
}

typedef struct { s32 flag; s16 m[10]; s32 t[3]; } Co;
typedef struct { u8 p0[2]; s16 rotX, rotY, rotZ; s32 posX, posY, posZ; u8 p14[0x50]; s16 rootMode; u8 p66[0x5E]; s16 drawRotY; u8 pC6[0x1FA]; Co rootCoord; } M4;
extern s16 gSinTable[];

void PlaceFighter(M4 *p) {
    SV r;
    s16 v[2];
    s32 t;
    s32 t2;
    u16 t2_;
    s32 half;

    s32 k;
    Co *o;
    s16 a = p->rotX, b = p->rotY, c = p->rotZ;
    s32 x = p->posX, y = p->posY, z = p->posZ;
    s16 d = p->drawRotY;
    UpdateMotionBlend(p);
    r.vx = a >> 4;
    r.vz = c >> 4;
    r.vy = (0x8000 - d) >> 4;
    half = 0x8000;
    ReplayAngles(p, &r);
    MakeRotMatrix(&r, p->rootCoord.m);
    k = gRootPose[0] + half - b;
    t = k >> 4;
    o = &p->rootCoord;
    t2_ = t;
    v[0] = BlendRootPosition(p, gRootPose[1], 1);
    v[1] = gRootPose[2];
    switch (p->rootMode) {
    case 0:
        p->rootCoord.t[0] = x + v[1] * gSinTable[t & 0xFFF] / 4096;
        p->rootCoord.t[1] = y - v[0];
        p->rootCoord.t[2] = z - v[1] * gSinTable[(t & 0xFFF) + 0x400] / 4096;
        break;
    case 1:
        p->rootCoord.t[0] = x;
        p->rootCoord.t[1] = y;
        p->rootCoord.t[2] = z;
        break;
    case 2:
        p->rootCoord.t[0] = x;
        p->rootCoord.t[1] = y - v[0];
        p->rootCoord.t[2] = z;
        break;
    default:
        o->t[0] = x + v[1] * gSinTable[t2_ & 0xFFF] / 4096;
        o->t[1] = y - v[0];
        o->t[2] = z - v[1] * gSinTable[(t2_ & 0xFFF) + 0x400] / 4096;
        break;
    }
    ReplayPosition(p);
}

s32 ApplyMatrix();
s32 MakeRotMatrix();
extern s16 gShadowMatrix;
extern s16 gShadowMatrix01;
extern s16 gShadowMatrix02;
extern s16 gShadowMatrix10;
extern s16 gShadowMatrix11;
extern s16 gShadowMatrix12;
extern s16 gShadowMatrix20;
extern s16 gShadowMatrix21;
extern s16 gShadowMatrix22;

void MkInitMkShadow(rotZ, rotY) s16 rotZ; s16 rotY; {
    s16 v[4];
    s32 light[4];
    s32 matrix[8];

    v[0] = 0;
    v[1] = rotY;
    v[2] = rotZ;
    MakeRotMatrix(v, matrix);
    v[0] = 0x1000;
    v[1] = 0;
    v[2] = 0;
    ApplyMatrix(matrix, v, light);
    gShadowMatrix = 0x1000;
    printf("VECTOR%x\n", light[1]);
    gShadowMatrix02 = 0;
    gShadowMatrix10 = 0;
    gShadowMatrix11 = 0;
    gShadowMatrix12 = 0;
    gShadowMatrix20 = 0;
    gShadowMatrix22 = 0x1000;
    gShadowMatrix01 = -((s32) (light[0] << 0xC) / light[1]);
    gShadowMatrix21 = -((s32) (light[2] << 0xC) / light[1]);
}

extern const MATRIX gIdentityMatrix;

void InitScratchMatrices() {
    *(MATRIX *) 0x1F800000 = gIdentityMatrix;
    *(MATRIX *) 0x1F800020 = gIdentityMatrix;
    *(MATRIX *) 0x1F800040 = gIdentityMatrix;
    *(MATRIX *) 0x1F800080 = GsWSMATRIX;
    *(MATRIX *) 0x1F8000C0 = *(MATRIX *) &gShadowMatrix;
}

typedef struct { s32 v; } Tg;
typedef struct { s32 flag; s16 m[10]; s32 t[3]; MATRIX w; u8 p44[0xC]; } Qa;
typedef struct { s32 attribute; Qa *coord2; s32 *tmd; u8 pC[8]; s32 packets[2]; s32 quadPackets[2]; } Xa;
typedef struct { u8 p0[0x2C0]; Qa rootCoord; Xa parts[19]; Qa joints[18]; u8 pB5C[0xA0]; s16 screenPos, screenDepth; u8 pC00[0x178]; Xa shadowParts[19]; Tg *shadowStart[2], *shadowEnd[2]; } Act;
typedef struct { s32 f0; Tg *ot; } Draw;
extern s16 gVisibleFighters;
extern Draw *gOt;
extern s16 gJointAngles[];
extern s32 gFieldVisible;
extern SV gFighterCenter;

void DrawFighter(Act *p) {
    MATRIX mt[18];
    SV r;
    MATRIX m2;
    s32 a, b;
    s16 i;
    s16 *t = gJointAngles;
    Xa *x = p->parts;
    Xa *y = p->shadowParts;
    Qa *q = p->joints;
    MATRIX *m;
    Tg *ot;

    m = mt;
    InitScratchMatrices(p);
    for (i = 0; i < 18; i++, q++, y++, m++) {
        r.vx = *t++;
        r.vy = -*t++;
        r.vz = -*t++;
        if (i != 0) {
            BlendJointAngles(p, &r, i);
        }
        MakeJointMatrix(&r, q->m);
        q->flag = 0;
        GetScreenMatrix(q, (MATRIX *) 0x1F8000A0, (MATRIX *) 0x1F800080);
        *m = *(MATRIX *) 0x1F8000A0;
        if ((x++)->attribute >= 0) {
            MulMatrix0((MATRIX *) 0x1F8000C0, &q->w, &m2);
            m2.t[0] = (((MATRIX *) 0x1F8000C0)->m[0][1] * q->w.t[1] >> 12) + q->w.t[0];
            m2.t[1] = 0;
            m2.t[2] = (((MATRIX *) 0x1F8000C0)->m[2][1] * q->w.t[1] >> 12) + q->w.t[2];
            MulCoord3((MATRIX *) 0x1F800080, &m2);
            SetRotTransMatrix(&m2);
            ProjectQuads(y->tmd[0], y->packets[gActiveBuffer], y->tmd[5]);
        }
    }
    if (gFieldVisible != 0) {
        ot = gOt->ot;
        p->shadowEnd[gActiveBuffer]->v = ot[1021].v & 0xFFFFFF | 0x5000000;
        ot[1021].v = ot[1021].v & 0xFF000000 | (s32) p->shadowStart[gActiveBuffer] & 0xFFFFFF;
    }
    x = p->parts;
    m = mt;
    for (i = 0; i < 18; i++, x++, m++) {
        if (x->attribute >= 0) {
            SetRotTransMatrix(m);
            if (gVisibleFighters != 3) {
                DrawFighterPart(x, gOt, 1);
            } else {
                DrawFighterPart(x, gOt, 0);
            }
            if (i == 11) {
                p->screenDepth = RotTransPers(&gFighterCenter, &p->screenPos, &a, &b);
            }
        }
    }
}

/* Batch transforms on the geometry coprocessor. Probably assembly in the original. */
typedef struct { s16 x, y, z, pad; } GteVec;
typedef struct { s16 a, b, c; } GteZ3;

s32 ProjectPoint(GteVec *v, s32 *xy) {
    s32 z;

    gte_ldv0(v);
    gte_nop();
    gte_rtps();
    gte_swc2(14, 0, xy);
    gte_swc2(14, 0, xy);
    gte_otz(z);
    return z;
}

void ProjectTriangle(GteVec *v, s32 *xy) {
    gte_ldv3(v);
    gte_nop();
    gte_rtpt();
    gte_swc2(12, 0, xy);
    gte_swc2(12, 0, xy);
    gte_swc2(13, 4, xy);
    gte_swc2(14, 8, xy);
}

void ProjectPoints(GteVec *v, s32 *xy, GteZ3 *z, s32 n) {
    register s32 a __asm__("$8");
    register s32 b __asm__("$9");
    register s32 c __asm__("$10");

    if (n > 0) {
    loop:
        gte_ldv3(v);
        v += 3;
        gte_rtpt();
        gte_swc2(12, 0, xy);
        gte_swc2(12, 0, xy);
        gte_swc2(13, 4, xy);
        gte_swc2(14, 8, xy);
        gte_mfc2(17, a);
        gte_mfc2(18, b);
        gte_mfc2(19, c);
        a >>= 5;
        b >>= 5;
        c >>= 5;
        z->a = a;
        z->b = b;
        z->c = c;
        n -= 3;
        xy += 3;
        z++;
        if (n > 0) goto loop;
    }
}

void ProjectQuads(GteVec *v, s32 *p, s32 n) {
    if (n > 0) {
    loop:
        gte_ldv3(v);
        n--;
        gte_rtpt();
        gte_swc2(12, 8, p);
        gte_swc2(12, 8, p);
        gte_swc2(13, 12, p);
        gte_swc2(14, 16, p);
        gte_lwc2(0, 24, v);
        gte_lwc2(1, 28, v);
        v += 4;
        gte_rtps();
        gte_swc2(14, 20, p);
        gte_swc2(14, 20, p);
        p += 6;
        __asm__(""); /* keeps the branch delay slot empty */
        if (n > 0) goto loop;
    }
}

/* The next two were almost certainly written in assembly. Both are here twice: readable C, which does the same but compiles to
 * other bytes, and C bent to the original's registers and order, which matches and is what the build uses.
 * `python3 tools/check_nonmatching.py` runs the readable ones against the original and compares what they write. */
#ifdef NON_MATCHING
typedef struct { u8 a, b, c, d; } Face; /* vertex numbers; triangles do not use d */
typedef struct { u32 tag; u32 color; s32 xy0; u32 uv0; s32 xy1; u32 uv1; s32 xy2; u32 uv2; } FaceFT3;
typedef struct { u32 tag; u32 color; s32 xy0; u32 uv0; s32 xy1; u32 uv1; s32 xy2; u32 uv2; s32 xy3; u32 uv3; } FaceFT4;

/* Above 0 when the three screen points turn clockwise, so the face looks at the camera. The chip's NCLIP command. */
static s32 FaceSide(s32 p0, s32 p1, s32 p2) {
    s32 x0 = (s16) p0, y0 = p0 >> 16;
    s32 x1 = (s16) p1, y1 = p1 >> 16;
    s32 x2 = (s16) p2, y2 = p2 >> 16;

    return x0 * (y1 - y2) + x1 * (y2 - y0) + x2 * (y0 - y1);
}

/* Puts a packet in front of the list for its depth, which is the average of two opposite corners */
static void AddFace(Tg *ot, u32 *packet, s32 length, s32 z0, s32 z1) {
    Tg *slot = &ot[(z0 + z1) >> 1 & 0x3FF];

    *packet = slot->v & 0xFFFFFF | length << 24;
    slot->v = (s32) packet & 0xFFFFFF;
}

/* Draws one part of a fighter with the matrix that is in the coprocessor. The packets already have their colours and
 * textures; this fills in the corners. bias 1 also draws faces seen exactly from the side.
 * Vertex and face lists start with their count. Screen points and depths go to the scratchpad. */
void DrawFighterPart(Xa *part, Draw *draw, s32 bias) {
    s32 *xy = (s32 *) 0x1F800000;
    u16 *z = (u16 *) 0x1F8002AA;
    s32 *vertices = (s32 *) part->tmd[0];
    s32 *faces;
    Face *f;
    FaceFT3 *tri;
    FaceFT4 *quad;
    s32 n;

    if (vertices[0] <= 0) {
        return;
    }
    ProjectPoints((GteVec *) &vertices[1], xy, (GteZ3 *) z, vertices[0]);

    faces = (s32 *) part->tmd[4];
    tri = (FaceFT3 *) part->packets[gActiveBuffer];
    f = (Face *) &faces[1];
    for (n = faces[0]; n != 0; n--, f++, tri++) {
        if (FaceSide(xy[f->a], xy[f->b], xy[f->c]) + bias > 0) {
            tri->xy0 = xy[f->b];
            tri->xy1 = xy[f->a];
            tri->xy2 = xy[f->c];
            AddFace(draw->ot, &tri->tag, 7, z[f->a], z[f->c]);
        }
    }

    faces = (s32 *) f;
    quad = (FaceFT4 *) part->quadPackets[gActiveBuffer];
    f = (Face *) &faces[1];
    for (n = faces[0]; n != 0; n--, f++, quad++) {
        if (FaceSide(xy[f->a], xy[f->b], xy[f->c]) + bias > 0) {
            quad->xy0 = xy[f->a];
            quad->xy1 = xy[f->b];
            quad->xy2 = xy[f->c];
            quad->xy3 = xy[f->d];
            AddFace(draw->ot, &quad->tag, 9, z[f->a], z[f->c]);
        }
    }
}

/* Rotation matrix of a joint. Its angles are 0x10000 to a turn, and gSinTable has 4096 steps with the cosine 0x400 on.
 * MakeRotMatrix makes the same matrix with rows and columns swapped. */
void MakeJointMatrix(SV *r, s16 *m) {
    s16 *x = &gSinTable[r->vx >> 4 & 0xFFF];
    s16 *y = &gSinTable[r->vy >> 4 & 0xFFF];
    s16 *z = &gSinTable[r->vz >> 4 & 0xFFF];
    s32 sx = x[0], cx = x[0x400];
    s32 sy = y[0], cy = y[0x400];
    s32 sz = z[0], cz = z[0x400];
    s32 sxsz = sx * sz >> 12, sxcz = sx * cz >> 12;
    s32 cxsz = cx * sz >> 12, cxcz = cx * cz >> 12;

    m[0] = cy * cz >> 12;
    m[1] = (sxcz * sy >> 12) - cxsz;
    m[2] = (cxcz * sy >> 12) + sxsz;
    m[3] = cy * sz >> 12;
    m[4] = (sxsz * sy >> 12) + cxcz;
    m[5] = (cxsz * sy >> 12) - sxcz;
    m[6] = -sy;
    m[7] = sx * cy >> 12;
    m[8] = cx * cy >> 12;
}
#else
/* Single instructions GCC would not choose, and two ways to hold it back. Neither of the last two makes any code. */
#define cpu_addi(x, y, n) __asm__ volatile("addi %0,%1,%2" : "=r"(x) : "r"(y), "i"(n))
#define cpu_mult(a, b) __asm__ volatile("mult %0,%1" : : "r"(a), "r"(b))
#define cpu_mflo(x) __asm__ volatile("mflo %0" : "=r"(x))
#define KEEP_ORDER() __asm__("")                      /* nothing moves across; keeps branch delay slots empty */
#define FORGET(x) __asm__("" : "=r"(x) : "0"(x))      /* GCC no longer knows the value */

/* Registers and order are the original's. The versions above say what it does. */
void DrawFighterPart(Xa *part, Draw *draw, s32 bias) {
    register s32 *tmd __asm__("$2");
    register s32 mask __asm__("$2");
    register s32 part2 __asm__("$3");
    register s32 tag __asm__("$3");
    register s32 *vertex __asm__("$4");
    register s32 count __asm__("$4");
    register s32 xy __asm__("$5");
    register s32 d __asm__("$5");
    register s32 n __asm__("$7");
    register s32 a __asm__("$8");
    register s32 b __asm__("$9");
    register s32 c __asm__("$10");
    register s32 za __asm__("$11");
    register s32 zc __asm__("$12");
    register s32 *tri __asm__("$13");
    register s32 base __asm__("$14");
    register s32 *face __asm__("$15");
    register s32 ot __asm__("$24");
    register s32 *quad __asm__("$25");

    vertex = (s32 *) part;
    FORGET(vertex);
    tmd = ((Xa *) vertex)->tmd;
    KEEP_ORDER();
    part2 = (s32) vertex;
    KEEP_ORDER();
    ot = (s32) draw->ot;
    KEEP_ORDER();
    vertex = (s32 *) tmd[0];
    KEEP_ORDER();
    xy = 0x1F800000;
    KEEP_ORDER();
    n = *vertex;
    KEEP_ORDER();
    if (n <= 0) return;
    vertex++;
    cpu_addi(za, xy, 0x2AA);
    do {
        gte_ldv3(vertex);
        vertex += 6;
        gte_rtpt();
        gte_swc2(12, 0, xy);
        gte_swc2(13, 4, xy);
        gte_swc2(14, 8, xy);
        gte_mfc2(17, a);
        gte_mfc2(18, b);
        gte_mfc2(19, c);
        a >>= 5;
        b >>= 5;
        c >>= 5;
        ((s16 *) za)[0] = a;
        ((s16 *) za)[1] = b;
        ((s16 *) za)[2] = c;
        cpu_addi(n, n, -3);
        cpu_addi(za, za, 6);
        cpu_addi(xy, xy, 12);
        KEEP_ORDER();
    } while (n > 0);
    KEEP_ORDER();

    base = 0x1F800000;
    FORGET(base);
    a = gActiveBuffer;
    KEEP_ORDER();
    face = (s32 *) tmd[4];
    a <<= 2;
    a += part2;
    KEEP_ORDER();
    tri = (s32 *) ((Xa *) a)->packets[0];
    quad = (s32 *) ((Xa *) a)->quadPackets[0];
    count = *face;
    KEEP_ORDER();
    mask = 0xFFFFFF;
    KEEP_ORDER();
    face++;
    KEEP_ORDER();
    if (count != 0) {
        tag = 0x7000000;
        do {
            a = *face;
            a <<= 2;
            b = (u32) a >> 8;
            c = (u32) a >> 16;
            a &= 0x3FC;
            b &= 0x3FC;
            c &= 0x3FC;
            za = (u32) a >> 1;
            zc = (u32) c >> 1;
            a += base;
            b += base;
            c += base;
            gte_lwc2(12, 0, a);
            gte_lwc2(13, 0, b);
            gte_lwc2(14, 0, c);
            gte_nop();
            gte_nop();
            gte_nclip();
            gte_mfc2(24, n);
            gte_nop();
            za += base;
            zc += base;
            n += bias;
            KEEP_ORDER();
            if (n > 0) {
                gte_swc2(13, 8, tri);
                gte_swc2(12, 16, tri);
                gte_swc2(14, 24, tri);
                za = *(u16 *) (za + 0x2AA);
                zc = *(u16 *) (zc + 0x2AA);
                za += zc;
                za <<= 1;
                za &= 0xFFC;
                za += ot;
                a = *(s32 *) za;
                b = (s32) tri & mask;
                FORGET(b);
                *(s32 *) za = b;
                a &= mask;
                a |= tag;
                *tri = a;
            }
            KEEP_ORDER();
            count--;
            cpu_addi(face, face, 4);
            tri += 8;
            KEEP_ORDER();
        } while (count != 0);
    }
    count = *face;
    face++;
    KEEP_ORDER();
    if (count != 0) {
        tag = 0x9000000;
        do {
            a = *face;
            b = (u32) a >> 6;
            c = (u32) a >> 14;
            d = (u32) a >> 22;
            a <<= 2;
            a &= 0x3FC;
            b &= 0x3FC;
            c &= 0x3FC;
            d &= 0x3FC;
            za = (u32) a >> 1;
            zc = (u32) c >> 1;
            a += base;
            b += base;
            c += base;
            d += base;
            gte_lwc2(12, 0, a);
            gte_lwc2(13, 0, b);
            gte_lwc2(14, 0, c);
            d = *(s32 *) d;
            gte_nop();
            gte_nop();
            gte_nclip();
            gte_mfc2(24, n);
            gte_nop();
            za += base;
            zc += base;
            n += bias;
            KEEP_ORDER();
            if (n > 0) {
                gte_swc2(12, 8, quad);
                gte_swc2(13, 16, quad);
                gte_swc2(14, 24, quad);
                quad[8] = d;
                za = *(u16 *) (za + 0x2AA);
                zc = *(u16 *) (zc + 0x2AA);
                za += zc;
                za <<= 1;
                za &= 0xFFC;
                za += ot;
                a = *(s32 *) za;
                b = (s32) quad & mask;
                FORGET(b);
                *(s32 *) za = b;
                a &= mask;
                a |= tag;
                *quad = a;
            }
            KEEP_ORDER();
            count--;
            cpu_addi(face, face, 4);
            quad += 10;
            KEEP_ORDER();
        } while (count != 0);
    }
    KEEP_ORDER();
}

__asm__(".text\n\tnop"); /* unused word between the two */

void MakeJointMatrix(SV *angles, s16 *m) {
    register s32 x __asm__("$8");
    register s32 y __asm__("$9");
    register s32 z __asm__("$10");
    register s32 sx __asm__("$11");
    register s32 sy __asm__("$12");
    register s32 sz __asm__("$13");
    register s32 sxcz __asm__("$14");
    register s32 sxsz __asm__("$15");
    register s32 cxcz __asm__("$24");
    register s32 cxsz __asm__("$25");
    register s32 v0 __asm__("$2");
    register s32 v1 __asm__("$3");
    register s32 t __asm__("$4");

    x = *(s32 *) angles;
    y = x >> 16;
    KEEP_ORDER();
    z = angles->vz;
    x = (u32) x >> 3;
    y = (u32) y >> 3;
    z = (u32) z >> 3;
    KEEP_ORDER();
    t = (s32) gSinTable;
    x &= 0x1FFE;
    y &= 0x1FFE;
    z &= 0x1FFE;
    x += t;
    y += t;
    z += t;
    sx = *(s16 *) x;
    sy = *(s16 *) y;
    sz = *(s16 *) z;
    x = ((s16 *) x)[0x400];
    y = ((s16 *) y)[0x400];
    z = ((s16 *) z)[0x400];
    gte_mtc2(8, y);
    gte_mtc2(9, z);
    gte_mtc2(10, sz);
    gte_nop();
    gte_nop();
    gte_gpf();
    gte_nop();
    gte_nop();
    t = -sy;
    m[6] = t;
    gte_mfc2(31, v0);
    gte_nop();
    gte_mfc2(9, v0);
    gte_mfc2(10, v1);
    m[0] = v0;
    m[3] = v1;
    gte_mtc2(8, sx);
    gte_mtc2(9, z);
    gte_mtc2(10, sz);
    gte_mtc2(11, y);
    gte_nop();
    gte_nop();
    gte_gpf();
    gte_nop();
    gte_nop();
    gte_mfc2(31, v0);
    gte_mfc2(9, sxcz);
    gte_mfc2(10, sxsz);
    gte_mfc2(11, t);
    gte_nop();
    m[7] = t;
    gte_mtc2(8, x);
    gte_mtc2(9, z);
    gte_mtc2(10, sz);
    gte_mtc2(11, y);
    gte_nop();
    gte_nop();
    gte_gpf();
    gte_nop();
    gte_nop();
    cpu_mult(sxsz, sy);
    gte_mfc2(31, v0);
    gte_mfc2(9, cxcz);
    gte_mfc2(10, cxsz);
    gte_mfc2(11, t);
    gte_nop();
    m[8] = t;
    gte_mtc2(8, sy);
    gte_mtc2(9, cxcz);
    gte_mtc2(10, cxsz);
    gte_mtc2(11, sxcz);
    gte_nop();
    gte_nop();
    gte_gpf();
    gte_nop();
    gte_nop();
    cpu_mflo(sx);
    sx >>= 12;
    gte_mfc2(31, v0);
    gte_mfc2(9, x);
    gte_mfc2(10, y);
    gte_mfc2(11, z);
    gte_nop();
    sy = z - cxsz;
    sz = sx + cxcz;
    sx = x + sxsz;
    z = y - sxcz;
    m[1] = sy;
    m[4] = sz;
    m[2] = sx;
    m[5] = z;
    KEEP_ORDER();
}
#endif

s32 ReadMotionBits(s32 n) {
    s32 bits = *(s32 *) 0x1F800380;
    s32 r;

    if (bits < 16) {
        *(s32 *) 0x1F800388 += *(*(u16 **) 0x1F800384)++ << bits;
        bits += 16;
    }
    r = *(s32 *) 0x1F800388;
    *(s32 *) 0x1F800380 = bits - n;
    *(s32 *) 0x1F800388 = r >> n;
    return r;
}

INCLUDE_RODATA("asm/nonmatchings/code_8004B334", gIdentityMatrix);

void DecodeMotion(u16 *src, u16 *dst, s32 frame, s32 n) {
    u16 *tbl = src + 1;
    u16 *out;
    s32 *cnt, *type;
    s32 i, v, w, base, bits, step, left, row;
    u16 *ptr;

    i = *src - 1;
    if (frame >= i - 1) {
        if (frame == i - 1 && (frame & 1)) {
            frame = i - 2;
        } else if (frame >= i) {
            frame = ((i - 1) & ~0xF) + 0x10;
        }
    }
    cnt = (s32 *) 0x1F800200;
    {
        u16 k = *tbl;
        out = (u16 *) 0x1F800300;
        *(s32 *) 0x1F800380 = 0;
        *(s32 *) 0x1F800388 = 0;
        *(u16 **) 0x1F800384 = src + k;
    }
    ptr = *(u16 **) 0x1F800384;
    i = ReadMotionBits(7) & 0x7F;
    ptr += i;
    for (i = 0; i < n; i++) {
        v = ReadMotionBits(12) & 0xFFF;
        if ((u32) (i - 1) >= 2) {
            v <<= 5;
        } else {
            v <<= 2;
        }
        *out++ = v;
        *cnt++ = 0;
    }
    *(u16 **) 0x1F800384 = ptr;
    *(s32 *) 0x1F800380 = 0;
    *(s32 *) 0x1F800388 = 0;
    left = frame & 0xF;
    if (left == 15) {
        left = 16;
    }
    if (frame >> 4 != 0) {
        s32 k = tbl[frame >> 4];
        *(s32 *) 0x1F800380 = 0;
        *(s32 *) 0x1F800388 = 0;
        left += 2;
        *(u16 **) 0x1F800384 = src + k;
    }
    for (row = 0; left > 0; left -= 2, row++) {
        type = (s32 *) 0x1F800100;
        cnt = (s32 *) 0x1F800200;
        ptr = *(u16 **) 0x1F800384;
        out = (u16 *) 0x1F800300;
        ptr += ReadMotionBits(7) & 0x7F;
        for (i = 0; i < n; i++) {
            if (*cnt == 0) {
                v = ReadMotionBits(4) & 0xF;
                if (v >= 8) {
                    *cnt = (ReadMotionBits(3) & 7) + 1;
                    v -= 8;
                }
                *type = v;
            } else {
                --*cnt;
            }
            if (*type != 0) {
                switch (*type) {
                case 0:
                case 1:
                    base = 1;
                    bits = 2;
                    break;
                case 2:
                    base = -4;
                    bits = 2;
                    break;
                case 3:
                    base = 1;
                    bits = 4;
                    break;
                case 4:
                    base = -16;
                    bits = 4;
                    break;
                case 5:
                    base = 1;
                    bits = 6;
                    break;
                case 6:
                    base = -64;
                    bits = 6;
                    break;
                case 7:
                    if (row == 0 && frame >= 16) {
                        bits = ReadMotionBits(12) & 0xFFF;
                        if ((u32) (i - 1) >= 2) {
                            *out = bits << 5;
                        } else {
                            *out = bits << 2;
                        }
                        goto next;
                    }
                    bits = (ReadMotionBits(12) << 2) & 0x3FFF;
                    if ((u32) (i - 1) >= 2) {
                        v = bits << 5;
                    } else {
                        v = (bits & 0xFFF) << 2;
                    }
                    bits >>= 12;
                    if (left == 1) {
                        switch (bits) {
case 1:
                            *out += (s16) (v - *out) / 2;
                            goto next;
                        case 2:
                            *out = v;
                            goto next;
                        case 3:
                            bits = (ReadMotionBits(10) << 2) & 0xFFF;
                            if ((u32) (i - 1) >= 2) {
                                *out = bits << 5;
                            } else if (bits & 0x800) {
                                *out = ((bits + 0x800) << 2) - 0x8000;
                            } else {
                                *out = bits << 2;
                            }
                            goto next;
                        case 0:
                            goto next;
                        }
                    } else {
                        if (bits == 3) {
                            ReadMotionBits(10);
                        }
                        *out = v;
                        goto next;
                    }
                    break;
                }
                v = base + (ReadMotionBits(bits) & ((1 << bits) - 1));
                if ((u32) (i - 1) >= 2) {
                    v <<= 5;
                } else {
                    v <<= 2;
                }
                if (left == 1) {
                    v /= 2;
                }
                *out += v;
            }
        next:
            type++;
            cnt++;
            out++;
        }
        *(u16 **) 0x1F800384 = ptr;
        *(s32 *) 0x1F800380 = 0;
        *(s32 *) 0x1F800388 = 0;
    }
    out = (u16 *) 0x1F800300;
    for (i = 0; i < n; i++) {
        *dst++ = *out++;
    }
}

void DecodeMotion();

void DecodePose(s32 data, s32 pose, s32 frame) {
    DecodeMotion(data, pose, frame, 0x39);
}

void DecodeRootMotion(s32 data, s32 pose, s32 frame) {
    DecodeMotion(data, pose, frame, 3);
}

s32 DecompressNlz(u8 *src, u8 *dst) {
    s32 unused;
    u8 *start = dst;
    s32 ctl;

    while ((ctl = *src++) != 0) {
        while (ctl >= 2) {
            if (ctl & 1) {
                *dst++ = *src++;
            } else {
                s32 v, n, i, lo;
                u8 *from;

                v = *src++;
                lo = *src++;
                v = (v << 8) + lo;
                n = v & 0x7FF;
                if (n == 0) {
                    n = 0x800;
                }
                from = dst - n;
                n = (v >> 11) & 0x1F;
                if (n == 0) {
                    n = 0x20;
                }
                for (i = 0; i < n; i++) {
                    *dst++ = *from++;
                }
            }
            ctl >>= 1;
        }
    }
    return dst - start;
}

s32 DecompressNlz();

s32 DecompressArcEntry(s32 index, s32 *arc, s32 dest) {
    s32 *entry;

    if (index > arc[0] - 1) {
        return 0;
    }
    entry = arc + index;
    return DecompressNlz((s8 *) arc + entry[1], dest);
}

void WrapReplayFrame(s32 *frame) {
    if (*frame < 0) {
        *frame += 152 * 256;
    }
    *frame %= 152;
}

void WrapReplayHalfFrame(s32 *frame) {
    if (*frame < 0) {
        *frame += 304 * 128;
    }
    *frame %= 304;
}

extern s32 gReplayStage[], D_800B79DC, gReplayState, gReplayWritePos, gReplayPos, gReplayStart, gReplaySeAhead, gReplaySlot, gReplaySkip;

void InitReplay(s32 mode) {
    s32 i;

    switch (mode) {
    case 0:
        for (i = 0; i < 1; i++) {
            gReplayStage[i] = 11;
        }
        break;
    case 1:
        D_800B79DC = 0;
        break;
    case 2:
        gReplayState = 7;
        gReplayWritePos = 0;
        gReplayPos = 0;
        gReplayStart = -2;
        gReplaySeAhead = 0;
        gReplaySlot = 0;
        gReplaySkip = 0;
        break;
    }
}

extern s32 gReplayWritePos;
extern s32 gReplayStart;

void MarkReplayStart(Fighter *p) {
    gReplayStart = ((gReplayWritePos - p->frame) - 0x1E) * 2;
    ((s32 (*)()) WrapReplayHalfFrame)(&gReplayStart);
}

extern s32 gReplayCharacters[][1];
typedef struct { s32 v; } S32;
typedef struct { s16 x, y, z, w; u8 pad[0x102C]; } Plr;
extern Plr gFighterCharacters[];
extern s32 gReplayMotionFiles[][1];
extern u16 gStage;
extern s32 gReplayState;
extern s32 gReplayPos;

void StartReplay(void) {
    s32 i, k, n;

    (*(s32 *) &gReplayStage) = gStage;
    for (i = 0; i < 2; i++) {
        gReplayCharacters[i][0] = gFighterCharacters[i].x;
        gReplayMotionFiles[i][0] = gFighterCharacters[i].w;
        gReplayCostumes[i][0] = gFighterCharacters[i].y;
    }
    if (gReplayStart >= 0) {
        k = 2;
        gReplayStart = (gReplayWritePos + 1) * 2;
        WrapReplayHalfFrame(&gReplayStart);
        gReplayState = k;
        gBlendHold = 20;
        gReplayPos = gReplayStart;
        InitSmoke();
        n = gReplayWritePos - (gReplayStart >> 1);
        WrapReplayFrame(&n);
        StartSmokeReplay(n);
        StartHitEffectReplay(n);
    } else {
        gReplayState = 5;
        gReplayStart = gReplayWritePos * 2 - 300;
        WrapReplayHalfFrame(&gReplayStart);
    }
    StopSmokeRecording();
    StopHitEffectRecording();
}

void func_80050E8C(void) {
}

typedef struct { s32 v[7]; } Rp;
typedef struct { u8 p0[0x2D8]; s32 rootPos[3]; u8 p2E4[0xD50]; } Mm;
extern Rp gReplayPositions[][2][152];
extern Rp gReplayLastPositions[2];
extern Mm gFighters[2];
extern s32 gReplaySlot;
extern s32 gReplaySkip;
extern s32 D_800B7A0C;

s32 UpdateReplay(void) {
    s32 n, i, j, r;

    n = gReplayWritePos * 2 - 2;
    if (n < 0) {
        n = 0x12E;
    }
    if (gReplayState == 2) {
        gReplayState = 3;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                gReplayLastPositions[i].v[j] = gFighters[i].rootPos[j];
                gFighters[i].rootPos[j] = gReplayPositions[gReplaySlot][i][gReplayPos >> 1].v[j];
            }
        }
        StartReplayCamera(&gFighters[0], &gFighters[1]);
        himoInit(&gFighters[0], &gFighters[1]);
    } else if (gReplayState == 3) {
        gReplayState = 1;
        gReplaySkip = 0;
    } else if (gReplayState == 1) {
        jprint("%f%H%VREPLAY", 1, 0x12C, 0x14);
        gReplayPos++;
        WrapReplayHalfFrame(&gReplayPos);
        if (gReplayPos == n || gReplaySkip != 0) {
            gReplayState = 4;
        }
        ReplaySe();
    } else if (gReplayState == 4) {
        gReplayState = 5;
        gBlendHold = 0x14;
    } else if (gReplayState == 6) {
        gReplayPos += 2;
        WrapReplayHalfFrame(&gReplayPos);
        if (gReplayPos == n) {
            D_800B7A0C = 0;
        }
        ReplaySe();
    }
    if (gReplayState == 7) {
        gReplayWritePos++;
        WrapReplayFrame(&gReplayWritePos);
        AdvanceSeRecording();
    }
    r = gReplayState;
    if (r == 5 || r == 7) {
        r = 0;
    }
    return r;
}

extern s32 D_800B7A0C;

s32 func_80051130(void) {
    return D_800B7A0C == 0;
}

extern s32 gReplaySkip;

void SkipReplay(void) {
    gReplaySkip = 1;
}

void ReplayPosition(Fighter *p) {
    s32 n, i, side, k;

    side = p != (Fighter *) &gFighters;
    if (gReplayState == 1 || gReplayState == 3 || gReplayState == 6) {
        n = (gReplayPos >> 1) + 1;
        WrapReplayFrame(&n);
        for (i = 0; i < 3; i++) {
            if (gReplayPos & 1) {
                (&p->rootX)[i] = (gReplayPositions[gReplaySlot][side][gReplayPos >> 1].v[i] + gReplayPositions[gReplaySlot][side][n].v[i]) / 2;
            } else {
                (&p->rootX)[i] = gReplayPositions[gReplaySlot][side][gReplayPos >> 1].v[i];
            }
        }
        if (gReplayState == 6 && gReplayPos == 2) {
            StartReplayCamera(&((Fighter *) &gFighters)[0], &((Fighter *) &gFighters)[1]);
            himoInit(&((Fighter *) &gFighters)[0], &((Fighter *) &gFighters)[1]);
        }
    } else if (gReplayState == 4) {
        for (i = 0; i < 3; i++) {
            (&p->rootX)[i] = gReplayLastPositions[side].v[i];
        }
    }
    if (gReplayState == 7) {
        k = gReplayWritePos;
        for (i = 0; i < 3; i++) {
            gReplayPositions[0][side][k].v[i] = (&p->rootX)[i];
        }
    }
}

extern s32 gReplayState;
extern s32 gReplaySlot;
extern s32 gReplayPos;
typedef struct { s32 motion, frame, rootPos[3]; u16 angle[3], p1A; } Sample;
extern Sample gReplayFrames[][2][152];
extern Sample gReplaySaved[];
extern Mm gFighters[2];

void ReplayAngles(Fighter *p, u16 *angle) {
    s32 side = p != (Fighter *) &gFighters;

    if (gReplayState == 3) {
        gReplaySaved[side].angle[0] = angle[0];
        gReplaySaved[side].angle[1] = angle[1];
        gReplaySaved[side].angle[2] = angle[2];
    }
    if (gReplayState == 1 || gReplayState == 3 || gReplayState == 6) {
        s32 frame = gReplayPos >> 1;
        s32 slot = gReplaySlot;

        angle[0] = gReplayFrames[slot][side][frame].angle[0];
        angle[1] = gReplayFrames[slot][side][frame].angle[1];
        angle[2] = gReplayFrames[slot][side][frame].angle[2];
    } else if (gReplayState == 4) {
        angle[0] = gReplaySaved[side].angle[0];
        angle[1] = gReplaySaved[side].angle[1];
        angle[2] = gReplaySaved[side].angle[2];
    }
    if (gReplayState == 7) {
        s32 frame = gReplayWritePos;

        gReplayFrames[0][side][frame].angle[0] = angle[0];
        gReplayFrames[0][side][frame].angle[1] = angle[1];
        gReplayFrames[0][side][frame].angle[2] = angle[2];
    }
}

extern s32 gReplayState, gReplayWritePos;
extern Sample gReplayFrames[][2][152];

void RecordMotion(s32 *p) {
    s32 side = p != gFighters;

    if (gReplayState == 7) {
        gReplayFrames[0][side][gReplayWritePos].motion = p[11];
        gReplayFrames[0][side][gReplayWritePos].frame = ((Fighter *) p)->frame;
    }
}

extern Sample gReplayFrames[][2][152];
extern Sample gReplaySaved[];

void ReplayMotion(Fighter *p) {
    s32 side = p != (Fighter *) &gFighters;

    if (gReplayState == 3) {
        gReplaySaved[side].motion = p->motion;
        gReplaySaved[side].frame = p->frame;
    }
    if (gReplayState == 1 || gReplayState == 3 || gReplayState == 6) {
        p->motion = p->rootMotion = (Motion *) gReplayFrames[gReplaySlot][side][gReplayPos >> 1].motion;
        p->frame = gReplayFrames[gReplaySlot][side][gReplayPos >> 1].frame;
    } else if (gReplayState == 4) {
        p->motion = p->rootMotion = (Motion *) gReplaySaved[side].motion;
        p->frame = gReplaySaved[side].frame;
    }
}

extern s32 gReplaySeAhead;
extern s32 gReplaySes;

void AdvanceSeRecording(void) {
    s32 frame;

    if (gReplaySeAhead > 0) {
        gReplaySeAhead -= 1;
    }
    frame = gReplayWritePos + gReplaySeAhead;
    ((s32 (*)()) WrapReplayFrame)(&frame);
    ((u8 (*)[2]) &gReplaySes)[frame][0] = 0;
}

extern s32 gReplaySeNumbers;

void RecordSe(s32 bank, s32 se, s32 player) {
    s32 frame;

    if (gReplayState == 7) {
        frame = gReplayWritePos + gReplaySeAhead;
        ((s32 (*)()) WrapReplayFrame)(&frame);
        gReplaySeAhead += 1;
        ((u8 (*)[2]) &gReplaySes)[frame][0] = bank + 1;
        ((u8 (*)[2]) &gReplaySeNumbers)[frame][0] = se | (player << 7);
    }
}

s32 StartSe();

void ReplaySe(void) {
    s32 i;
    u8 se;

    if (!(gReplayPos & 1)) {
        i = (gReplayPos >> 1) * 2 + gReplaySlot * 304;
        se = ((u8 *) &gReplaySes)[i];
        if (se != 0) {
            StartSe(se - 1, ((u8 *) &gReplaySeNumbers)[i] & 0x7F, ((u8 *) &gReplaySeNumbers)[i] >> 7);
        }
    }
}

s32 IsReplayWholeFrame(void) {
    return (gReplayPos ^ 1) & 1;
}

void func_80051998(void) {
}


s32 GetReplayCharacter(s32 a, s32 b) {
    return (gReplayCostumes[a][b] != 0 && gReplayCharacters[a][b] == 8) ? 0x10 : gReplayCharacters[a][b];
}

void func_80051A04(void) {
}

extern s32 gFighterModels;

void *GetFighterModelBuffer(s32 side) {
    return (s8 *) &gFighterModels + (side * 0x6300);
}

void *GetArcEntry(s32 no, u8 *arc) {
    s32 *e = (s32 *) (no * 8 + (s32) arc);
    s32 n = *(s32 *) arc;
    s32 off = e[1];
    s32 size = e[2];

    if (n - 1 < no) {
        return 0;
    }
    {
        s32 skip = (off >> 2) * 4;

        arc += skip;
        if (off & 3) {
            printf("ERROR! arc file\n");
            printf("     in src_p  = %x\n", arc - skip);
            printf("     dataNo    = %x   n_data = %x\n", no, n);
            printf("     ret src_p = %x\n", arc);
            printf("     size      = %x   offset = %x\n", size, off);
            exit(1);
        }
    }
    return arc;
}

s32 GetArcCount(s32 *arc) {
    return *arc;
}

typedef struct { s32 count; struct { s32 offset, size; } entries[1]; } Arc;

s32 GetArcEntrySize(s32 index, Arc *arc) {
    return (index + arc->entries)->size;
}

extern s32 gLoadedModelIds;

void ForgetLoadedModel(s32 side) {
    ((s32 *) &gLoadedModelIds)[side] = -1;
}
