#ifndef FIGHTER_H
#define FIGHTER_H

/*
 * The objects the fight code works on. Fields still called fXX have an unknown purpose, pXX is never touched.
 * Angles run 0-0xFFFF for a full turn. Y grows downwards, so a height above the floor is negative.
 * Some files declare a smaller local version of these structs where the original only matches with other types.
 */

/*
 * Low byte of stateFlags and attackFlags. For a fighter it is the stance and guard; for an attack, the stances it
 * hits and the guards that stop it.
 */
#define GUARD_STAND  0x01
#define GUARD_CROUCH 0x02
#define GUARDS       (GUARD_STAND | GUARD_CROUCH)
#define STANCE_STAND  0x10
#define STANCE_CROUCH 0x20
#define STANCE_DOWN   0x40
#define STANCES_UP    (STANCE_STAND | STANCE_CROUCH)
/* In this stance and not lying down. The original reads damage and stateFlags as one word, so these were probably bitfields */
#define HAS_STANCE(p, stance) ((*(s32 *) &(p)->damage & ((stance) | STANCE_DOWN) << 16) == (stance) << 16)

/* High byte of stateFlags. The names come from the texts of DebugShowFighterState: GO, BACK, LOW, SP. 0x1000 and 0x2000 are unknown */
#define STATE_GO      0x100
#define STATE_BACK    0x200
#define STATE_LOW     0x400
#define STATE_SPECIAL 0x800

/* High byte of attackFlags, from the same function: LOW, HI, NEAR, MID, FAR, SP */
#define ATTACK_LOW     0x100
#define ATTACK_HIGH    0x200
#define ATTACK_NEAR    0x400
#define ATTACK_MID     0x800
#define ATTACK_FAR     0x1000
#define ATTACK_SPECIAL 0x2000
#define ATTACK_RANGES  (ATTACK_NEAR | ATTACK_MID | ATTACK_FAR)

/* One way out of a move: when `command` is entered between two frames, switch to another move. The list ends with command -1 */
typedef struct {
    /* 0x0 */ s16 command;      /* buttons, or a negative number for a special input, see CheckKeyCondition */
    /* 0x2 */ s16 arg;          /* number that `condition` compares with */
    /* 0x4 */ u16 target;       /* move number << 6 | how to switch, see ShiftMotion */
    /* 0x6 */ u8 condition;     /* see CheckCancelCondition */
    /* 0x7 */ u8 from, to;      /* frames in which the command counts */
    /* 0x9 */ u8 at;            /* frame at which the switch happens */
} Cancel;

typedef struct {
    s16 frame, kind;
} MotionEffect;

/* A move */
typedef struct {
    /* 0x00 */ s16 *anim;       /* pose data, anim[0] is the number of frames */
    /* 0x04 */ Cancel *cancels;
    /* 0x08 */ s16 next;        /* move that follows, used for blending */
    /* 0x0A */ u16 turn;        /* added to the angle when the move is over */
    /* 0x0C */ u8 damage;
    /* 0x0D */ u8 airStart, airEnd; /* frames spent moving or in the air */
    /* 0x0F */ u8 fF;                  /* bit 1: the move carries the body along (movesBody) */
    /* 0x10 */ u8 flags;
    /* 0x11 */ u8 holdFrame;    /* waits here for a later cancel or for the landing */
    /* 0x12 */ u16 stateFlags;  /* GUARD_, STANCE_, STATE_ */
    /* 0x14 */ u16 sounds[3];
    /* 0x1A */ s16 speed;
    /* 0x1C */ MotionEffect *effects;
    /* 0x20 */ u8 hitStart, hitEnd; /* frames in which it can hit; hitStart 0: not an attack */
    /* 0x22 */ u8 hitFrom1, hitTo1, hitFrom2, hitTo2; /* bones that hit, below 0xB is an arm */
    /* 0x26 */ u8 bodyShape;    /* which body spheres are off, see UpdateBodySpheres */
    /* 0x27 */ u8 hitStop;      /* frames the victim freezes */
    /* 0x28 */ u16 attackFlags; /* GUARD_, STANCE_, ATTACK_ */
    /* 0x2A */ s16 reaction;    /* index of the HitReaction */
} Motion;

/* What an attack does to its victim: push angle and distance per frame, and the move to switch to */
typedef struct {
    /* 0x00 */ u16 angle, p2;
    /* 0x04 */ s32 knockback;
    /* 0x08 */ u16 counterAngle, pA;
    /* 0x0C */ s32 counterKnockback;
    /* 0x10 */ u16 downAngle, p12;
    /* 0x14 */ s32 downKnockback;
    /* 0x18 */ s32 guardKnockback;
    /* 0x1C */ s16 crouchHit, crouchHitBack, crouchCounter, crouchGuard;
    /* 0x24 */ s16 hit, hitBack, counter, guard;
    /* 0x2C */ s16 downHit;
} HitReaction;

typedef struct { s32 x0, y0, z0, x1, y1, z1; } HitSegment;
typedef struct { s32 x, y, z, r, r2; } HurtSphere;
typedef struct { s32 x, y, z, r; } BodySphere;
typedef struct { s16 m[3][3]; s32 t[3]; } FighterMatrix;
/* Sony's GsCOORDINATE2 */
typedef struct { s32 flg; FighterMatrix coord, workm; void *param, *super, *sub; } FighterCoord;
/* Sony's GsDOBJ2 with room for the drawing packets */
typedef struct { s32 attribute; FighterCoord *coord2; s32 *tmd; u8 pC[8]; s32 *packets[2]; u8 p1C[8]; } FighterPart;
typedef struct { s16 vx, vy, vz, pad; } FighterAngle;

typedef struct {
    /* 0x000 */ s16 player;             /* 0 or 1 */
    /* 0x002 */ s16 rotX, rotY, rotZ;   /* rotY is the way it faces */
    /* 0x008 */ s32 posX, posY, posZ;
    /* 0x014 */ s16 id_model;           /* character, the game's own name for it */
    /* 0x016 */ s16 costume;
    /* 0x018 */ s16 isDevil;
    /* 0x01A */ s16 motionFile;
    /* 0x01C */ s16 roundsWon;
    /* 0x01E */ s16 matchResult;        /* 1 won, -1 lost */
    /* 0x020 */ s16 roundResult;        /* 1 won, -1 lost */
    /* 0x022 */ s16 endPose;            /* 1 or 2 when it won, -1 when it lost */
    /* 0x024 */ Motion *rootMotion;     /* the move that the root position is taken from, mostly `motion` */
    /* 0x028 */ s16 rootFrame, p2A;
    /* 0x02C */ Motion *motion;
    /* 0x030 */ s16 frame, prevFrame;   /* counts from 1 */
    /* 0x034 */ s16 damage;             /* these four are copied from `motion` */
    /* 0x036 */ u16 stateFlags;
    /* 0x038 */ u16 attackFlags;
    /* 0x03A */ u16 guardFlags;
    /* 0x03C */ s16 inHitReaction;
    /* 0x03E */ s16 hitLanded;          /* this move has hit */
    /* 0x040 */ s16 holdFrames;         /* frames left to wait at holdFrame, -1 none */
    /* 0x042 */ s16 nextHoldFrames;
    /* 0x044 */ s16 hitDone;            /* this move cannot hit again */
    /* 0x046 */ s16 inThrow;
    /* 0x048 */ s16 isThrowing;
    /* 0x04A */ s16 playDir;            /* 1 forwards, -1 backwards */
    /* 0x04C */ s16 isThrown;
    /* 0x04E */ s16 soundSeq;           /* -1 none */
    /* 0x050 */ s16 homingState, p52;   /* 1 waits, 2 moves to the opponent */
    /* 0x054 */ s32 homingX, homingZ;
    /* 0x05C */ s16 juggleCount;        /* hits taken since leaving the floor, 0 on the floor */
    /* 0x05E */ s16 airVelY;
    /* 0x060 */ s32 airVelBack;
    /* 0x064 */ s16 rootMode;           /* 0 the pose moves the root, 1 not, 2 only up and down */
    /* 0x066 */ s16 f66;
    /* 0x068 */ s16 turnMode;
    /* 0x06A */ s16 hitStop;
    /* 0x06C */ s16 wasHit;             /* 0x6C to 0x71 and 0x8E to 0x99 only hold for one frame */
    /* 0x06E */ s16 hasHit;
    /* 0x070 */ s16 hasMissed;
    /* 0x072 */ s16 numHitSegments;
    /* 0x074 */ s16 throwDamageNow;
    /* 0x076 */ u8 p76[0xA];
    /* 0x080 */ s16 foeAngleAbs, turnAngleAbs;
    /* 0x084 */ u16 foeAngle, turnAngle;
    /* 0x088 */ s16 motionStarted;
    /* 0x08A */ s16 turnFrom;
    /* 0x08C */ s16 inAir;
    /* 0x08E */ s16 hasLanded;
    /* 0x090 */ s16 hasFallen;
    /* 0x092 */ s16 knockedOut;
    /* 0x094 */ s16 wasDamaged;         /* hit by a move with damage, or in the air */
    /* 0x096 */ s16 damageTaken;
    /* 0x098 */ s16 counterHit;
    /* 0x09A */ s16 invincible;         /* frames left */
    /* 0x09C */ s16 pushFrames, pushSpeed;
    /* 0x0A0 */ s16 knockbackFrames, pushAngle;
    /* 0x0A4 */ s16 *knockback;
    /* 0x0A8 */ s16 turnFrames, turnSpeed;
    /* 0x0AC */ s16 mashLeft, soundPos; /* mashLeft: button presses until it can get up */
    /* 0x0B0 */ s16 soundTime;
    /* 0x0B2 */ s16 nextFrame;
    /* 0x0B4 */ s16 nextShift, pB6;     /* how to switch, see ShiftMotion */
    /* 0x0B8 */ Motion *nextMotion;
    /* 0x0BC */ HitReaction *reaction;  /* what the opponent's move would do to this one */
    /* 0x0C0 */ s16 foeDir;             /* angle from here to the opponent */
    /* 0x0C2 */ s16 foeDirSide;         /* foeDir, or its opposite when it looks away */
    /* 0x0C4 */ s16 drawRotY, pC6;
    /* 0x0C8 */ HitSegment hitSegments[4];
    /* 0x128 */ HurtSphere hurtSpheres[4]; /* attacks are tested against these: head, waist, legs */
    /* 0x178 */ BodySphere bodySpheres[4]; /* these keep the fighters apart */
    /* 0x1B8 */ s32 separateX, separateY, separateZ;
    /* 0x1C4 */ s32 life, maxLife;      /* 16.16 fixed point */
    /* 0x1CC */ s16 lifeRatio;          /* 0x1000 is full */
    /* 0x1CE */ u8 p1CE[0x22];
    /* 0x1F0 */ s16 controller, p1F2;   /* 1 and 2 are the pads, above that the CPU */
    /* 0x1F4 */ s32 inputPos;
    /* 0x1F8 */ u8 input;               /* buttons just pressed << 4 | direction as on a number pad, 5 is none */
    /* 0x1F9 */ u8 inputLog[60];
    /* 0x235 */ u8 p235;
    /* 0x236 */ u16 rawInputLog[60];
    /* 0x2AE */ u8 p2AE[2];
    /* 0x2B0 */ s32 heldButton1, heldButton2, heldButton3, heldButton4; /* frames of the log in which each is down */
    /* 0x2C0 */ s32 rootFlg;            /* the start of the root's GsCOORDINATE2 */
    /* 0x2C4 */ s16 rootMatrix[10];
    /* 0x2D8 */ s32 rootX, rootY, rootZ;
    /* 0x2E4 */ u8 p2E4[0x2C];
    /* 0x310 */ FighterPart parts[19];
    /* 0x5BC */ FighterCoord joints[2]; /* there are 18, 0 is the waist */
    /* 0x65C */ u8 p65C[0x38];
    /* 0x694 */ s32 headX, headY, headZ; /* joints[2].workm.t */
    /* 0x6A0 */ u8 p6A0[0x55C];         /* the other joints; position of joint n is at 0x5F4 + 0x50 * n */
    /* 0xBFC */ s16 screenPos, screenDepth;
    /* 0xC00 */ FighterAngle jointAngles[18], blendStep[18];
    /* 0xD20 */ s16 rootPose[3], rootBlendStep[3];
    /* 0xD2C */ s32 blendMode, blendWeight;
    /* 0xD34 */ Motion *blendMotion;
    /* 0xD38 */ u8 pD38[0x40];
    /* 0xD78 */ FighterPart shadowParts[19];
    /* 0x1024 */ s32 *shadowStart[2], *shadowEnd[2];
} Fighter;

typedef struct { u16 near, middle, far, keep; } CpuRange;

/* The computer opponent's mind, one per fighter. Chances are out of 10000 */
typedef struct {
    /* 0x00 */ s32 player;
    /* 0x04 */ s32 time, timeLimit;
    /* 0x0C */ s16 pad, pE;             /* buttons it holds */
    /* 0x10 */ u16 *command;
    /* 0x14 */ s16 f14, p16;
    /* 0x18 */ Motion *motion;          /* its own move and frame when it last looked */
    /* 0x1C */ s16 frame, p1E;
    /* 0x20 */ s32 comboLength;
    /* 0x24 */ s32 comboCount, comboPick;
    /* 0x2C */ Cancel *combos[10];
    /* 0x54 */ s32 inSpecial, specialCount; /* in a special stance, and the moves out of it */
    /* 0x5C */ Cancel *specials[10];
    /* 0x84 */ Motion *foeMotion;
    /* 0x88 */ s16 foeFrame, p8A;
    /* 0x8C */ s32 isGuarding;
    /* 0x90 */ s32 reactWait;           /* does not react to attacks while above 0 */
    /* 0x94 */ s16 *script;             /* command being entered */
    /* 0x98 */ CpuRange *range, *foeRange;
    /* 0xA0 */ s32 *skillTable;
    /* 0xA4 */ s32 throwEscapeChance;
    /* 0xA8 */ s32 guardChance;
    /* 0xAC */ s32 fAC;
    /* 0xB0 */ s32 counterChance;
    /* 0xB4 */ s32 fB4;
    /* 0xB8 */ s32 comboChance;
    /* 0xBC */ s32 idleMoveChance;
    /* 0xC0 */ s32 attackDelay;
    /* 0xC4 */ s32 spacingTime, nextSpacingTime;
    /* 0xCC */ s16 debugX, debugY;     /* where the debug text goes */
    /* 0xD0 */ s32 skill;               /* 0-9 */
} Cpu;

/* A move the computer could do now */
typedef struct {
    /* 0x0 */ s32 f0;
    /* 0x4 */ Cancel *cancel;
    /* 0x8 */ Motion *motion;
} CpuOption;

/* For places where only the raw access gives the original code: M2C_FIELD(p, u16 *, OFFSET(Fighter, life)) */
#define OFFSET(type, member) ((s32) &((type *) 0)->member)

#endif
