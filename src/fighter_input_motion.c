#include "common.h"
#include "fighter.h"

extern const u16 gDirectionMap[][9];

void UpdateInputHistory(p, side, pad, cur) Fighter *p; s16 side; u16 pad; u16 cur; {
    s16 r; s32 i, k, dir;
    const u16 *t;
    s32 old;
    u16 m;

    p->inputPos = (u32) p->inputPos < 59 ? p->inputPos + 1 : 0;
    dir = 5;
    if ((u16) side < 2) {
        t = gDirectionMap[(s16) side];
        for (i = 1; i < 10; i++) {
            if (*t++ == (pad & 0xF000)) {
                break;
            }
        }
        if (i < 10) {
            dir = i;
        }
    }
    i = (pad >> 3) & 0x10;
    r = i;
    if (pad & 0x10) {
        r = r | 0x20;
    }
    if (pad & 0x40) {
        r |= 0x40;
    }
    if (pad & 0x20) {
        r |= 0x80;
    }
    p->input = r | dir;
    r = 0;
    if (cur & 0x80) {
        r = 0x10;
        p->heldButton1++;
    }
    if (cur & 0x10) {
        r |= 0x20;
        p->heldButton2++;
    }
    if (cur & 0x40) {
        r |= 0x40;
        p->heldButton3++;
    }
    if (cur & 0x20) {
        r |= 0x80;
        p->heldButton4++;
    }
    p->inputLog[p->inputPos] = r | dir;
    old = p->rawInputLog[p->inputPos];
    if (old & 0x80) {
        p->heldButton1--;
    }
    if (old & 0x10) {
        p->heldButton2--;
    }
    if (old & 0x40) {
        p->heldButton3--;
    }
    if (old & 0x20) {
        p->heldButton4--;
    }
    p->rawInputLog[p->inputPos] = cur;
}

s32 MatchButtons(o, k, c, d) u16 o; s32 k; u8 c; u8 d; {
    u16 m = k;
    u8 n, l;
    s32 unused[4];
    s32 r = 0;

    if ((k & 0x1F) == 0x10) {
        return 1;
    }
    if (k & 0x10) {
        return ((m & 0xF) & ((d & 0xFF) >> 4)) != 0;
    }
    if ((m & 0xF) == 0 && ((d & 0xFF) >> 4) == 0) {
        return 1;
    }
    r = 0;
    n = m & 0xF;
    if (n & ((d & 0xFF) >> 4)) {
        r = n == (n & ((c & 0xFF) >> 4));
    }
    return r;
}

s32 IsDoubleTap(Fighter *a, s32 dir, s32 n) {
    s32 i = a->inputPos;
    s32 c, r = 0;

    if (dir == (a->inputLog[i] & 0xF)) {
        i = i > 0 ? i - 1 : 59;
        if ((a->inputLog[i] & 0xF) == 5) {
            n--;
            while (n > 0) {
                i = i > 0 ? i - 1 : 59;
                c = a->inputLog[i] & 0xF;
                if (c != 5) {
                    if (dir == c) {
                        break;
                    }
                    return r;
                }
                n--;
            }
            while (n > 0) {
                i = i > 0 ? i - 1 : 59;
                if (dir != (a->inputLog[i] & 0xF)) {
                    break;
                }
                n--;
            }
            if (n > 0) {
                r = 1;
            }
        }
    }
    return r;
}

s32 IsForwardDoubleTap(Fighter *a) {
    return IsDoubleTap(a, 6, 0x14);
}

s32 IsBackDoubleTap(Fighter *a) {
    return IsDoubleTap(a, 4, 0x14);
}

s32 MatchCommandStep(x, y) u16 x; u16 y; {
    u16 a;
    s32 b;

    if ((x & 0xF) != (y & 0xF)) {
        return 0;
    }
    x = a = x >> 8;
    b = (u8) y >> 4;
    if ((a & 0x1F) == 0x10) {
        return 1;
    }
    if (a & 0x10) {
        return b & x;
    }
    return (a & 0xF) == b;
}

extern const s16 gCommand12[];
extern const s16 gCommand13[];
extern const s16 gCommand14[];
extern const s16 gCommand15[];
extern const s16 gCommand16[];
extern const s16 gCommand17[];
extern const s16 gCommand18[];
extern const s16 gCommand19[];
extern const s16 gCommand20[];
extern const s16 gCommand21[];
extern const s16 gCommand22[];
extern const s16 gCommand23[];
extern const s16 gCommand24[];
extern const s16 gCommand25[];
extern const s16 gCommand26[];
extern const s16 gCommand27[];
extern const s16 gCommand28[];
extern const s16 gCommand29[];
extern const s16 gCommand30[];
extern const s16 gCommand31[];
extern const s16 gCommand32[];
extern const s16 gCommand33[];
extern const s16 gCommand34[];
extern const s16 gCommand35[];
extern const s16 gCommand36[];
extern const s16 gCommand37[];
extern const s16 gCommand38[];
extern const s16 gCommand39[];
extern const s16 gCommand40[];
extern const s16 gCommand41[];
extern const s16 gCommand42[];

s32 MatchCommand(Fighter *p, const s16 *cmd) {
    s32 pos = p->inputPos;
    s32 n = cmd[0];
    s32 r = 0;
    s16 *s = cmd + 1;
    u16 c;
    u8 h;

    while (*s != 0) {
        s++;
    }
    s--;
    c = *s;
    if ((c & 0xF) == c) {
        pos = (u32) pos < 0x3B ? pos + 1 : 0;
    } else {
        h = p->inputLog[pos];
        if ((c & 0xF) != (h & 0xF)) {
            return r;
        }
        if (!MatchButtons(p, c >> 8, p->input, h)) {
            return r;
        }
        s--;
        if (s == cmd) {
        found:
            r = 1;
            goto end;
        }
        c = *s;
    }
    while (n > 0) {
        pos = pos > 0 ? pos - 1 : 0x3B;
        h = p->inputLog[pos];
        if (MatchCommandStep(c, h)) {
            s--;
            if (s == cmd) {
                goto found;
            }
            c = *s;
            n--;
        } else {
            if (h >> 4) {
                return r;
            }
            n--;
        }
    }
end:
    return r;
}

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand2);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand3);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand12);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand13);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand14);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand15);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand16);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand17);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand18);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand19);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand20);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand21);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand22);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand23);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand24);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand25);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand26);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand27);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand28);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand29);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand30);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand31);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand32);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand33);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand34);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand35);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand36);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand37);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand38);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand39);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand40);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand41);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gCommand42);

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", gDirectionMap);

typedef struct { u8 p0[0x1F4]; s32 inputPos; u8 input, inputLog; u8 p1FA[0xB6]; s32 heldButton1, heldButton2, heldButton3, heldButton4; } Ob2;

s32 CheckKeyCondition(Ob2 *o, s16 *key) {
    s16 h = *key;
    s16 k = h;
    s32 b;
    s32 pad;

    if (!(k & 0xC000)) {
        b = ((Ob2 *) ((u8 *) o + o->inputPos))->inputLog;
        if ((k & 0x3FE0) && !(h >> ((b & 0xF) + 4) & 1)) {
            return 0;
        }
        return MatchButtons(o, k, o->input, b);
    }
    switch ((s16) k) {
    case -2:
        return IsForwardDoubleTap(o);
    case -3:
        return IsBackDoubleTap(o);
    case -8:
        return o->heldButton1 >= 4;
    case -9:
        return o->heldButton2 >= 4;
    case -10:
        return o->heldButton3 >= 4;
    case -11:
        return o->heldButton4 >= 4;
    case -12:
        return MatchCommand(o, gCommand12);
    case -13:
        return MatchCommand(o, gCommand13);
    case -14:
        return MatchCommand(o, gCommand14);
    case -15:
        return MatchCommand(o, gCommand15);
    case -16:
        return MatchCommand(o, gCommand16);
    case -17:
        return MatchCommand(o, gCommand17);
    case -18:
        return MatchCommand(o, gCommand18);
    case -19:
        return MatchCommand(o, gCommand19);
    case -20:
        return MatchCommand(o, gCommand20);
    case -21:
        return MatchCommand(o, gCommand21);
    case -22:
        return MatchCommand(o, gCommand22);
    case -23:
        return MatchCommand(o, gCommand23);
    case -24:
        return MatchCommand(o, gCommand24);
    case -25:
        return MatchCommand(o, gCommand25);
    case -26:
        return MatchCommand(o, gCommand26);
    case -27:
        return MatchCommand(o, gCommand27);
    case -28:
        return MatchCommand(o, gCommand28);
    case -29:
        return MatchCommand(o, gCommand29);
    case -30:
        return MatchCommand(o, gCommand30);
    case -31:
        return MatchCommand(o, gCommand31);
    case -32:
        return MatchCommand(o, gCommand32);
    case -33:
        return MatchCommand(o, gCommand33);
    case -34:
        return MatchCommand(o, gCommand34);
    case -35:
        return MatchCommand(o, gCommand35);
    case -36:
        return MatchCommand(o, gCommand36);
    case -37:
        return MatchCommand(o, gCommand37);
    case -38:
        return MatchCommand(o, gCommand38);
    case -39:
        return MatchCommand(o, gCommand39);
    case -40:
        return MatchCommand(o, gCommand40);
    case -41:
        return MatchCommand(o, gCommand41);
    case -42:
        return MatchCommand(o, gCommand42);
    default:
        printf("Illegal KEY condition [%04x]\n", k);
        break;
    case -1:
        break;
    }
    return 0;
}

extern s32 gCommand2;
extern s32 gCommand3;

s32 *GetCommand(s32 command) {
    s16 index;

    index = command + 0x2A;
    switch (index) {
    case 40:
        return &gCommand2;
    case 39:
        return &gCommand3;
    case 30:
        return (s32 *) gCommand12;
    case 29:
        return (s32 *) gCommand13;
    case 28:
        return (s32 *) gCommand14;
    case 27:
        return (s32 *) gCommand15;
    case 26:
        return (s32 *) gCommand16;
    case 25:
        return (s32 *) gCommand17;
    case 24:
        return (s32 *) gCommand18;
    case 23:
        return (s32 *) gCommand19;
    case 22:
        return (s32 *) gCommand20;
    case 21:
        return (s32 *) gCommand21;
    case 20:
        return (s32 *) gCommand22;
    case 19:
        return (s32 *) gCommand23;
    case 18:
        return (s32 *) gCommand24;
    case 17:
        return (s32 *) gCommand25;
    case 16:
        return (s32 *) gCommand26;
    case 15:
        return (s32 *) gCommand27;
    case 14:
        return (s32 *) gCommand28;
    case 13:
        return (s32 *) gCommand29;
    case 12:
        return (s32 *) gCommand30;
    case 11:
        return (s32 *) gCommand31;
    case 10:
        return (s32 *) gCommand32;
    case 9:
        return (s32 *) gCommand33;
    case 8:
        return (s32 *) gCommand34;
    case 7:
        return (s32 *) gCommand35;
    case 6:
        return (s32 *) gCommand36;
    case 5:
        return (s32 *) gCommand37;
    case 4:
        return (s32 *) gCommand38;
    case 3:
        return (s32 *) gCommand39;
    case 2:
        return (s32 *) gCommand40;
    case 1:
        return (s32 *) gCommand41;
    case 0:
        return (s32 *) gCommand42;
    default:
        return NULL;
    }
}

INCLUDE_RODATA("asm/nonmatchings/fighter_input_motion", D_800107A0);

s32 printf();
extern s32 gCommonAnims;
extern Motion gCommonMotions[];

void InitCommonMotions(void) {
    Motion *m;
    u32 i;

    printf("cmn mot data init start\n");
    i = 0;
    m = gCommonMotions;
    do {
        u32 anim = m->anim;

        i++;
        if (anim < (u32) &gCommonAnims) {
            m->anim = (s16 *) ((s8 *) &gCommonAnims + (&gCommonAnims)[anim]);
        }
        m++;
    } while (i < 0xA7);
    printf("cmn mot data init end\n");
}

s32 LoadMotionData();

void LoadMotions(Fighter *p, Fighter *q) {
    LoadMotionData(p->motionFile, 0x80140000);
    LoadMotionData(q->motionFile, 0x80194000);
}

typedef struct { s16 *anim; Cancel *cancels; s16 next; u8 pA[6]; u8 flags; u8 p11; u16 stateFlags; u8 p14[8]; s32 effects; u8 hitStart; u8 p21[7]; u16 attackFlags; u8 p2A[2]; } Mot;
typedef struct { s32 done, list, mv, ev, me, n; } Hdr;
extern s32 gMotions;
extern u8 gMotionMissing[2][586];

void InitMotions(void) {
    s16 i;
    s32 j, k, l;
    Hdr *h;
    Mot *a, *m;
    Cancel *c;
    MotionEffect *d;
    s32 *v;

    for (i = 0, h = (Hdr *) 0x80140000; i < 2; i++, h = (Hdr *) 0x80194000) {
        if (h->done == 0) {
            printf("p%d mot data init start\n", i);
            ((Mot ** *) &gMotions)[i] = (Mot **) ((s32) h + h->list);
            a = (Mot *) ((s32) h + h->mv);
            c = (Cancel *) ((s32) h + h->ev);
            d = (MotionEffect *) ((s32) h + h->me);
            for (j = 0; j < 586; j++) {
                if ((s32) ((Mot ** *) &gMotions)[i][j] == -1) {
                    gMotionMissing[i][j] = 1;
                } else {
                    gMotionMissing[i][j] = 0;
                    v = (s32 *) &((Mot ** *) &gMotions)[i][j];
                    if (*v & 0x40000000) {
                        *v = &((Mot *) &gCommonMotions)[*v];
                    } else {
                        *v = &a[*v];
                    }
                }
            }
            printf("mot dat su:%d\n", h->n);
            for (k = 0, m = a; k < h->n; k++, m++) {
                m->anim = (s16 *) ((s32) h + (s32) m->anim);
                m->cancels = &c[(s32) m->cancels];
                if (m->effects == -1) {
                    m->effects = 0;
                } else {
                    m->effects = &d[m->effects];
                }
            }
        }
        h->done = 1;
    }
    for (i = 0; i < 2; i++) {
        for (l = 0; l < 586; l++) {
            if (gMotionMissing[i][l] == 1) {
                if (gMotionMissing[1 - i][l] == 0) {
                    ((Mot ** *) &gMotions)[i][l] = ((Mot ** *) &gMotions)[1 - i][l];
                } else {
                    ((Mot ** *) &gMotions)[i][l] = ((Mot ** *) &gMotions)[i][3];
                }
            }
        }
    }
    printf("mot data init end\n");
}

s32 ShiftMotion();
extern s32 gMotions;

void SetIdleMotion(Fighter *p) {
    Motion *idle = ((Motion ***) &gMotions)[p->player][0];

    p->frame = 1;
    p->nextFrame = 1;
    p->nextShift = 0;
    p->motion = idle;
    p->rootMotion = idle;
    p->nextMotion = idle;
    ShiftMotion();
}

typedef struct { u8 pad[0x2F8]; s32 a, b, c; } Moves;
extern u8 gCharacters[];

void SetWinMotion(f, b, mode) Fighter *f; s32 b; s16 mode; {
    switch (mode) {
    case 0:
        f->nextMotion = f->rootMotion = f->motion = ((Moves * *) &gMotions)[f->player]->a;
        break;
    case 1:
        if (gCharacters[(f->controller + 1) & 1] == 0x10) {
            f->nextMotion = f->rootMotion = f->motion = ((Moves * *) &gMotions)[f->player]->c;
        } else {
            f->nextMotion = f->rootMotion = f->motion = ((Moves * *) &gMotions)[f->player]->b;
        }
        break;
    }
    f->frame = 1;
    f->nextFrame = 1;
    f->nextShift = 9;
    ShiftMotion(f);
    f->frame = 1;
}

extern s16 gThrownMotions[];

void StartThrown(Fighter *p, Fighter *q) {
    p->nextMotion = ((Motion ***) &gMotions)[q->player][((s16 (*)[24]) gThrownMotions)[q->nextMotion->reaction][0]];
    p->frame = 1;
    p->nextFrame = 1;
    p->nextShift = 5;
}

void ContinueThrown(Fighter *p, Fighter *q) {
    p->nextMotion = ((Motion ***) &gMotions)[q->player][((s16 (*)[24]) gThrownMotions)[q->nextMotion->reaction][0]];
    p->frame = 1;
    p->nextFrame = 1;
    p->nextShift = 4;
}

typedef struct { s16 vx, vy, vz, pad; } SV;
void ChooseNextMotion(Fighter *p, s32 k) {
    Cancel *e, *q;
    s16 n;
    s32 m;

    p->nextHoldFrames = -1;
    if (p->wasHit != 0) {
        ChooseHitReaction(p, k);
        return;
    }
    if (p->nextMotion != 0) {
        return;
    }
    e = FindCancel(p->motion->cancels, p->frame, p, k);
    if (e->command != -1) {
        p->nextMotion = ((Motion ** *) &gMotions)[p->player][e->target >> 6];
        p->nextFrame = e->at;
        p->nextHoldFrames = e->to - p->frame;
        p->nextShift = e->target & 0x3F;
        return;
    }
    if (p->frame >= e->from && p->frame <= e->to) {
        q = ((Motion ** *) &gMotions)[p->player][e->target >> 6]->cancels;
        do {
            q = FindCancel(q, 1, p, k);
            if (q->command == -1) {
                break;
            }
        } while (q->at != 1);
        if (q->command != -1) {
            p->nextMotion = ((Motion ** *) &gMotions)[p->player][q->target >> 6];
            p->nextFrame = 1;
            p->nextHoldFrames = q->to - p->frame;
            p->nextShift = q->target & 0x3F;
            return;
        }
    }
    n = p->frame;
    m = n;
    m += p->playDir;
    if (*p->motion->anim < m || m <= 0) {
        p->nextFrame = n;
        p->nextMotion = ((Motion ** *) &gMotions)[p->player][e->target >> 6];
        p->nextShift = e->target & 0x3F;
    }
}

typedef struct { RECT disp, screen; u8 isinter, isrgb24, pad0, pad1; } DISPENV;
typedef struct { char *name; s32 (*addque)(); s32 (*addque2)(); s32 f0C; s32 (*ctl)(); } GPU;
typedef struct { s32 a[5]; s32 x, y, z, f20, f24; } Cam;
typedef struct { s32 x, y, z; } Vc;
typedef struct { u32 w[8]; } Ft3;
typedef struct { u32 w[10]; } Ft4;
typedef struct { u8 p0[8]; s32 *f8; u8 pC[0x10]; } Obj;
typedef struct { u8 p0[8]; Obj *f8; u8 pC[8]; Ft3 *f14[2]; Ft4 *f1C[2]; } Hnd;
typedef struct { u8 st, idx, f2, ch, f4, f5; u16 f6; } Sel;
typedef struct { u16 sh, cw, ch, mu, mv; } Tex;
typedef struct { s16 x, dir; } Bar;
typedef struct { s16 player; u8 p2[0xA]; s32 posY; u8 p10[0x1C]; u8 *motion; u16 frame; u8 p32[2]; s16 damage; u16 stateFlags, attackFlags, guardFlags; u8 p3C[0x20]; s16 juggleCount, airVelY; s32 airVelBack; u8 p64[6]; s16 hitStop; u8 p6C[0x14]; s16 foeAngleAbs; u8 p82[0xA]; s16 inAir; u8 p8E[0x12]; s16 knockbackFrames, pushAngle; s32 knockback; u8 pA8[4]; s16 mashLeft; u8 pAE[4]; s16 nextFrame, nextShift; u8 pB6[2]; s32 nextMotion; HitReaction *reaction; u16 foeDir; u8 pC2[0x102]; s32 life; u8 p1C8[0x114]; s32 rootY; } Fi;
extern u16 gScreenY;
extern u8 *gPrimPtr;
extern u32 *gOverlayOt;
extern u16 gPadRepeat[];
extern u16 gPadPressed[];
extern u16 gPadHeld[];
extern u8 gPadTypes[];
extern u8 gCostumes[];
extern u8 gIsCpu[];
extern u8 gDevilUnlocked;
extern u8 gKeyConfigButton[];
extern u8 gKeyConfigType[];
extern u16 gKeyConfigX[];
extern u8 gCustomKeys[][8];
extern char *gKeyTypeNames[];
extern u8 gOptionMenu;
extern const char D_8001C364[];
extern Sel gSelectCursors[];
extern u8 gCharList[];
extern u8 *gFaceInfo[];
extern u8 gCharListCount;
extern s32 gSelectTimer;
extern s32 gGraphType;
extern s32 gGraphReverse;
extern GPU *gGpuDriver;
extern DISPENV gCurrentDispEnv;
extern s32 gReplayCameraMagic;
extern Cam gDemoCamera;
extern Vc D_800DE064;
extern Vc gDemoCameraTarget;
extern Ft3 *gTrianglePackets[];
extern Ft4 *gQuadPackets[];
extern s16 gLifeBarShown[];
extern const Bar gLifeBarLayout[];
extern const u16 gLifeBarCluts[];
extern const Tex gImages[];

void ChooseHitReaction(Fi *p, Fi *q) {
    s32 k;
    s32 t;

    p->nextFrame = p->frame;
    if (q->attackFlags & p->guardFlags) {
        p->nextShift = 0x18;
        p->knockbackFrames = -1;
        p->pushAngle = (s16) p->foeDir + (s16) ((s16) p->reaction->angle - 0x8000);
        p->knockback = p->reaction->guardKnockback;
        p->juggleCount = 0;
        p->airVelY = 0;
        p->airVelBack = 0;
        if (p->stateFlags & STANCE_CROUCH) {
            k = p->reaction->crouchGuard;
        check:
            if (k == 1) {
                goto same;
            }
            goto other;
        }
        k = p->reaction->guard;
        goto check;
    } else {
        p->mashLeft = GetHitMash(p, q);
        if (p->inAir != 0) {
            p->nextShift = 0x13;
            p->posY = p->rootY;
            p->nextMotion = ((s32 * *) &gMotions)[p->player][11];
            StartAirReaction(p, q);
            return;
        }
        if (p->stateFlags & STANCE_DOWN) {
            p->nextShift = 0x18;
        p->knockbackFrames = -1;
        p->pushAngle = (s16) p->foeDir + (s16) ((s16) p->reaction->downAngle - 0x8000);
        p->knockback = p->reaction->downKnockback;
        p->juggleCount = 0;
        p->airVelY = 0;
        p->airVelBack = 0;
            p->mashLeft = 0;
            k = p->reaction->downHit;
            goto check;
        } else if (p->foeAngleAbs < 0x4000) {
            if (p->life != 0) {
                p->hitStop = q->motion[0x27];
            }
            if (p->damage != 0 && (s16) p->frame < p->motion[0x20]) {
                p->nextShift = 0x18;
        p->knockbackFrames = -1;
        p->pushAngle = (s16) p->foeDir + (s16) ((s16) p->reaction->counterAngle - 0x8000);
        p->knockback = p->reaction->counterKnockback;
        p->juggleCount = 0;
        p->airVelY = 0;
        p->airVelBack = 0;
                k = p->stateFlags & STANCE_CROUCH ? p->reaction->crouchCounter : p->reaction->counter;
        goto check;
            } else {
                p->nextShift = 0x18;
        p->knockbackFrames = -1;
        p->pushAngle = (s16) p->foeDir + (s16) ((s16) p->reaction->angle - 0x8000);
        p->knockback = p->reaction->knockback;
        p->juggleCount = 0;
        p->airVelY = 0;
        p->airVelBack = 0;
                k = p->stateFlags & STANCE_CROUCH ? p->reaction->crouchHit : p->reaction->hit;
        goto check;
            }
        } else {
            p->nextShift = 0x18;
        p->knockbackFrames = -1;
        p->pushAngle = (s16) p->foeDir + (s16) ((s16) p->reaction->angle - 0x8000);
        p->knockback = p->reaction->knockback;
        p->juggleCount = 0;
        p->airVelY = 0;
        p->airVelBack = 0;
            if (p->stateFlags & STANCE_CROUCH) {
                k = p->reaction->crouchHitBack;
                goto check;
            }
            k = p->reaction->hitBack;
        if (k != 1) {
                goto other;
            }
        }
    }
same:
    p->nextMotion = ((s32 * *) &gMotions)[p->player][1];
    return;
other:
    p->nextMotion = ((s32 * *) &gMotions)[q->player][k];
}

extern s16 gDebugLevels;
extern s16 gDebugLevel2;
extern s16 gDebugLevel3;

void InitDebugLevels(void) {
    gDebugLevels = 8;
    gDebugLevel2 = 0x18;
    gDebugLevel3 = 0x38;
}
