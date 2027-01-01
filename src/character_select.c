#include "common.h"
#include "fighter.h"

extern u16 gScreenY;
extern u8 *gPrimPtr;
extern u32 *gOverlayOt;
extern u8 gCharListCount;
extern const u8 gCharListSpacing[];
extern u8 gCharList[];
extern u8 gSelectCursorItems[][8];
extern s32 gCharacterNames;

void DrawCharList(s32 side) {
    u16 x, y;
    s32 i, c, k;
    s16 h;
    TILE *p;
    u32 *ot;

    x = 0x150;
    if (side == 0) {
        x = 0x10;
    }
    h = gCharListSpacing[gCharListCount];
    y = 0x24;
    for (i = 0; i < gCharListCount; i++) {
        k = gCharList[i];
        c = 4;
        if (gSelectCursorItems[side][0] == i) {
            c = 6;
        }
        jprint2(((s32 *) &gCharacterNames)[k], 0, c, x, y);
        y += h;
    }
    do {
    i = gSelectCursorItems[side][0];
    } while (0);
    p = (TILE *) gPrimPtr;
    ot = gOverlayOt;
    y = gScreenY + (i * gCharListSpacing[gCharListCount] + 0x23);
    x -= 8;
    p->x0 = x;
    setlen(p, 3);
    p->code = 0x60;
    p->r0 = 0x20;
    p->g0 = 0x40;
    p->b0 = 0xFF;
    p->w = 0xB0;
    p->h = 10;
    p->y0 = y;
    addPrim(ot + 4, p);
    p++;
    gPrimPtr = (u8 *) p;
}

s32 jprint();
extern s32 gCharacterNames;
extern u16 gCharListNameX[];

void DrawCharListName(s32 side, s32 character) {
    jprint(((s32 *) &gCharacterNames)[character], 1, 0, gCharListNameX[side], 0x64);
}

extern u16 gPadHeld[];
extern u8 gListSelectCode;
extern u16 gPadPressed[];

void CheckListSelectCode(s32 side) {
    if ((gPadHeld[side] & 0xC) == 0xC && (gPadPressed[side] & 0x800)) {
        gListSelectCode = 1;
    }
}

extern u8 gCharListOrder[];
extern u8 *gFaceInfo;
extern u8 gSelectCursors;

void CursorFromListPos(s32 side) {
    u8 *cur = &gSelectCursors + side * 8;
    s32 c = gCharListOrder[cur[2]], i;

    for (i = 0; i < 17; i++) {
        if (c == *(&gFaceInfo)[i]) {
            break;
        }
    }
    cur[1] = i;
}

void ListPosFromCursor(s32 side) {
    u8 *cur = &gSelectCursors + side * 8;
    s32 c = *(&gFaceInfo)[cur[1]], i;

    for (i = 0; i < 17; i++) {
        if (c == gCharListOrder[i]) {
            break;
        }
    }
    cur[2] = i;
}

s32 PlaySystemSe();
s32 RestoreBgmVolume();
extern u16 gContinueState;
extern u16 gContinueTimer;
extern u8 gContinueSeconds;
extern u8 gContinueTick;

void StartContinue(void) {
    PlaySystemSe(3, 0x15);
    RestoreBgmVolume();
    gContinueTimer = 0x328;
    gContinueState = 0;
    gContinueSeconds = 9;
    gContinueTick = 0;
}

INCLUDE_RODATA("asm/nonmatchings/character_select", gCharListSpacing);

extern u16 gPlayerJoined[];
extern u16 gCreditsUsed[];
extern u8 gCharacterChange;
extern u8 gCharacterChosen[];
extern u8 gCharacters[];
extern s32 gModeTimer;

s32 UpdateContinue(s32 n, s32 m) {
    u16 b;
    s32 t;

    switch (gContinueState) {
    case 0:
        b = gPadPressed[n];
        if (b & 0x800) {
            gPlayerJoined[n] = 1;
            gCreditsUsed[n]++;
            PlaySystemSe(2, 0x16);
            if (gCharacterChange == 0) {
                gCharacterChosen[n] = 1;
                CountCharacterUse(gCharacters[n]);
                return 1;
            }
            CheckListSelectCode(n);
            gCharacterChosen[n] = 0;
            return 2;
        }
        if (gPlayerJoined[m] != 0) {
            b |= gPadPressed[m];
        }
        if (b & 0xF0) {
            if (gContinueTimer < 90) {
                gContinueTimer = 0;
            } else {
                gContinueTimer -= 90;
            }
        }
        if (gContinueTimer == 0) {
            gCreditsUsed[n] = 0;
            return -1;
        }
        gContinueTimer--;
        t = gContinueTimer + 90;
        gContinueSeconds = t / 90;
        gContinueTick = t % 90;
        if (gContinueSeconds < 9 && gContinueTick == 89) {
            PlaySystemSe(3, gContinueSeconds - 1);
        }
        break;
    case 1:
        if (gModeTimer > 0) {
            gModeTimer--;
        }
        if (gModeTimer == 0) {
            return 1;
        }
        break;
    }
    jprint("%f%H%VCONTINUE? %1d", 2, 0x38, 0x64, gContinueSeconds);
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/character_select", sGameOver);

extern Fighter gFighters[2];
extern u16 gFrameCount;
extern u16 gPlayerMask;
extern s16 gDemoMode;
extern u16 gStreakSide;
extern u16 gWinStreak;
extern s16 gModeStep;
extern s16 gGameMode;
extern s16 gJoinLocked;
extern u16 gStage;
extern u8 gStageCounter;
extern u8 gSelectDone;
extern u8 gContinueActive;
extern u8 gHudHidden;
extern u8 gCpuCostume;
extern u8 gArcadeStage;
extern u8 gVersusMode;
extern u8 gCostumes[];
extern u8 gIsCpu[2];
extern u8 gArcadeCpuLevel;
extern u8 gWinnerSide;
extern u8 gLoserSide;
extern u8 gMatchOver;
extern u8 gFinalStageOrder[];
extern u8 gStageOrder[];
extern s32 gMatchTime;
extern s32 gSavedMatchTime;
extern s32 gTotalTime;
extern s32 gChallengerJoined;
extern char sGameOver[];

s32 UpdateFightMode(void) {
    s32 i, id;
    u16 c;
    u16 h0 = gPadHeld[0] & 0xFFF3;
    u16 h1 = gPadHeld[1] & 0xFFF3;
    u16 t0 = gPadPressed[0] & 0xFFF3;
    u16 t1 = gPadPressed[1] & 0xFFF3;

    if ((h0 == 0x900 && t0 == 0x100) || (h1 == 0x900 && t1 == 0x100)) {
        gGameMode = 4;
        gModeStep = 0;
        StopBgm();
        StopAllSe();
        return 1;
    }
    switch (gModeStep) {
    case 0:
        gStageCounter = (gFrameCount & 0xFFF) % 11;
        gSelectDone = 0;
        gContinueActive = 0;
        gDemoMode = 0;
        gHudHidden = 0;
        gCpuCostume = 0;
        gCharacterChosen[1] = 0;
        gCharacterChosen[0] = 0;
        ForgetLoadedStage();
        ResetWinStreak(gPlayerJoined[0] == 0);
        gArcadeStage = 0;
        gMatchTime = 0;
        gSavedMatchTime = 0;
        gTotalTime = 0;
        ResetStageTimes();
        InitReplay(0);
        LoadTextureSet(3);
        ForgetLoadedModel(0);
        ForgetLoadedModel(1);
        if (gVersusMode != 0) {
            ResetVersusCursors();
            gJoinLocked = 1;
            gSelectDone = 1;
            gModeStep = 20;
        } else {
            gModeStep = 1;
        }
        break;
    case 1:
        InitCharSelect();
        gModeStep = 2;
    case 2:
        if (UpdateCharSelect() != 0) {
            if (gSelectDone == 0) {
                id = 0;
                if (gPlayerJoined[0] != 0) {
                    id = gCharacters[0];
                } else if (gPlayerJoined[1] != 0) {
                    id = gCharacters[1];
                }
                SetupArcadeOpponents(id);
                gCpuCostume = UseAltCostumes();
            }
            gSelectDone = 1;
            LoadTextureSet(3);
            gModeStep = 3;
        }
        break;
    case 3:
        i = gPlayerJoined[0] != 0;
        if (gPlayerJoined[1] != 0) {
            i |= 2;
        }
        gPlayerMask = i;
        if ((gPlayerMask == 1 || gPlayerMask == 2) && gArcadeStage == 8) {
            gStage = gFinalStageOrder[gStageCounter];
        } else {
            gStage = gStageOrder[gStageCounter];
        }
        gArcadeCpuLevel = GetCpuLevel(gArcadeStage);
        for (i = 0; i < 2; i++) {
            if (gPlayerJoined[i] == 0) {
                s16 k = GetArcadeOpponent(gArcadeStage);
                if ((u16) k == 0x11) {
                    gCharacters[i] = 0;
                    gCostumes[i] = 2;
                    gIsCpu[i] = 1;
                } else {
                    gCharacters[i] = k;
                    gCostumes[i] = gCpuCostume;
                    gIsCpu[i] = 1;
                }
                AssignCostume(i);
            }
        }
        ForgetStageOnRematch();
        gModeTimer = 0;
        gModeStep = 4;
    case 4:
        if (gModeTimer < 2) {
            gModeTimer++;
            DrawVersusScreen(gArcadeStage);
        } else {
            InitMatch(gCharacters[0], gIsCpu[0], gCostumes[0], gCharacters[1], gIsCpu[1], gCostumes[1]);
            gWinnerSide = 0xFF;
            gLoserSide = 0xFF;
            gMatchOver = 0;
            gModeStep = 5;
            gMatchTime = gSavedMatchTime;
        }
        break;
    case 5:
        gModeStep = 6;
        InitRound();
        gJoinLocked = 0;
        gHudHidden = 0;
        break;
    case 6:
        i = CheckChallenger(0) | CheckChallenger(1);
        if (i != 0) {
            PlaySystemSe(2, 0x18);
            FadeOutBgm(0x1E);
            gModeTimer = 0;
            gHudHidden = 1;
            gJoinLocked = 1;
            gChallengerJoined = 1;
            gModeStep = 11;
            gStageCounter = (gStageCounter + 1) % 11;
        } else if (UpdateRound() >= 7) {
            if (gMatchOver == 0) {
                gModeStep = 5;
            } else {
                gJoinLocked = 1;
                switch (gPlayerMask) {
                case 0:
                    break;
                case 3:
                    if (gStreakSide != gWinnerSide) {
                        AddStreakRanking(gCharacters[gLoserSide], gWinStreak);
                    }
                    AddWinStreak(gWinnerSide);
                    gPlayerJoined[gLoserSide] = 0;
                    gCreditsUsed[gLoserSide] = 0;
                    gCharacterChosen[gLoserSide] = 0;
                    gModeStep = 3;
                    break;
                case 1:
                case 2:
                    if (!(gPlayerMask >> gWinnerSide & 1)) {
                        gPlayerJoined[gLoserSide] = gCharacterChosen[gLoserSide] = 0;
                        gModeStep = 7;
                        gSavedMatchTime = gMatchTime;
                    } else {
                        gSavedMatchTime = 0;
                        gTotalTime += gMatchTime;
                        SetStageTime(gArcadeStage, gCharacters[gWinnerSide], gWinnerSide, gMatchTime);
                        gArcadeStage++;
                        if (gArcadeStage < 9) {
                            gModeStep = 3;
                            gStageCounter = (gStageCounter + 1) % 11;
                        } else {
                            RecordClear(gCharacters[gWinnerSide], gCreditsUsed[gWinnerSide]);
                            AddStreakRanking(gCharacters[gWinnerSide], gWinStreak);
                            gPlayerJoined[gWinnerSide] = 0;
                            gCreditsUsed[gWinnerSide] = 0;
                            SetEndingCharacter(gCharacters[gWinnerSide]);
                            SetTitleEntry(3);
                            gGameMode = 6;
                            gModeStep = 0;
                        }
                    }
                    break;
                }
            }
        }
        break;
    case 7:
        gContinueActive = 1;
        StartContinue();
        gModeStep = 8;
    case 8:
        i = UpdateContinue(gLoserSide, gWinnerSide);
        switch (i) {
        case 0:
            break;
        case 1:
            gModeStep = 3;
            gContinueActive = 0;
            break;
        case 2:
            gModeStep = 1;
            gContinueActive = 0;
            break;
        default:
            gModeStep = 9;
            gContinueActive = 0;
            break;
        }
        UpdateRound();
        break;
    case 9:
        AddStreakRanking(gCharacters[gLoserSide], gWinStreak);
        gModeTimer = 0;
        gPlayerJoined[gLoserSide] = 0;
        gCreditsUsed[gLoserSide] = 0;
        PlaySystemSe(3, 0x16);
        FadeOutBgm(0x5A);
        gModeStep = 10;
    case 10:
        jprint(sGameOver, 2, 0x54, 0x64, 2);
        UpdateRound();
        if (++gModeTimer > 120) {
            gGameMode = 3;
            gModeStep = 0;
        }
        break;
    case 11:
        if (gListSelectCode == 0) {
            UpdateRound();
            if (gModeTimer & 0x18) {
                jprint("%f%H%VA NEW CHALLENGER\n     ENTERS!!", 1, 0x50, 0x90);
            }
        }
        if (++gModeTimer > 80 || gListSelectCode != 0) {
            gModeStep = 1;
        }
        break;
    case 14:
        gPlayerMask = 3;
        gStage = gStageOrder[gStageCounter];
        ForgetStageOnRematch();
        gModeTimer = 0;
        gModeStep = 15;
    case 15:
        if (gModeTimer < 2) {
            gModeTimer++;
            DrawVersusScreen(gArcadeStage);
        } else {
            InitMatch(gCharacters[0], gIsCpu[0], gCostumes[0], gCharacters[1], gIsCpu[1], gCostumes[1]);
            gWinnerSide = 0xFF;
            gLoserSide = 0xFF;
            gMatchOver = 0;
            gModeStep = 16;
        }
        break;
    case 16:
        gModeStep = 17;
        InitRound();
        gHudHidden = 0;
        break;
    case 17:
        if (UpdateRound() >= 7) {
            printf("BattlePhse == btl_end\n");
            printf("BdBackUpReplay End\n");
            if (gMatchOver == 0) {
                gModeStep = 16;
                printf("Round Clear\n");
            } else {
                printf("Stage Clear Check!\n");
                printf("GameType:%d\n", gPlayerMask);
                if (0) {
                    printf("");
                }
                AddVersusResult(0, gCharacters[0], gFighters[0].matchResult);
                AddVersusResult(1, gCharacters[1], gFighters[1].matchResult);
                gCharacterChosen[1] = 0;
                gCharacterChosen[0] = 0;
                gModeStep = 18;
                gStageCounter = (gStageCounter + 1) % 11;
            }
        }
        break;
    case 18:
        InitVersusResult();
        gModeStep = 19;
    case 19:
        if (UpdateVersusResult() != 0) {
            gModeStep = 20;
        }
        break;
    case 20:
        InitVersusSelect();
        gModeStep = 21;
    case 21:
        if (UpdateVersusSelect() != 0) {
            gModeStep = 14;
        }
        break;
    case 12:
    case 13:
    default:
        gGameMode = 4;
        gModeStep = 0;
        break;
    }
}

extern u8 gHandicap[2];
extern u16 gDemoCount;

s32 UpdateDemoMode(void) {
    s32 a, b, c; s32 n;

    if (CheckStartButton() != 0) {
        return 1;
    }
    func_800628D4(0);
    switch (gModeStep) {
    case 0:
        LoadTextureSet(3);
        gStageCounter = (gStageCounter + 1) % 11;
        gVersusMode = 0;
        gHudHidden = 0;
        gContinueActive = 0;
        gPlayerJoined[0] = gPlayerJoined[1] = 0;
        gCharacterChosen[0] = gCharacterChosen[1] = 0;
        gDemoMode = 1;
        gHandicap[0] = gHandicap[1] = 3;
        ForgetLoadedStage();
        ResetWinStreak(0);
        InitReplay(0);
        ForgetLoadedModel(0);
        ForgetLoadedModel(1);
        n = (gFrameCount & 0xFFFU) % 7;
        (*(s16 *) &gPlayerMask) = 0;
        gStage = gStageOrder[gStageCounter];
        gDemoCount = (gDemoCount + 1) & 0xFFF;
        a = gDemoCount % 8;
        c = a + 1;
        b = (n + c) % 8;
        a = GetPadCharacter(gPadHeld[0], a);
        b = GetPadCharacter(gPadHeld[1], b);
        gCharacters[0] = a;
        gIsCpu[0] = 1;
        gCostumes[0] = 0;
        AssignCostume(0);
        gCharacters[1] = b;
        gIsCpu[1] = 1;
        gCostumes[1] = 0;
        AssignCostume(1);
        gModeTimer = 0;
        gModeStep++;
    case 1:
        if (gModeTimer < 2) {
            gModeTimer++;
            DrawVersusScreen(gArcadeStage);
        } else {
            InitMatch(gCharacters[0], gIsCpu[0], gCostumes[0], gCharacters[1], gIsCpu[1], gCostumes[1]);
            InitRound();
            gModeStep++;
        }
        break;
    case 2:
        jprint((s8 *) &sGameOver, 1, 0x96, 0x78, 2);
        if (UpdateRound() >= 3) {
            gGameMode = 3;
            gModeStep = 0;
            StopBgm();
            StopAllSe();
        }
        break;
    }
}

s32 GetPadCharacter(pad, def) u16 pad; s32 def; {
    u16 dir = pad & 0xF000;

    if ((pad & 0xF) != 0xF) {
        switch (dir) {
        case 0x1000: return 0;
        case 0x2000: return 2;
        case 0x3000: return 1;
        case 0x4000: return 4;
        case 0x6000: return 3;
        case 0x8000: return 6;
        case 0x9000: return 7;
        case 0xC000: return 5;
        }
    } else {
        switch (dir) {
        case 0: return 9;
        case 0x1000: return 10;
        case 0x2000: return 8;
        case 0x3000: return 15;
        case 0x4000: return 13;
        case 0x6000: return 11;
        case 0x8000: return 14;
        case 0x9000: return 16;
        case 0xC000: return 12;
        }
    }
    return def;
}

extern u16 gWinStreak;
extern u16 gStreakSide;

void ResetWinStreak(s16 side) {
    gStreakSide = side;
    gWinStreak = 0;
}

void AddWinStreak(u32 side) {
    if (side == gStreakSide) {
        gWinStreak++;
    } else {
        gStreakSide = side;
        gWinStreak = 1;
    }
}

u16 GetStreakSide(void) {
    if (gWinStreak == 0) {
        return 0;
    }
    return gStreakSide;
}

extern s32 gClearedCharacters;
extern u8 gCharacters[];
extern u8 gCostumes[];
extern u16 gPlayerJoined[];

s32 UseAltCostumes(void) {
    s32 r = 0;
    s32 cleared = gClearedCharacters;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (gPlayerJoined[i] != 0 && gCostumes[i] != 0 && (cleared >> gCharacters[i] & 1)) {
            r |= 1;
        }
    }
    return r;
}

void DrawVersusBackground();
void DrawVersusName();
extern u8 gCharacters[];
extern u8 gCharacter2;

void DrawVersusScreen(void) {
    DrawVersusBackground(5);
    jprint("%f%H%VVS", 1, 0xE0, 0x74);
    DrawVersusName(0, gCharacters[0]);
    DrawVersusName(1, gCharacter2);
}

typedef struct { u8 r, g, b; } Rgb;
extern const s16 D_8001AADC[];
extern const Rgb gVersusBgColors[];
extern const u8 gVersusBgCorners[][4];

void DrawVersusBackground(s32 n) {
    const s16 *q = D_8001AADC;
    s32 i, c, d;
    s32 a, b;
    s32 a2, b2;
    POLY_G4 *p;
    u32 *ot;
    const Rgb *k;
    s32 x0, x1;

    x0 = 0;
    x1 = 512;
    ot = gOverlayOt + n;
    a = *q++ + (s16) gScreenY;
    b = *q++ + (s16) gScreenY;
    p = (POLY_G4 *) gPrimPtr;
    for (i = 0; i < 4; i++, p++) {
        setlen(p, 8);
        p->code = 0x38;
        c = gVersusBgCorners[i][0];
        k = &gVersusBgColors[c];
        p->r0 = k->r;
        p->g0 = k->g;
        p->b0 = k->b;
        c = gVersusBgCorners[i][1];
        k = &gVersusBgColors[c];
        p->r1 = k->r;
        p->g1 = k->g;
        p->b1 = k->b;
        c = gVersusBgCorners[i][2];
        k = &gVersusBgColors[c];
        p->r2 = k->r;
        p->g2 = k->g;
        p->b2 = k->b;
        c = gVersusBgCorners[i][3];
        k = &gVersusBgColors[c];
        p->r3 = k->r;
        p->g3 = k->g;
        p->b3 = k->b;
        a2 = a;
        b2 = b;
        a = *q++ + (s16) gScreenY;
        b = *q++ + (s16) gScreenY;
        p->x0 = x0;
        p->y0 = a2;
        p->x1 = x1;
        p->y1 = b2;
        p->x2 = x0;
        p->y2 = a;
        p->x3 = x1;
        p->y3 = b;
        addPrim(ot, p);
    }
    gPrimPtr = (u8 *) p;
}

INCLUDE_RODATA("asm/nonmatchings/character_select", gVersusBgColors);

INCLUDE_RODATA("asm/nonmatchings/character_select", gVersusBgCorners);

INCLUDE_RODATA("asm/nonmatchings/character_select", D_8001AADC);

void DrawVersusName(s32 n, u32 who) {
    u16 x = n * 80 + 0x80;
    u16 y = n * 96 + 0x40;

    switch (who) {
    case 0:
        jprint("%f%H%VKAZUYA", 3, x, y);
        break;
    case 1:
        jprint("%f%H%VPAUL", 2, x - 8, y);
        break;
    case 2:
        jprint("%f%H%VLAW", 2, x + 0x10, y);
        break;
    case 3:
        jprint("%f%H%VJACK", 2, x, y);
        break;
    case 4:
        jprint("%f%H%VNINA", 2, x + 8, y);
        break;
    case 5:
        jprint("%f%H%VKING", 2, x + 8, y);
        break;
    case 6:
        jprint("%f%H%VYOSHIMITSU", 3, x - 0x38, y);
        break;
    case 7:
        jprint("%f%H%VMICHELLE", 3, x - 0x18, y);
        break;
    case 8:
        jprint("%f%H%VWANG", 2, x - 0x10, y);
        break;
    case 9:
        jprint("%f%H%VHEIHACHI", 3, x - 0x10, y);
        break;
    case 10:
        jprint("%f%H%VLEE", 2, x + 0x10, y);
        break;
    case 11:
        jprint("%f%H%VP.JACK", 2, x - 0x20, y);
        break;
    case 12:
        jprint("%f%H%VARMOR KING", 3, x - 0x38, y);
        break;
    case 13:
        jprint("%f%H%VANNA", 2, x - 8, y);
        break;
    case 14:
        jprint("%f%H%VGANRYU", 3, x, y);
        break;
    case 15:
        jprint("%f%H%VKUMA", 2, x - 0x10, y);
        break;
    case 16:
        jprint("%f%H%VKUNIMITSU", 3, x - 0x20, y);
        break;
    }
}

s32 ForgetLoadedStage();
extern s32 gLastCharacters;
extern s32 gLastCostumes;
extern u8 gCostumes[];
extern u8 gCostume2;

void ForgetStageOnRematch(void) {
    if ((gCharacters[0] == ((u8 *) &gLastCharacters)[0]) && (gCostumes[0] == ((u8 *) &gLastCostumes)[0]) && (gCharacter2 == ((u8 *) &gLastCharacters)[1]) && (gCostume2 == ((u8 *) &gLastCostumes)[1])) {
        ForgetLoadedStage();
    }
    ((u8 *) &gLastCharacters)[0] = gCharacters[0];
    ((u8 *) &gLastCostumes)[0] = gCostumes[0];
    ((u8 *) &gLastCharacters)[1] = gCharacter2;
    ((u8 *) &gLastCostumes)[1] = gCostume2;
}

extern s32 gCreditsTextureSet;

void ForgetCreditsTextures(void) {
    gCreditsTextureSet = -1;
}
