#include "common.h"
#include "fighter.h"

typedef struct { u16 a; s32 b, c, d; } E7;
extern E7 gCpuFoeInfo;
typedef struct { s32 a, b; u16 c; } E7C;
extern E7C gCpuSituation;

INCLUDE_ASM("asm/nonmatchings/code_800768F0", WarmBoot);

void DebugPrint(void) {
}

void func_80076908(void) {
}

extern s32 D_8001CBDC;
extern s32 D_800B77C0;
extern s32 D_800B77C8;
extern s32 D_800B77CC;
extern s32 D_800B77D4;
extern s32 D_800B77DC;
extern s32 D_800B77E0;
extern s32 D_800B77E8;
extern s32 D_800B77EC;
extern s32 D_800B77F4;
extern s32 D_800B77FC;
extern s32 D_800B7804;
extern Fighter gFighters[];

void DebugShowFighterState(s32 x, s32 y, s32 side) {
    u16 state = gFighters[side].stateFlags;
    s16 attack;

    ((s32 (*)()) DebugPrint)(&D_800B77C0, x, y);
    if (state & 0xFF00) {
        if (state & 0x100) {
            ((s32 (*)()) DebugPrint)(&D_800B77C8);
        }
        if (state & 0x200) {
            ((s32 (*)()) DebugPrint)(&D_800B77CC);
        }
        if (state & 0x400) {
            ((s32 (*)()) DebugPrint)(&D_800B77D4);
        }
        if (state & 0x800) {
            ((s32 (*)()) DebugPrint)(&D_800B77DC);
        }
    } else {
        ((s32 (*)()) DebugPrint)(&D_8001CBDC);
    }
    if (state & 0x40) {
        ((s32 (*)()) DebugPrint)(&D_800B77E0);
    }
    attack = gFighters[side].attackFlags;
    if (attack != 0) {
        ((s32 (*)()) DebugPrint)(&D_800B77C0, x, y + 1);
        if (attack & 0xFF00) {
            if (attack & 0x100) {
                ((s32 (*)()) DebugPrint)(&D_800B77D4);
            }
            if (attack & 0x200) {
                ((s32 (*)()) DebugPrint)(&D_800B77E8);
            }
            if (attack & 0x400) {
                ((s32 (*)()) DebugPrint)(&D_800B77EC);
            }
            if (attack & 0x800) {
                ((s32 (*)()) DebugPrint)(&D_800B77F4);
            }
            if (attack & 0x1000) {
                ((s32 (*)()) DebugPrint)(&D_800B77FC);
            }
            if (attack & 0x2000) {
                ((s32 (*)()) DebugPrint)(&D_800B77DC);
            }
        } else {
            ((s32 (*)()) DebugPrint)(&D_8001CBDC);
        }
        {
            Motion *m = gFighters[side].motion;
            s16 frame = gFighters[side].frame;
            s32 start = m->hitStart;

            if (frame >= start && m->hitEnd >= frame) {
                ((s32 (*)()) DebugPrint)(&D_800B7804, m);
            }
        }
    }
}

typedef struct { s32 v[29]; } Level;
typedef struct { s32 v[2]; } Range;
extern Fighter gFighters[];
extern Level gCpuSkills[][9];
extern Range gCharacterRanges[];
extern Cpu *gCpu;
extern Fighter *gCpuSelf;
extern Fighter *gCpuFoe;
extern s32 gRoundTimer;
extern u8 gDifficulty;

void InitCpus(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Cpu *q;
        s32 *t;

        SelectCpu(&gFighters[i]);
        q = gCpu;
        q->player = i;
        q->time = 0;
        q->timeLimit = gRoundTimer;
        q->pad = 0;
        q->command = 0;
        q->f14 = 0;
        q->motion = 0;
        q->frame = 0x7FFF;
        q->comboLength = 0;
        q->comboCount = 0;
        q->foeMotion = 0;
        q->f88 = 0x7FFF;
        q->isGuarding = 0;
        q->reactWait = 0;
        q->f54 = 0;
        q->script = 0;
        q->fCC = i * 18 + 2;
        q->fCE = 9;
        q->range = &gCharacterRanges[gCpuSelf->id_model];
        q->foeRange = &gCharacterRanges[gCpuFoe->id_model];
        q->skill = ChooseCpuSkill();
        t = gCpuSkills[gDifficulty][q->skill].v;
        q->skillTable = t;
        q->throwEscapeChance = t[0];
        q->guardChance = t[3];
        q->fAC = t[6];
        q->counterChance = t[9];
        q->fB4 = t[12];
        q->comboChance = t[15];
        q->idleMoveChance = t[18];
        CpuSetAttackDelay();
        q->spacingTime = 0;
        q->nextSpacingTime = 0;
    }
}

void SelectCpu();
s32 CpuThink();

void UpdateCpu(void *side, u16 *held, u16 *pressed) {
    s32 pad;

    ((s32 (*)()) SelectCpu)(side);
    gCpu->time++;
    pad = CpuThink();
    *held = pad;
    *pressed = pad & (pad ^ ((u16 *) gCpu)[10]);
    ((u16 *) gCpu)[10] = pad;
}

extern u16 gDemoMode;
extern u8 D_8012737C;

s32 ChooseCpuSkill(void) {
    s32 r;

    if (gDemoMode != 0) {
        r = rand() * 9 / 32768 / 2 + 4;
    } else {
        r = 8;
        if (D_8012737C < 9) {
            r = D_8012737C;
        }
    }
    return r;
}

extern Cpu *gCpu;
extern Fighter *gCpuSelf;
extern Fighter *gCpuFoe;
extern s32 gCpus;
extern s32 D_800E70CC;
extern Fighter gFighters[];

void SelectCpu(s32 p) {
    if (p == gFighters) {
        gCpuSelf = gFighters;
        gCpu = &gCpus;
        gCpuFoe = &gFighters[1];
        return;
    }
    gCpuSelf = &gFighters[1];
    gCpu = &D_800E70CC;
    gCpuFoe = gFighters;
}

INCLUDE_RODATA("asm/nonmatchings/code_800768F0", gCharacterRanges);

INCLUDE_RODATA("asm/nonmatchings/code_800768F0", gPadDirections);

INCLUDE_RODATA("asm/nonmatchings/code_800768F0", D_8001CBDC);

typedef struct { u8 p[0x64]; u32 mashInterval; } Lvl;
typedef struct { s32 player; u32 time; s32 timeLimit; u16 pad, fE; s32 command, f14, motion, frame, comboLength; u8 p24[0x68]; s32 isGuarding, reactWait; s32 script, range, foeRange; Lvl *skillTable; s32 pA4[7]; s32 attackDelay, pC4[3], skill; } Think;
extern u16 gPadButtons, D_800B77BC[];
extern s16 D_800E71C8;
extern s32 gCpuPickCount;
s16 CpuPickMove(void);
u16 CpuCommandToPad();
u32 CpuRoll();

#define CPU ((Think *) gCpu)

s32 CpuThink(void) {
    u16 r;
    u32 q;
    s32 n;
    s32 lim;

    if (CPU->script != 0) {
        r = CpuReadCommand();
        CPU->pad = r;
        goto out;
    }
    if ((gCpuSelf->stateFlags & 0x40) && gCpuSelf->mashLeft != 0) {
        q = CPU->time / CPU->skillTable->mashInterval;
        n = q & 3;
        if (CPU->time % CPU->skillTable->mashInterval == 0) {
            r = D_800B77BC[n & 1] + (&gPadButtons)[n];
        } else {
            r = 0;
        }
        CPU->pad = 0;
        goto out;
    }
    if (gCpuSelf->nextMotion != 0) {
        CPU->pad = 0;
        r = 0;
        goto out;
    }
    CpuCheckFoe();
    CpuCheckSituation();
    if (gCpuSituation.a != 0) {
        r = CPU->pad & 0xF000;
        goto out;
    }
    if ((CPU->time & 1) != CPU->player) {
        r = CPU->pad & 0xF000;
        goto out;
    }
    CpuTrackMove();
    CpuBeginChoice();
    switch (func_80079A94()) {
    case 1:
        if (func_80078A8C() != 0) {
            goto end;
        }
    case 2:
        CPU->isGuarding = 1;
        CpuAddGuards();
        goto end;
    case 3:
        r = CPU->pad & 0xF000;
        CPU->pad = r;
        goto out;
    case 4:
        CPU->isGuarding = 0;
        CPU->reactWait = 8;
        break;
    case 5:
        CPU->isGuarding = 0;
        CPU->reactWait = 0;
        break;
    }
    switch (CpuReactToAttack()) {
    case 1:
        if (CpuAddFasterAttacks() != 0) {
            goto end;
        }
    case 2:
        CPU->isGuarding = 1;
        CpuAddGuards();
        goto end;
    case 3:
        if (CpuAddBackDash() != 0) {
            goto end;
        }
        r = 0x8000;
        CPU->pad = r;
        goto out;
    case 4:
        if (CpuAddForwardDash() != 0) {
            goto end;
        }
        break;
    case 5:
        switch (rand() & 0xF) {
        case 0:
        case 1:
        case 2:
            CpuAddFasterAttacks();
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            if (gCpuFoeInfo.a < 3 && CpuAddBackDash() != 0) {
                CPU->isGuarding = 1;
                goto end;
            }
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            CPU->isGuarding = 1;
            if (CpuAddStanding() != 0) {
                lim = (CPU->skill + 1) * 10000 / 9;
                if (CpuRoll() < lim) {
                    CPU->attackDelay = 0;
                }
                goto end;
            }
            break;
        }
    case 6:
        CPU->isGuarding = 0;
        CPU->reactWait = 8;
        break;
    }
    if (func_80078E44() != 0) {
        func_80078E5C();
        goto end;
    }
    if (IsCpuInCombo() != 0) {
        if (CpuAddComboMove() != 0) {
            CPU->comboLength++;
        }
        goto end;
    }
    CPU->comboLength = 0;
    if (CpuWantsAttack() != 0 && CpuAddAttacks() != 0) {
        D_800E71C8 = 1;
        goto end;
    }
    switch (CpuChooseSpacing()) {
    case 1:
        if (CpuAddBackDash() != 0) {
            goto end;
        }
    case 2:
        CPU->pad = r = 0x8000;
        goto out;
    case 3:
        if (CpuAddForwardDash() != 0) {
            goto end;
        }
    case 4:
        r = 0x2000;
        CPU->pad = r;
        goto out;
    case 5:
        if (CpuAddAttacks() != 0) {
            goto end;
        }
        break;
    case 6:
        r = 0x4000;
        CPU->pad = r;
        goto out;
    case 7:
        r = 0xC000;
        CPU->pad = r;
        goto out;
    }
    if (func_800799CC() != 0) {
        func_80079A00();
    }
end:
    if (gCpuPickCount == 0) {
        CPU->pad = 0;
        r = 0;
    } else {
        r = CpuCommandToPad(CpuPickMove());
        CPU->pad = r;
    }
out:
    return r;
}

#undef CPU

typedef struct { s32 v; u16 *command; } Mv;
extern s32 gCpuLastGroup;
extern s32 gCpuGroupSizes;
extern s32 gCpuPicks;

s16 CpuPickMove(void) {
    s32 i, n, v;
    Mv *m;
    u16 r;

    n = (gCpuLastGroup + 1) * RandomCurve() / 0x7FFF;
    if (((s32 *) &gCpuGroupSizes)[n] == 0) {
        for (i = n - 1; i <= 0; i--) {
            if (((s32 *) &gCpuGroupSizes)[i] != 0) {
                break;
            }
        }
        if (i < 0) {
            for (i = n + 1; i <= gCpuLastGroup; i++) {
                if (((s32 *) &gCpuGroupSizes)[i] != 0) {
                    break;
                }
            }
            if (i > gCpuLastGroup) {
                r = 0;
                goto end;
            }
        }
        n = i;
    }
    v = rand() * ((s32 *) &gCpuGroupSizes)[n] / 32768;
    for (i = 0; i < n; i++) {
        v += ((s32 *) &gCpuGroupSizes)[i];
    }
    m = ((Mv * *) &gCpuPicks)[v];
    CpuNoteMove(m);
    gCpu->command = m->command;
    r = *m->command;
end:
    return r;
}

void CpuSetAttackDelay();

void CpuNoteMove(CpuOption *option) {
    Motion *motion;

    motion = option->motion;
    if (gCpu->f54 != 0) {
        if (motion->hitStart != 0) {
            if (motion->attackFlags & 0x2000) {
                gCpu->f54 = 0;
            }
            goto block_4;
        }
    } else {
block_4:
        if (motion->hitStart != 0) {
            CpuSetAttackDelay();
        }
    }
    if ((gCpuSituation.c != 0) && (motion->stateFlags & 0x800)) {
        gCpu->f54 = 1;
    }
}

extern u16 gPadButtons;

s32 CpuButtonsToPad(s32 command) {
    s32 i;
    s32 buttons;
    s32 r;
    u16 *p;

    r = 0;
    i = 0;
    buttons = command & 0xFFFF;
    p = &gPadButtons;
loop:
    r &= 0xFFFF;
    if (buttons >> i & 1) {
        r |= *p;
    }
    i++;
    p++;
    if (i < 4) {
        goto loop;
    }
    return r;
}

typedef struct { u8 p0[0x70]; s32 f70; } SubA;
typedef struct { u8 p0[0xC]; u16 pad; u8 pE[0x86]; u8 *script; u8 p98[8]; SubA *skillTable; } Voc;
extern const u16 D_8001CBB4[];
extern u16 gPadDirections[];

u16 CpuCommandToPad(a) s16 a; {
    u16 r;
    s32 i, bits;
    u8 *q;

    if (!(a & 0xC000)) {
        bits = a >> 5 & 0x1FF;
        for (i = 9; i > 0; i--) {
            if (bits & D_8001CBB4[i]) {
                break;
            }
        }
        r = ((const u16 *) &gPadDirections)[i];
        r |= CpuButtonsToPad(a & 0x1F);
    } else {
        q = GetCommand(a);
        if (q != 0) {
            if (((Voc *) gCpu)->skillTable->f70 != 0) {
                r = CpuFillInputHistory(q);
                ((Voc *) gCpu)->pad = r;
            } else {
                q += 2;
                ((Voc *) gCpu)->script = q;
                ((Voc *) gCpu)->pad = r = CpuReadCommand(q);
            }
        } else {
            r = 0;
        }
    }
    return r;
}

extern u16 gPadDirections[];

s32 CpuReadCommand(void) {
    s16 *p = gCpu->script;
    u16 v = *p;
    u16 r = gPadDirections[v & 0xF];
    s32 t;

    p++;
    t = CpuButtonsToPad(v >> 8);
    gCpu->script = *p != 0 ? p : 0;
    r += t;
    return r;
}

s32 CpuFillInputHistory(s16 *buf) {
    s16 *p;
    s32 i;
    u16 r;

    buf++;
    p = buf;
    while (*p != 0) {
        p++;
    }
    p--;
    r = CpuButtonsToPad(M2C_FIELD(p, s8 *, 1));
    r = gPadDirections[*p & 0xF] + r;
    i = gCpuSelf->inputPos;
    p--;
    while (buf != p) {
        M2C_FIELD((u8 *) gCpuSelf + i, u8 *, OFFSET(Fighter, inputLog[0])) = *p;
        p--;
        i = i != 0 ? i - 1 : 0x3B;
    }
    return r;
}

typedef struct { s32 v; } Sf;
extern Sf D_800E71BC;
void CpuListCombos();
void func_80077B7C();

void CpuTrackMove(void) {
    if (gCpuSelf->motion != gCpu->motion || gCpuSelf->frame < gCpu->frame) {
        D_800E71BC.v = 0;
        gCpu->motion = gCpuSelf->motion;
        CpuListCombos();
        func_80077B7C();
        gCpu->reactWait = 0;
    } else {
        D_800E71BC.v = 1;
    }
    gCpu->frame = gCpuSelf->frame;
}

typedef struct { s32 v; Cancel *list; } Mlist;
typedef struct { u8 p0[0x18]; Mlist *motion; s32 frame, comboLength, comboCount, comboPick; Cancel *combos[10]; u8 p54[0x4C]; s32 *skillTable; u8 pA4[0x14]; u32 comboChance; } Cpu_7A00;
typedef struct { u8 p0[0x2C]; u8 *motion; } Foe;

void CpuListCombos(void) {
    Cancel *q = ((Cpu_7A00 *) gCpu)->motion->list;
    Cancel **out = (Cpu_7A00 *) gCpu->combos;
    s32 n = 0;
    u32 lim;
    Cpu_7A00 *c;

    if (q != 0 && ((Foe *) gCpuSelf)->motion[0x20] != 0 && ((Cpu_7A00 *) gCpu)->skillTable[27] > ((Cpu_7A00 *) gCpu)->comboLength) {
        lim = (Cpu_7A00 *) gCpu->comboChance;
        if ((u32) CpuRoll() < lim) {
            while (q->command != -1) {
                if (q->from == 1 && q->to == q->at) {
                    *out++ = q;
                    n++;
                    if (n >= 10) {
                        break;
                    }
                }
                q++;
            }
        }
    }
    c = (Cpu_7A00 *) gCpu;
    c->comboCount = n;
    if (n != 0) {
        c->comboPick = rand() * n / 32768;
    } else {
        c->comboPick = -1;
    }
    while (n < 10) {
        *out++ = 0;
        n++;
    }
}

extern void **gMotions[];

void func_80077B7C(void) {
    void **out = *(u8 * *) &gCpu + 0x5C;
    s32 n = 0;

    if (((Cpu *) (*(u8 * *) &gCpu))->f54 != 0) {
        s16 *t = (s16 *) ((Motion *) ((Cpu *) (*(u8 * *) &gCpu))->motion)->cancels;

        if (t != 0) {
            for (; *t != -1; t += 5) {
                Motion *k = gMotions[gCpuSelf->player][((Cancel *) t)->target >> 6];

                if ((k->stateFlags & 0x800) || (k->hitStart != 0 && (k->attackFlags & 0x2000) && func_8007942C(k))) {
                    *out = t;
                    n++;
                    out++;
                    if (n >= 10) {
                        break;
                    }
                }
            }
            if (n == 0) {
                gCpu->f54 = 0;
            }
        }
    }
    gCpu->f58 = n;
    for (; n < 10; n++) {
        *out++ = 0;
    }
}

s32 CpuListMoves();
extern s32 gCpuMoveCount;
extern s32 gCpuPickCount;
extern s32 gCpuLastGroup;
extern s32 gCpuGroupSizes;

void CpuBeginChoice(void) {
    s32 *size;
    s32 i;

    gCpuMoveCount = CpuListMoves();
    gCpuLastGroup = -1;
    gCpuPickCount = 0;
    size = &gCpuGroupSizes;
    for (i = 16; i > 0; i--) {
        *size++ = 0;
    }
    gCpu->attackDelay -= 2;
}

typedef struct { s16 a, b; Cancel *e; Motion *m; } Hit;
extern s16 gCpuMoves;
#define SCAN()                                                                                   \
    for (e = gCpu->motion->cancels; e->command != -1; e++) {                                            \
        m = gMotions[gCpuSelf->player][e->target >> 6];                                              \
        if (!(m->stateFlags & 0x2000) && e->from <= t && e->to >= t                                       \
            && CheckCancelCondition(e, gCpuSelf, gCpuFoe) != 0) {                                  \
            h->a = -1;                                                                           \
            h->e = e;                                                                            \
            h->m = m;                                                                            \
            h->b = b = m->stateFlags >> 11 & 1;                                                         \
            n++;                                                                                 \
            if (m->hitStart != 0 && m->attackFlags & 0x2000) {                                                \
                h->b = b += 2;                                                                   \
            }                                                                                    \
            h++;                                                                                 \
            if (n >= 100) {                                                                      \
                goto end;                                                                        \
            }                                                                                    \
        }                                                                                        \
    }

s32 CpuListMoves(void) {
    s16 t = gCpu->frame;
    Cancel *e;
    Motion *m;
    s32 b, n = 0;
    Hit *h = (Hit *) &gCpuMoves;

    if (gCpuSelf->nextMotion == 0) {
        SCAN()
        if (e->from <= t && e->to >= t) {
            SCAN()
        }
    }
end:
    return n;
}

typedef struct { u8 p0[0x2C]; u8 *motion; s16 frame; } Dc;
extern u32 gFightDistance;

void CpuCheckFoe(void) {
    u16 *t = gCpu->foeRange;

    if (gFightDistance >= t[2] + 0x200) {
        gCpuFoeInfo.a = 0;
    } else if (gFightDistance >= t[1] + 0x100) {
        gCpuFoeInfo.a = 1;
    } else if (gFightDistance < t[0] + 0x80) {
        gCpuFoeInfo.a = 3;
    } else {
        gCpuFoeInfo.a = 2;
    }
    gCpuFoeInfo.b = (Dc *) gCpuFoe->motion == gCpu->foeMotion;
    gCpu->foeMotion = (Dc *) gCpuFoe->motion;
    gCpuFoeInfo.c = ((Dc *) gCpuFoe)->motion[0x20] != 0 && ((Dc *) gCpuFoe)->motion[0x21] >= ((Dc *) gCpuFoe)->frame;
    gCpuFoeInfo.d = gCpuFoeInfo.c ? ((Dc *) gCpuFoe)->motion[0x20] - ((Dc *) gCpuFoe)->frame : 9999;
}

typedef struct { u8 p0[0x36]; u16 stateFlags; u8 attackFlags; } Dc_8180;
extern struct { u32 a; } D_800E71B0;
extern u16 gCpuRange;

void CpuCheckSituation(void) {
    u32 m = gFightDistance;
    u32 n;
    s32 r;
    u16 *w;
    u8 k;

    D_800E71B0.a = m / 100;
    if (D_800E71B0.a > 31) {
        D_800E71B0.a = 31;
    }
    n = m;
    if (((Dc_8180 *) gCpuFoe)->stateFlags & 0x200) {
        n += 0x100;
    }
    w = gCpu->range;
    if (n >= w[2]) {
        (*(s16 *) &gCpuRange) = 0;
    } else {
        if (n < w[1]) {
            if (n < w[0]) {
                (*(s16 *) &gCpuRange) = 3;
            } else {
                (*(s16 *) &gCpuRange) = 2;
            }
        } else {
            (*(s16 *) &gCpuRange) = 1;
        }
    }
    CpuUpdateCaution();
    gCpuSituation.b = gCpuSelf->foeAngleAbs >= 0x1800;
    if (gCpuFoeInfo.c != 0) {
        k = gCpuSelf->stateFlags;
        switch (((Dc_8180 *) gCpuFoe)->attackFlags) {
        case 0x22:
            gCpuSituation.a = k == 0x10 || k == 0x11 || k == 0x22;
            break;
        case 0x31:
            gCpuSituation.a = k == 0x11;
            break;
        case 0x32:
            gCpuSituation.a = k == 0x22;
            break;
        default:
            gCpuSituation.a = 0;
            break;
        }
    } else {
        gCpu->isGuarding = 0;
        gCpuSituation.a = 0;
    }
    gCpuSituation.c = 0;
    if (gCpuFoeInfo.b == 0 || gCpuSelf->stateFlags & 0x1000) {
        gCpu->reactWait = 0;
    } else {
        gCpu->reactWait--;
    }
}

typedef struct { u8 p0[4]; s32 time, timeLimit; u8 pC[0x1B8]; s32 life; } Pl;
typedef struct { u16 a, b; } Rk;
extern u16 D_800E71B6;
extern u16 D_800E71B8;
extern const Rk D_8001CC74[];

void CpuUpdateCaution(void) {
    if (((Pl *) gCpuFoe)->life < ((Pl *) gCpuSelf)->life) {
        D_800E71B6 = 100;
        D_800E71B8 = 100;
    } else {
        u16 r = ((Pl *) gCpu)->time * 100 / (u32) ((Pl *) gCpu)->timeLimit;
        s32 i;

        D_800E71B8 = 100 - r;
        for (i = 0; i < 8; i++) {
            if (r < D_8001CC74[i].a) {
                break;
            }
        }
        D_800E71B6 = D_8001CC74[i].b;
    }
}

s32 IsBackDash(CpuOption *option) {
    return *(s16 *) option->cancel == -3;
}

s32 IsForwardDash(CpuOption *option) {
    u32 move = option->cancel->target >> 6;

    return move == 210 || move == 211 || move == 68;
}

s32 IsStanding(CpuOption *option) {
    return (u32) (((u8) ((Motion *) option->motion)->stateFlags) - 0x10) < 2U;
}

s32 IsStandGuard(CpuOption *option) {
    return ((u8) ((Motion *) option->motion)->stateFlags) == 0x11;
}

s32 IsCrouchGuard(CpuOption *option) {
    return ((u8) ((Motion *) option->motion)->stateFlags) == 0x22;
}

s32 func_8007853C(CpuOption *option) {
    return option->motion->airStart != 0 && option->motion->hitStart == 0;
}

s32 func_80078568(CpuOption *option) {
    Motion *m = option->motion;

    return (m->stateFlags & 0x800) || (m->hitStart != 0 && (m->attackFlags & 0x2000));
}

s32 func_800785B4(CpuOption *option) {
    return ((Motion *) option->motion)->stateFlags & 0x800;
}

s32 IsMoveInRange();

s32 func_800785C8(CpuOption *option) {
    Motion *m = option->motion;
    s32 r = 0;

    if ((option->cancel->target & 0x3F) == 1 || (m->hitStart != 0 && m->damage == 0 && IsMoveInRange((s16) m->attackFlags) != 0)) {
        r = 1;
    }
    return r;
}

s32 func_8007942C();

s32 func_80078640(CpuOption *option) {
    Motion *m = option->motion;
    s32 r = 0;

    if (m->hitStart != 0 && !(m->stateFlags & 0x200)) {
        r = func_8007942C(m) != 0;
    }
    return r;
}


s32 IsFasterAttack(CpuOption *option) {
    Motion *m = option->motion;
    s32 r = 0;

    if (m->hitStart != 0 && m->hitStart < gCpuFoeInfo.d && !(m->stateFlags & 0x200)) {
        r = func_8007942C(m, 0) != 0;
    }
    return r;
}

s32 func_800786F8(CpuOption *option) {
    Motion *m = option->motion;
    s16 start = m->hitStart;
    s32 r = 0;

    if (m->airStart == 0 && !(m->stateFlags & 0x200) && start != 0) {
        r = start < gCpuFoeInfo.d;
    }
    return r;
}

s32 func_80078748(CpuOption *a) {
    Motion *k = a->motion;
    s16 v = *(s16 *) a->cancel;
    u16 key = k->stateFlags;
    s32 r = 0;

    if (v == -2 || (key & 0x800)
        || ((key & 0xFF) - 0x10U < 2 && ((u8) gCpuFoe->stateFlags == 0x20 || (u8) gCpuFoe->stateFlags == 0x22))
        || (k->hitStart != 0 && ((k->airStart == 0 && (key & 0x100)) || (!(key & 0x200) && func_8007942C(k))))) {
        r = 1;
    }
    return r;
}

s32 func_8007880C(CpuOption *option) {
    Motion *m = option->motion;

    return (m->stateFlags & 0x800) || (m->hitStart != 0 && (m->attackFlags & 0x2000));
}

s32 IsNextComboMove(CpuOption *option) {
    s32 r = 0;

    if (option->cancel == gCpu->combos[gCpu->comboPick]) {
        if (option->cancel->to < gCpuSelf->frame) {
            gCpu->comboPick = -1;
        } else if (gCpuSelf->frame >= option->cancel->from) {
            r = 1;
        }
    }
    return r;
}

s32 func_800788CC(CpuOption *option) {
    s16 id = option->cancel->command;
    s32 r = 0;

    if (option->cancel->command == -3 || (!(option->cancel->command & 0xC000) && (option->cancel->command & 0x900))) {
        r = 1;
    }
    return r;
}

extern s16 gCpuMoves;
extern s32 gCpuPicks;

void CpuAddMoves(s32 (*test)(s16 *)) {
    s32 group = gCpuLastGroup + 1;
    s32 n, i, added;
    s16 *m;

    if (group < 16) {
        n = gCpuPickCount;
        m = &gCpuMoves;
        added = 0;
        for (i = gCpuMoveCount; i > 0; i--) {
            if (*m < 0 && test(m) != 0) {
                *m = group;
                added++;
                ((s16 **) &gCpuPicks)[n] = m;
                n++;
            }
            m += 6;
        }
        ((s32 *) &gCpuGroupSizes)[group] = added;
        gCpuLastGroup = group;
        gCpuPickCount = n;
    }
}

s32 AreFightersTouching(void) {
    return gCpuSelf->separateX != 0 || gCpuSelf->separateY != 0 || gCpuSelf->separateZ != 0
        || gCpuFoe->separateX != 0 || gCpuFoe->separateY != 0 || gCpuFoe->separateZ != 0;
}

void CpuAddMoves();
s32 func_800786F8();

s32 func_80078A8C(void) {
    s32 cpuPickCount;

    cpuPickCount = gCpuPickCount;
    if (AreFightersTouching() != 0) {
        CpuAddMoves(&func_800786F8);
    }
    return gCpuPickCount - cpuPickCount;
}

extern u32 gFightDistance;
extern u16 gCpuRange;

s32 CpuReactToAttack(void) {
    s32 r = 0;
    u8 *k;
    Fighter *p;

    if (gCpuFoeInfo.c != 0 && gCpuSituation.a == 0 && !(gCpuFoe->attackFlags & 0x200)) {
        p = gCpuFoe;
    if ((M2C_FIELD(p, s32 *, OFFSET(Fighter, attackFlags)) & 0x33) == 0x30 || ((k = (u8 *) p->nextMotion) != 0 && k[0x20] != 0 && (M2C_FIELD(k, u16 *, 0x28) & 0x30) == 0x30 && (p->attackFlags & 3) == 0)) {
        if (gCpuRange < 2) {
            r = 3;
        } else {
            Cpu *q = gCpu;

            k = (u8 *) q->range;
            q->attackDelay = 0;
            q->f54 = 0;
            if (gFightDistance >= M2C_FIELD(k, u16 *, 2) * 4 / 5) {
                r = 4;
            }
        }
    } else if (gCpu->reactWait <= 0 && IsFoeAttackInRange()) {
        if (gCpuFoe->damage == 0) {
            r = gCpu->throwEscapeChance;
            if ((u32) CpuRoll() >= (u32) r) {
                goto fail;
            }
            r = 5;
        } else {
            r = gCpu->counterChance;
            if ((u32) CpuRoll() < (u32) r) {
                r = 1;
            } else {
                r = gCpu->guardChance;
                if ((u32) CpuRoll() < (u32) r) {
                    r = 2;
                } else {
                fail:
                    r = 6;
                }
            }
        }
    }
    }
    return r;
}

s32 GetMoveRangeBits();
extern u16 gRangeMasks[];

s32 IsFoeAttackInRange(void) {
    return gRangeMasks[gCpuFoeInfo.a] & GetMoveRangeBits((s16) gCpuFoe->attackFlags, 1);
}

s32 rand();

s32 CpuAddGuards(void) {
    int cpuPickCount;
    s32 stateFlags;
    s32 attackFlags;
    cpuPickCount = gCpuPickCount;
    stateFlags = (u8) gCpuSelf->stateFlags;
    attackFlags = (u8) gCpuFoe->attackFlags;
    if (attackFlags == 0x31)
    {
        goto block_11;
    }
    if (attackFlags >= 0x32)
    {
        goto block_5;
    }
    if (attackFlags == 0x20)
    {
        goto block_12;
    }
    if (attackFlags == 0x22)
    {
        goto block_7;
    }
    goto block_13;
    block_5:
    if (attackFlags == 0x32)
    {
        goto block_10;
    }

    goto block_13;
    block_7:
    if (((u32) (stateFlags - 0x10)) < 2U)
    {
        goto block_12;
    }

    if (!(rand(stateFlags) & 1))
    {
        goto block_12;
    }
    CpuAddMoves(&IsCrouchGuard);
    CpuAddMoves(&IsBackDash);
    goto block_12;
    block_10:
    CpuAddMoves(&IsCrouchGuard);

    goto block_13;
    block_11:
    CpuAddMoves(&IsStandGuard);

    goto block_13;
    block_12:
    CpuAddMoves(&IsStanding);

    block_13:
    return gCpuPickCount - cpuPickCount;

}

s32 func_80078E44(void) {
    return gCpu->f54;
}

s32 func_80078E5C(void) {
    s32 cpuPickCount;

    cpuPickCount = gCpuPickCount;
    CpuAddMoves((s32 *) &func_8007880C);
    return gCpuPickCount - cpuPickCount;
}

s32 IsCpuInCombo(void) {
    s32 r = 0;

    if (gCpu->comboPick >= 0) {
        if (gCpuSelf->foeAngleAbs > 0x2000 || ((gCpuFoe->stateFlags & 0x40) && gCpuFoe->inAir == 0)) {
            gCpu->comboPick = -1;
        } else {
            r = 1;
        }
    }
    return r;
}

s32 CpuAddComboMove(void) {
    s32 cpuPickCount;

    cpuPickCount = gCpuPickCount;
    CpuAddMoves((s32 *) &IsNextComboMove);
    return gCpuPickCount - cpuPickCount;
}

s32 CpuAddFasterAttacks(void) {
    s32 cpuPickCount;

    cpuPickCount = gCpuPickCount;
    CpuAddMoves((s32 *) &IsFasterAttack);
    return gCpuPickCount - cpuPickCount;
}

s32 CpuAddStanding(void) {
    s32 cpuPickCount;

    cpuPickCount = gCpuPickCount;
    CpuAddMoves((s32 *) &IsStanding);
    return gCpuPickCount - cpuPickCount;
}

s32 func_800785C8();

s32 func_80078FF0(void) {
    s32 cpuPickCount;

    cpuPickCount = gCpuPickCount;
    CpuAddMoves(&func_800785C8);
    return gCpuPickCount - cpuPickCount;
}

s32 RandomCurve();
extern u16 gDemoMode;

void CpuSetAttackDelay(void) {
    s32 delay = ((s32 *) gCpu->skillTable[0x15])[rand() & 3];

    delay *= 0x7FFF - RandomCurve();
    delay /= 0x7FFF;
    if (gDemoMode != 0) {
        delay /= 2;
    }
    gCpu->attackDelay = delay;
}

typedef struct { u8 p0[0x2C]; u8 *motion; s16 frame; u8 p32[4]; u16 stateFlags; } Dc_90F4;
#define CC_90F4 gCpu
#define DC_90F4 ((Dc_90F4 *) gCpuFoe)

s32 CpuWantsAttack(void) {
    s32 r = 0;
    s32 s, e;

    if (gCpuRange != 0) {
        s = AreFightersTouching();
        if (s != 0) {
            CC_90F4->attackDelay = CC_90F4->attackDelay * CC_90F4->skillTable[23] / 100;
        }
        if (DC_90F4->stateFlags & 0x40) {
            CC_90F4->attackDelay = CC_90F4->attackDelay * CC_90F4->skillTable[24] / 100;
        }
        if (CC_90F4->attackDelay <= 0) {
            s = DC_90F4->motion[0xD];
            if (s == 0) {
                r = 1;
            } else {
                e = DC_90F4->motion[0xE];
                if (DC_90F4->frame >= (s16) (e - (e - s) / 4)) {
                    r = 1 + ((e << 8) & 0xFF);  /* FAKE: always 1, keeps e in the right register */
                }
            }
        }
    }
    return r;
}

INCLUDE_RODATA("asm/nonmatchings/code_800768F0", D_8001CC74);

u32 CpuRoll();
s32 rand();
s32 func_80078748();

s32 CpuAddAttacks(void) {
    s32 before = gCpuPickCount;
    u32 choice;

    if (gCpuFoeInfo.c != 0) {
        CpuAddFasterAttacks();
    } else if ((u32) gCpu->skillTable[0x16] <= CpuRoll() || (gCpuFoe->stateFlags & 0x40)
        || (u32) ((gCpuFoe->stateFlags & 0xFF) - 0x10) < 2 || func_80078FF0() == 0) {
        if ((gCpuFoe->stateFlags & 0x40) && gCpuFoe->inAir == 0) {
            CpuAddMoves((s32 *) &func_80078640);
            CpuAddMoves((s32 *) &func_800785B4);
        } else {
            choice = (rand() >> 3) & 7;
            switch (choice) {
            case 0:
            case 1:
            case 2:
                CpuAddMoves((s32 *) &func_80078568);
                break;
            case 3:
            case 4:
                CpuAddMoves((s32 *) &func_80078568);
                /* fallthrough */
            case 5:
            case 6:
            case 7:
                CpuAddMoves(&func_80078748);
                break;
            }
        }
    }
    return gCpuPickCount - before;
}

s32 func_8007942C(void *p) {
    void *q = *(void * *) &gCpuFoe;
    s16 key = ((s16 *) p)[0x14];
    s32 r = 0;
    if ((((s16 *) q)[0x46] == 0) && (((u16 *) q)[0x1B] & 0x440))
    {
        if (func_800794CC(key))
        {
            if (key)
            {
                goto press;
            }
            else
            {
                goto press;
            }
        }
    }
    else
        if ((!(key & 0x100)) || (((u8 *) p)[0xD] == 0))
    {
        press:
        r = IsMoveInRange(key);

    }
    return r;
}

s32 func_800794CC(s32 a) {
    s32 lim = (gCpu->skill + 1) * 10000 / 9;

    if ((u32) CpuRoll() < (u32) lim) {
        if (a & 0x100) {
            goto yes;
        }
        return 0;
    }
    if ((a & 0xFF) == 0x31) {
    yes:
        return 1;
    }
    return 0;
}

extern u16 gCpuRange;

s32 IsMoveInRange(attackFlags) s16 attackFlags; {
    return gRangeMasks[gCpuRange] & GetMoveRangeBits(attackFlags, 0);
}

s32 GetMoveRangeBits(s32 attackFlags, s32 useDefault) {
    u16 range = attackFlags & ~0xFF;

    if (!(attackFlags & 0x1C00)) {
        if (useDefault != 0) {
            range |= 0x1C00;
        } else {
            range |= 0xC00;
        }
    }
    return range & 0xFF00;
}

s32 func_800795F8(s32 attackFlags) {
    return attackFlags & 0xFF00;
}

typedef struct { u16 near, middle, far, keep; } Lv;
typedef struct { u8 p0[0x68]; u16 *f68; } Act;
typedef struct { u8 p0[0x98]; Lv *range, *foeRange; Act *skillTable; u8 pA4[0x1C]; s32 attackDelay, spacingTime, nextSpacingTime; } CpuC;
extern s16 gSinTable[];

s32 CpuChooseSpacing(void) {
    s32 r = 0;
    s32 a, d;
    s32 lo, hi;

    ((CpuC *) gCpu)->spacingTime++;
    if (gCpuSelf->stateFlags & 0x40) {
        if (gFightDistance < (CpuC *) gCpu->range->near || gFightDistance < (CpuC *) gCpu->foeRange->near) {
            r = 5;
        } else if (gFightDistance < (CpuC *) gCpu->range->far) {
            r = 7;
            if (rand() & 1) {
                r = 6;
            }
        } else {
            r = 2;
        }
        
    } else {
        a = gSinTable[((CpuC *) gCpu)->spacingTime * 0xC000 / 2400 & 0xFFF] * 384 / 4096;
        a += ((CpuC *) gCpu)->range->keep * D_800E71B6 / 100;
        d = *((CpuC *) gCpu)->skillTable->f68;
        if (d < 0) {
            d = -d;
        }
        lo = a - d;
        if (lo < 0) {
            lo = 0;
        }
        hi = a + d * D_800E71B8 / 100;
        if (gFightDistance + 0x200 < lo) {
            r = 1;
        } else if (gFightDistance < lo) {
            r = 2;
        } else if (hi + 0x400 < gFightDistance) {
            r = 3;
        } else if (hi < gFightDistance) {
            r = 4;
        }
        if (gCpuFoe->stateFlags & 0x40) {
            if (((CpuC *) gCpu)->attackDelay > 0) {
                r = 4;
            } else {
                r = 3;
            }
        }
        if (r == 0 && ((CpuC *) gCpu)->spacingTime > ((CpuC *) gCpu)->nextSpacingTime) {
            switch (rand() & 0xF) {
            case 0: case 1: case 2: case 3: case 4: case 5:
                r = 1;
                break;
            case 6: case 7: case 8:
                r = 2;
                break;
            case 9: case 10: case 11: case 12: case 13:
                r = 3;
                break;
            case 14: case 15:
                r = 4;
                break;
            }
            {
                s32 t = rand() & 0x1F;
                t += 10;
                t += ((CpuC *) gCpu)->spacingTime;
                ((CpuC *) gCpu)->nextSpacingTime = t;
            }
        }
    }
    return r;
}

s32 CpuAddBackDash(void) {
    s32 cpuPickCount;

    cpuPickCount = gCpuPickCount;
    CpuAddMoves((s32 *) &IsBackDash);
    return gCpuPickCount - cpuPickCount;
}

s32 CpuAddForwardDash(void) {
    s32 cpuPickCount;

    cpuPickCount = gCpuPickCount;
    CpuAddMoves((s32 *) &IsForwardDash);
    return gCpuPickCount - cpuPickCount;
}

s32 func_800799CC(void) {
    u32 idleMoveChance;

    idleMoveChance = gCpu->idleMoveChance;
    return CpuRoll() < idleMoveChance;
}

s32 func_800788CC();

s32 func_80079A00(void) {
    s32 cpuPickCount;

    cpuPickCount = gCpuPickCount;
    if (gCpuSituation.b != 0) {
        if (((u16) gCpuRange >= 2U) && (gCpuFoe->inAir == 0)) {
            CpuAddMoves((s32 *) &func_80078640);
        }
        CpuAddMoves(&func_800788CC);
    }
    return gCpuPickCount - cpuPickCount;
}

s32 func_80079A94(void) {
    s32 r = 0;

    if (gCpu->isGuarding != 0 && gCpuFoeInfo.c != 0) {
        r = 5;
        if (!(gCpuSelf->stateFlags & 0x40)) {
            CpuRoll();
            r = 1;
        }
    }
    return r;
}

extern s16 gSinTable[];

s32 RandomCurve(void) {
    return (0x1000 - ((s16 *) gSinTable)[((u32 (*)()) rand)() >> 2 & 0x3FF]) * 0x7FFE / 0x1000;
}

u32 CpuRoll(void) {
    u32 r = rand();
    Fighter *b;
    Fighter *a;
    u32 pct, d;

    r *= 10000;
    r /= 0x7FFF;
    b = *(u8 * *) &gCpuFoe;
    a = *(u8 * *) &gCpuSelf;
    if (b->roundsWon > a->roundsWon) {
        r *= 100;
        r /= 100;
    }
    if (a->life != 0) {
        pct = b->life * 100 / a->life;
    } else {
        pct = 100;
    }
    d = 100;
    if (pct < 200) {
        d = 150;
    }
    if (pct < 150) {
        d = 120;
    }
    if (pct < 120) {
        d = 110;
    }
    r *= 100;
    r /= d;
    if (r != 0) {
        return r;
    }
    return 1;
}

extern u16 gPadHeld;
extern u16 gPadHeld2;

u16 GetCpuSidePad(void) {
    if (gCpu->player == 0) {
        return gPadHeld;
    }
    return gPadHeld2;
}

s32 InitCpxFiles();
s32 InitMovies();
s32 InitBgm();
s32 func_8007BA40();
s32 MuteCd();
s32 printf();
s32 func_80086EB8();
s32 func_80089144();
extern s32 D_8001E030;
extern s32 gCdMode;

void InitCd(void) {
    func_80089144(0);
    func_80086EB8(0);
    InitCpxFiles();
    InitMovies();
    InitBgm();
    func_8007BA40();
    MuteCd();
    gCdMode = 0;
    printf(&D_8001E030);
}

s32 CdSearchFile();

s32 FindCdFile(void) {
    return CdSearchFile() != 0;
}

INCLUDE_RODATA("asm/nonmatchings/code_800768F0", D_8001CCF8);

INCLUDE_RODATA("asm/nonmatchings/code_800768F0", gCpxFileInfo);
