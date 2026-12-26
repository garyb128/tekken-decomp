#include "common.h"
#include "fighter.h"

typedef struct { u8 pad0[0x1C]; s16 roundsWon, pad1E; u8 pad20[0x1D0]; s16 controller; u8 pad1F2[0xE42]; } LocalFighter;
extern s16 gRoundNumber;
extern s16 gMatchIsDemo;
extern s16 gFinishTime;
extern LocalFighter gFighters[];
extern u16 gStage;
extern u16 gWinStreak;
extern u16 gDemoMode;
extern u16 gPlayerMask;
extern u8 gRoundsToWin;
extern u8 gMaxRounds;
extern u8 gHandicap[];
extern u8 gRoundsOption;

void InitMatch(a, b, c, d, e, f) s16 a; s16 b; s16 c; s16 d; s16 e; s16 f; {
    DrawSync(0);
    gRoundNumber = 0;
    gMatchIsDemo = gDemoMode != 0;
    if (gPlayerMask == 3 && IsLongMatchStreak(gWinStreak) != 0 && gRoundsOption < 4) {
        gRoundsToWin = gRoundsOption + 2;
    } else {
        gRoundsToWin = gRoundsOption + 1;
    }
    gFinishTime = 0;
    gMaxRounds = gRoundsToWin * 2 - 1;
    SetFighterModel(&gFighters[0], a, c);
    SetFighterModel(&gFighters[1], d, f);
    if (b == 0) {
        gFighters[0].controller = b + 1;
    } else if (b > 0) {
        gFighters[0].controller = b * 2 + 1;
    }
    if (e == 0) {
        gFighters[1].controller = e + 2;
    } else if (e > 0) {
        gFighters[1].controller = e * 2 + 2;
    }
    SetFighterNames(a, c, d, f);
    SetStreakDisplay(GetStreakSide(), gWinStreak);
    SetStageName(GetStreakSide(), gStage);
    LoadStage(gStage);
    LoadFighterModels(&gFighters[0], &gFighters[1]);
    SetMaxLife(gHandicap[0], &gFighters[0]);
    SetMaxLife(gHandicap[1], &gFighters[1]);
    gFighters[0].roundsWon = gFighters[1].roundsWon = 0;
    gFighters[0].pad1E = gFighters[1].pad1E = 0;
    InitHurtSpheres(&gFighters[0]);
    InitHurtSpheres(&gFighters[1]);
    InitReplay(1);
    InitHitEffects(&gFighters[0], &gFighters[1]);
    InitHimos(&gFighters[0], &gFighters[1]);
    InitMotions();
    printf("start BGM...");
    PlayStageBgm(gStage);
    printf("Requested.\n");
}

extern u8 gTimeOption;
extern u8 gNoTimeLimit;
extern u8 gCameraState;
extern u16 gRoundsPlayed;
extern u16 gStreakSide;
extern s16 gP1Settled;
extern s16 gP2Settled;
extern s16 gRoundDecided;
extern s16 gRoundState;
extern s16 gInputMode;
extern s16 gRoundEndFlags;
extern s16 gAttractViewState;
extern s16 gVisibleFighters;
extern s16 gKnockoutMarked;
extern s16 gReplaySkipped;
extern s16 gKoVoicePlayed[2];
extern s32 gRoundFrames;
extern s32 gChallengerJoined;
extern s32 gPauseToggle;
extern s32 gPaused;
extern s32 gRoundEndFrames;
extern s32 gRoundTimer;

void InitRound(void) {
    Fighter *p, *q;
    s32 i;

    DrawSync(0);
    StopAllSe();
    gRoundFrames = 0;
    gRoundNumber++;
    if (gTimeOption == 5) {
        gNoTimeLimit = 1;
    } else {
        gNoTimeLimit = 0;
    }
    gP1Settled = 0;
    gP2Settled = 0;
    gRoundDecided = 0;
    gCameraState = 0;
    gChallengerJoined = 0;
    gPauseToggle = 0;
    gPaused = 0;
    gRoundState = 0;
    gInputMode = 0;
    gRoundEndFlags = 0;
    gAttractViewState = 0;
    gRoundEndFrames = 0;
    gVisibleFighters = 3;
    gKnockoutMarked = 0;
    gReplaySkipped = 0;
    gKoVoicePlayed[0] = 0;
    gKoVoicePlayed[1] = 0;
    p = &((Fighter *) &gFighters)[0];
    q = &((Fighter *) &gFighters)[1];
    gRoundTimer = (gTimeOption + 2) * 600;
    InitReplay(2);
    ResetMotionBlend(p);
    ResetMotionBlend(q);
    InitOldPositions();
    ClearHitEffects();
    StartHitEffectRecording();
    InitSmoke();
    StartSmokeRecording();
    InitCameraShake();
    for (i = 0; i < 2; i++) {
        ClearInputHistory(p);
        p->pushFrames = 0;
        p->knockbackFrames = 0;
        SetIdleMotion(p, q);
        p->nextMotion = 0;
        p->posX = i == 0 ? -0x3A0 : 0x3A0;
        p->posY = 0;
        p->posZ = 0;
        p->rotX = 0;
        p->rotY = i == 0 ? 0x4000 : -0x4000;
        p->rotZ = 0;
        if (gStage == 1) {
            p->posX += 3000;
            p->posZ -= 3000;
        }
        p->lifeRatio = 0;
        p->headY = -0x5BE;
        p->separateX = 0;
        p->separateY = 0;
        p->separateZ = 0;
        p->holdFrames = -1;
        p->hitStop = 0;
        p->homingState = 0;
        p->juggleCount = 0;
        p->airVelY = 0;
        p->airVelBack = 0;
        p->soundSeq = -1;
        p->roundResult = 0;
        p->endPose = 0;
        p->invincible = 0;
        p->turnFrames = 0;
        p->turnSpeed = 0;
        p->soundPos = 0;
        p->soundTime = 0;
        p->mashLeft = 0;
        p->rootX = p->posX;
        p->rootY = p->posY;
        p->rootZ = p->posZ;
        p->life = p->maxLife;
        p->headX = p->posX;
        p->headZ = p->posZ;
        p->drawRotY = p->rotY;
        p = &((Fighter *) &gFighters)[1];
        q = &((Fighter *) &gFighters)[0];
    }
    p = &((Fighter *) &gFighters)[0];
    InitCpus();
    q = &((Fighter *) &gFighters)[1];
    ResetLifeBars();
    SetPrevWins(((Fighter *) &gFighters)[0].roundsWon, ((Fighter *) &gFighters)[1].roundsWon);
    SetSelectHintSide(gStreakSide);
    himoInit(p, q);
    gRoundsPlayed++;
}

typedef struct { u8 p0[0x20]; s16 roundResult; u8 p22[0xE]; u16 frame, prevFrame; u8 p34[8]; s16 inHitReaction; u8 p3E[8]; s16 inThrow; u8 p48[0x48]; s16 hasFallen; u8 p92[0x246]; u8 rootPos[0xD5C]; } FiY;
extern u16 gPadPressed[];
extern u16 gFrameCount;
extern u8 gCamera[];
extern u8 GsWSMATRIX[];
extern u8 gHudHidden;

s16 UpdateRound(void) {
    FiY *a = &((FiY *) &gFighters)[0], *b = &((FiY *) &gFighters)[1];
    s32 n;

    if (gRoundState == 1) {
        if ((gPadPressed[0] | gPadPressed[1]) & 0x800) {
            gPauseToggle = (gPauseToggle + 1) & 1;
            if (gPauseToggle != 0) {
                StartJoinSe();
            }
        }
    } else {
        gPauseToggle = 0;
    }
    gPaused = gPauseToggle;
    if (gChallengerJoined == 0 && gPauseToggle == 0) {
        if (UpdateReplay() != 0) {
            n = IsReplayWholeFrame(a);
            if (GetActivePadPressed() & 0x800) {
                SkipReplay(a);
                gReplaySkipped = 1;
            }
            UpdateReplayCamera(a, b);
            UpdateCameraShake();
            DrawBackground();
            MakeCameraMatrix(gCamera, GsWSMATRIX);
            DrawField();
            DrawFighters(a, b);
            DrawHimo(0, n);
            DrawHimo(1, n);
            ReplaySmoke(n);
            ReplayHitEffects(n);
        } else {
            UpdateRoundState(a, b);
            DrawFightHud(a, b);
            UpdateFightAngle(a, b);
            LimitFightDistance();
            UpdateFighterMovement(a, b);
            if (a->hasFallen != 0 && a->inHitReaction != 0 && a->inThrow == 0) {
                StartSmoke(((FiY *) &gFighters)[0].rootPos);
                RecordSmoke(((FiY *) &gFighters)[0].rootPos);
            }
            if (b->hasFallen != 0 && b->inHitReaction != 0 && b->inThrow == 0) {
                StartSmoke(((FiY *) &gFighters)[1].rootPos);
                RecordSmoke(((FiY *) &gFighters)[1].rootPos);
            }
            UpdateCamera(a, b);
            UpdateCameraShake();
            DrawBackground();
            MakeCameraMatrix(gCamera, GsWSMATRIX);
            DrawField();
            DrawFighters(a, b);
            if ((u16) gVisibleFighters & 1) {
                DrawHimo(0, 1);
            }
            if ((u16) gVisibleFighters & 2) {
                DrawHimo(1, 1);
            }
            UpdateFighterInputs(a, b);
            UpdateBodySpheres(a);
            UpdateBodySpheres(b);
            if (gCameraState < 3) {
                SeparateFighters(a, b);
            }
            ApplyHits(a, b);
            if (IsMatchEndCamera() == 0) {
                RunMotionEffects(&((FiY *) &gFighters)[0], &((FiY *) &gFighters)[1]);
            }
            ApplyDamage(a, b);
            if (gRoundState != 7) {
                if (gCameraState != 5 || a->roundResult >= 0) {
                    UpdateFighterSounds(a, b);
                }
                if (gCameraState != 5 || b->roundResult >= 0) {
                    UpdateFighterSounds(b, a);
                }
            }
            DrawHitEffects(1);
            AdvanceHitEffectRecording();
            if (gRoundState < 6) {
                DrawSmoke(1);
                AdvanceSmokeRecording();
            }
            ((FiY *) &gFighters)[0].prevFrame = ((FiY *) &gFighters)[0].frame;
            ((FiY *) &gFighters)[1].prevFrame = ((FiY *) &gFighters)[1].frame;
            UpdateFighterActions(a, b);
        }
    } else {
        DrawFightHud(a, b);
        DrawBackground();
        MakeCameraMatrix(gCamera, GsWSMATRIX);
        DrawField();
        DrawFighters(a, b);
        if ((u16) gVisibleFighters & 1) {
            DrawHimo(0, 0);
        }
        if ((u16) gVisibleFighters & 2) {
            DrawHimo(1, 0);
        }
        if ((gFrameCount & 0x18) && gHudHidden == 0) {
            jprint2("%f%c%H%VPAUSE", 1, 3, 226, 38);
        }
    }
    return gRoundState;
}

extern s16 gJoinLocked;
extern s32 gMatchTime;
extern s32 gRoundEndTimeout;
extern s32 gRoundEndDone;
extern u8 gMatchOver;
extern u8 gWinnerSide;
extern u8 D_800B74B0;
extern u8 D_800B74B1;
extern u16 gPadHeld[2];

void UpdateRoundState(Fighter *a, Fighter *b) {
    
    if (gRoundState >= 2) {
        gRoundEndFrames++;
    }
    switch (gRoundState) {
    case 0:
        if (++gRoundFrames > 90) {
            gInputMode = 1;
            gRoundState = 1;
        }
        break;
    case 1:
        gRoundFrames++;
        if ((gRoundDecided = IsRoundOver(a, b)) == 0) {
            if (gNoTimeLimit == 0) {
                gRoundTimer--;
            }
            gMatchTime++;
            break;
        }
        CalcLifeRatios(a, b);
        SetRoundEndFlags(a, b);
        ScoreRound(a, b);
        CopyLoserResult(a, b);
        if (gMatchOver != 0 && !(gPlayerMask >> gWinnerSide & 1)) {
            gJoinLocked = 1;
        }
        gInputMode = 0;
        gP1Settled = 0;
        gP2Settled = 0;
        if (gRoundEndFlags & 1) {
            gRoundEndTimeout = 90;
        } else {
            gRoundEndTimeout = 240;
        }
        D_800B74B0 = 0;
        D_800B74B1 = 0;
        gRoundState = 2;
        gRoundEndDone = 0;
        break;
    case 2:
        gInputMode = 2;
        a->inputLog[a->inputPos] = 5;
        b->inputLog[b->inputPos] = 5;
        if (a->roundResult > 0 && a->stateFlags & STANCE_DOWN) {
            a->mashLeft = 0;
            a->inputLog[a->inputPos] = 2;
        } else if (b->roundResult > 0 && b->stateFlags & STANCE_DOWN) {
            b->mashLeft = 0;
            b->inputLog[b->inputPos] = 2;
        }
        if (gRoundEndFlags & 1) {
            if (a->roundResult >= 0 || (a->stateFlags & STANCE_DOWN && a->motion->next != 1)) {
                gP1Settled = 1;
            }
            if (b->roundResult >= 0 || (b->stateFlags & STANCE_DOWN && b->motion->next != 1)) {
                gP2Settled = 1;
            }
            if ((gP1Settled != 0 && gP2Settled != 0 && gRoundEndFrames > 120) || gRoundEndFrames > 300) {
                gRoundEndDone = 1;
            }
        } else if (gRoundEndFlags & 8) {
            if (gRoundEndFrames == 60) {
                gRoundEndDone = 1;
            }
        } else if (gRoundEndFlags & 4) {
            if (gRoundEndFrames == 60) {
                gRoundEndDone = 1;
            }
        } else if (gRoundEndFlags & 0x10) {
            if (gRoundEndFrames == 60) {
                gRoundEndDone = 1;
            }
        } else if (gRoundEndFlags & 2) {
            if (gRoundEndFrames == 60) {
                gRoundEndDone = 1;
            }
        }
        if ((gPadHeld[0] | gPadHeld[1]) & 4) {
            if (gRoundEndDone != 0 && a->isThrowing == 0 && b->isThrowing == 0) {
                gInputMode = 0;
                gRoundState = 3;
            }
        } else if (gRoundEndDone != 0) {
            gInputMode = 0;
            gRoundState = 3;
        }
        break;
    case 3:
        gRoundState = 5;
        StartReplay();
        break;
    case 4:
        DebugPrintf("%h%vFinish HIM!", 20, 26);
        DebugPrintf("%h%vFinishTime:%04x", 20, 27, gFinishTime);
        if (--gFinishTime > 0) {
            gFinishTime = 0;
        }
        if (gFinishTime == 0) {
            gRoundState = 5;
        }
        break;
    case 5:
        ClearHitEffects();
        InitSmoke();
        StartWinPose(a, b);
        SelectWinCamera(a, b);
        himoInit(a, b);
        gRoundEndTimeout = 300;
        gP1Settled = 0;
        gP2Settled = 0;
        gRoundEndFrames = 0;
        gRoundEndDone = 0;
        gRoundState++;
    case 6:
        if (gCameraState == 2) {
            if (gRoundEndFrames == 60) {
                gRoundEndDone = 1;
            }
        } else if (gCameraState == 6 || gCameraState == 7) {
            if (gRoundEndFrames == 60) {
                gRoundEndDone = 1;
            }
        } else if (gCameraState == 5) {
            if (a->roundResult <= 0 || (a->frame >= *a->motion->anim - 1 && a->motion->flags & 0x10)) {
                gP1Settled = 1;
            }
            if (b->roundResult <= 0 || (b->frame >= *b->motion->anim - 1 && b->motion->flags & 0x10)) {
                gP2Settled = 1;
            }
            if (gP1Settled != 0 && gP2Settled != 0) {
                gRoundEndDone = 1;
            }
        }
        gRoundEndTimeout--;
        if (gRoundEndTimeout < 0) {
            gRoundEndTimeout = 0;
        }
        if (gRoundEndDone != 0 || gRoundEndTimeout <= 0 || (gMatchOver == 0 && gReplaySkipped == 1 && gRoundEndFrames >= 2) || GetActivePadPressed() & 0x800) {
            gRoundState++;
        }
        break;
    case 7:
        break;
    }
}

extern u16 gPlayerMask;
extern u16 gStreakSide;
extern u16 gPadPressed[];
extern u16 gPadPressed2;

s32 GetActivePadPressed(void) {
    switch (gPlayerMask) {
    case 1:
        return gPadPressed[0];
    case 2:
        return gPadPressed2;
    case 3:
        return gPadPressed[0] | gPadPressed2;
    case 0:
    default:
        return 0;
    }
}

void PlayRoundIntroVoice();
void DrawRoundIntroText();
void PlayRoundEndVoice();
void DrawRoundEndText();
void PlayWinnerVoice();
void DrawWinnerText();
s32 CycleCameraPitch();
s32 DrawRoundTimer();
s32 DrawLifeBars();
s32 DrawWinMarks();
s32 DrawStageName();
s32 DrawFighterNames();
s32 DrawWinStreak();
s32 DrawSelectHint();
s32 DrawPlayerHeaders();
extern s32 gPaused;
extern s16 gReplaySkipped;
extern u8 gNoTimeLimit;
extern s16 gRoundState;
extern u8 gHudHidden;
extern s32 gRoundTimer;
extern u16 gDemoMode;
extern u16 gPadPressed[];
extern u16 gStreakSide;
extern u8 gMatchOver;
extern s32 gPauseToggle;
extern s32 gRoundFrames;
extern u8 gVersusMode;

void DrawFightHud(Fighter *p, Fighter *q) {
    if (gDemoMode == 0) {
        if (gHudHidden == 0) {
            switch (gRoundState) {
            case 1:
            case 3:
            case 4:
            case 5:
                break;
            case 0:
                DrawRoundIntroText();
                if (gPauseToggle == 0) {
                    PlayRoundIntroVoice();
                }
                break;
            case 2:
                DrawRoundEndText();
                if (gPauseToggle == 0) {
                    PlayRoundEndVoice();
                }
                break;
            case 6:
            case 7:
                DrawWinnerText();
                if ((gMatchOver != 0) || (gReplaySkipped != 1) || (gPauseToggle != 0)) {
                    PlayWinnerVoice();
                }
                break;
            }
        }
        if (gDemoMode == 0) {
            DrawStageName();
            DrawWinStreak();
            if ((gVersusMode == 0) && ((u32) (gRoundFrames - 0x5B) < 0x1FDU) && (gPaused == 0)) {
                if (gPadPressed[gStreakSide] & 0x100) {
                    CycleCameraPitch();
                }
                DrawSelectHint();
            }
        }
    }
    DrawFighterNames();
    DrawWinMarks(p->roundsWon, q->roundsWon);
    DrawPlayerHeaders();
    if (gNoTimeLimit == 0) {
        DrawRoundTimer(0, gRoundTimer);
    } else {
        DrawRoundTimer(0, -1);
    }
    DrawLifeBars(p->life, p->maxLife, q->life, q->maxLife);
}

s32 PlayVoiceSequence();
extern s32 gRoundIntroVoices;
extern s16 gRoundNumber;
extern u8 gMaxRounds;

void PlayRoundIntroVoice(void) {
    if (gRoundFrames == 1) {
        s32 round = gRoundNumber >= (s32) gMaxRounds ? 9 : gRoundNumber - 1;

        PlayVoiceSequence(((u16 *) &gRoundIntroVoices)[round], 0, 1);
    }
    if (gRoundFrames == 90) {
        PlayVoiceSequence(11, 0, 1);
    }
}

INCLUDE_RODATA("asm/nonmatchings/code_80045130", gRoundIntroVoices);

s32 jprint();
extern s16 gRoundNumber;
extern u8 gMaxRounds;

void DrawRoundIntroText(void) {
    if (gRoundNumber < (s32) gMaxRounds) {
        jprint("%f%H%VROUND %f%1x", 3, 0x94, 0x38, 2, (s32) gRoundNumber);
    } else {
        jprint("%f%H%VFINAL ROUND", 3, 0x68, 0x38);
    }
    if (gRoundFrames >= 0x2E) {
        jprint("%f%H%VREADY?", 2, 0x90, 0x72);
    }
}

s32 PlayVoiceSequence();
extern s32 gRoundEndFrames;
extern s16 gRoundEndFlags;

void PlayRoundEndVoice(void) {
    s32 voice;

    if (gRoundEndFrames == 1) {
        if (gRoundEndFlags & 1) {
            voice = 14;
        } else if (gRoundEndFlags & 8) {
            voice = 19;
        } else if (gRoundEndFlags & 4) {
            voice = 17;
        } else if (gRoundEndFlags & 0x10) {
            voice = 18;
        } else {
            voice = 20;
        }
        PlayVoiceSequence(voice, 0, 1);
    }
}

void DrawRoundEndText(void) {
    s32 *text;
    s32 color;
    s32 x;

    if (gRoundEndFlags & 1) {
        text = "%f%H%VTIME UP";
        color = 3;
        x = 0xA0;
    } else {
        color = 3;
        if (gRoundEndFlags & 8) {
            text = "%f%H%VPERFECT!";
            x = 0x90;
        } else {
            x = 0x70;
            if (gRoundEndFlags & 4) {
                text = "%f%H%VDOUBLE K.O.";
            } else {
                text = "%f%H%VK.O.\0\0%f%H%VKUNIMITSU WINS!\0\0\0%f%H%VKUMA WINS!\0\0\0\0%f%H%VGANRYU WINS!\0\0%f%H%VANNA WINS!\0\0\0\0%f%H%VARMOR KING WINS!\0\0%f%H%VP.JACK WINS!\0\0%f%H%VLEE WINS!\0%f%H%VHEIHACHI WINS!\0\0\0\0%f%H%VWANG WINS!\0\0\0\0%f%H%VMICHELLE WINS!\0\0\0\0%f%H%VYOSHIMITSU WINS!\0\0%f%H%VKING WINS!\0\0\0\0%f%H%VNINA WINS!\0\0\0\0%f%H%VJACK WINS!\0\0\0\0%f%H%VLAW WINS!\0%f%H%VPAUL WINS!\0\0\0\0%f%H%VKAZUYA WINS!";
                color = 2;
                x = 0xD0;
            }
        }
    }
    jprint(text, color, x, 0x72);
}

s32 FadeOutBgm();
extern u8 gWinVoices[];
extern s16 gFighter1RoundResult;
extern s16 gFighter2RoundResult;
extern u8 gCharacters[];
extern u16 gPlayerMask;

void PlayWinnerVoice(void) {
    s32 winner, fade;

    if (gRoundEndFrames == 1) {
        fade = gMatchOver != 0;
        if (gFighter1RoundResult == gFighter2RoundResult) {
            PlayVoiceSequence(15, 0, 1);
        } else {
            winner = gFighter2RoundResult >= gFighter1RoundResult;
            if (gPlayerMask == 3) {
                PlayVoiceSequence(gWinVoices[gCharacters[winner] * 8], winner, 1);
            } else if (((s32) gPlayerMask >> winner) & 1) {
                PlayVoiceSequence(12, 0, 1);
            } else {
                PlayVoiceSequence(13, 0, 1);
                fade = 0;
            }
        }
        if (fade) {
            FadeOutBgm(180);
        }
    }
}

typedef struct { char *name; u8 a; s8 b; } NamePos;
extern NamePos gWinnerTexts[];

void DrawWinnerText(void) {
    char *text;

    if (gFighter1RoundResult == gFighter2RoundResult) {
        jprint("%f%H%VDRAW", 2, 0xAC, 0xB8);
    } else {
        s32 win = gFighter1RoundResult <= gFighter2RoundResult;

        text = "%f%H%VYOU WIN!";
        if (gPlayerMask == 3) {
            NamePos *n = &gWinnerTexts[gCharacters[win]];

            jprint(n->name, n->a, n->b + 0x60, 0xB8);
        } else if ((gPlayerMask >> win) & 1) {
            jprint(text, 2, 0x78, 0xB8);
        } else {
            jprint("%f%c%H%VYOU LOSE", 2, 1, 0x70, 0xB8);
        }
    }
}

s32 IsRoundOver(Fighter *a, Fighter *b) {
    return a->life == 0 || b->life == 0 || gRoundTimer <= 0;
}

void CalcLifeRatios(Fighter *a, Fighter *b) {
    Fighter *p = a;
    u32 i;

    for (i = 0; i < 2; i++) {
        s32 unit = p->maxLife;
        u32 n = p->life;

        unit >>= 12;
        n += unit;
        p->lifeRatio = (n - 1) / unit;
        p = b;
    }
}

typedef struct { u8 pad0[0x1C]; s16 roundsWon, pad1, roundResult; u8 pad2[0x1AA]; u16 lifeRatio; } Man;
extern u8 gRoundsToWin;

void ScoreRound(Man *a, Man *b) {
    Man *p, *q;

    if (a->lifeRatio > b->lifeRatio) {
        a->roundResult = 1;
        b->roundResult = -1;
        a->roundsWon++;
    } else if (a->lifeRatio < b->lifeRatio) {
        a->roundResult = -1;
        b->roundResult = 1;
        b->roundsWon++;
    } else {
        if (a->roundsWon > b->roundsWon || !(a->roundsWon < b->roundsWon || GetTieBreakSide())) {
            p = a;
            q = b;
        } else {
            p = b;
            q = a;
        }
        p->roundsWon++;
        q->roundsWon++;
        p->roundResult = -1;
        q->roundResult = -1;
        if (gVersusMode == 0) {
            if (p->roundsWon >= gRoundsToWin) {
                p->roundResult = 1;
            }
            if (q->roundsWon >= gRoundsToWin) {
                q->roundsWon--;
            }
        }
    }
    if (gRoundNumber >= gMaxRounds || a->roundsWon >= gRoundsToWin || b->roundsWon >= gRoundsToWin) {
        gMatchOver = 1;
        SetMatchWinner(a, b);
    }
}

s32 GetTieBreakSide(void) {
    u16 r;

    switch (gPlayerMask) {
    case 0:
        r = 0; break;
    case 1:
        r = 1; break;
    case 2:
        return r = 0;
    case 3:
        return gStreakSide;
    default:
        r = 0;
        break;
    }
    return r;
}

extern u8 gWinnerSide, gLoserSide;
s32 GetTieBreakSide();

void SetMatchWinner(Fighter *a, Fighter *b) {
    s32 win, lose;

    if (a->roundsWon > b->roundsWon) {
        a->matchResult = 1;
        b->matchResult = -1;
        win = 0;
        lose = 1;
    } else if (a->roundsWon < b->roundsWon) {
        a->matchResult = -1;
        b->matchResult = 1;
        win = 1;
        lose = 0;
    } else if (a->roundsWon == b->roundsWon) {
        a->matchResult = 0;
        b->matchResult = 0;
        win = GetTieBreakSide();
        lose = (win + 1) & 1;
    }
    gWinnerSide = win;
    gLoserSide = lose;
}

void SetRoundEndFlags(Fighter *a, Fighter *b) {
    s32 r = 0;
    Fighter *win;

    if (gRoundTimer <= 0) {
        r |= 1;
    }
    if ((u16) a->lifeRatio == (u16) b->lifeRatio) {
        r |= 0x20;
        if ((u16) a->lifeRatio == 0) {
            r |= 6;
        }
    } else {
        if ((u16) a->lifeRatio > (u16) b->lifeRatio) {
            win = a;
            a = b;
        } else {
            win = b;
        }
        if ((u16) a->lifeRatio == 0) {
            r |= 2;
            if ((u16) win->lifeRatio == 0x1000) {
                r |= 8;
            } else if ((u16) win->lifeRatio < 0xCD) {
                r |= 0x10;
            }
        }
    }
    gRoundEndFlags = r;
}

extern u16 gFrameCount;

void StartWinPose(Fighter *a, Fighter *b) {
    s32 side = gFrameCount & 1;

    if (a->roundResult > 0) {
        a->endPose = side + 1;
        SetWinMotion(a, b, side);
    } else if (b->roundResult > 0) {
        b->endPose = side + 1;
        SetWinMotion(b, a, side);
    }
}

void CopyLoserResult(Fighter *a, Fighter *b) {
    if (a->roundResult < 0) {
        a->endPose = a->roundResult;
    }
    if (b->roundResult < 0) {
        b->endPose = b->roundResult;
    }
}

extern u8 gCameraState;
extern s16 gVisibleFighters;

void SelectWinCamera(Fighter *a, Fighter *b) {
    if (gDemoMode != 0) {
        gVisibleFighters = 3;
    } else if ((a->roundsWon < gRoundsToWin && b->roundsWon < gRoundsToWin) || (a->controller < 3 && a->endPose > 0) || (b->controller < 3 && b->endPose > 0)) {
        if (a->endPose > 0) {
            gCameraState = 3;
            gVisibleFighters = 1;
        } else if (b->endPose > 0) {
            gCameraState = 4;
            gVisibleFighters = 2;
        } else {
            gCameraState = 2;
            gVisibleFighters = 3;
        }
    } else {
        if (a->endPose > 0) {
            gCameraState = 7;
            gVisibleFighters = 2;
        } else if (b->endPose > 0) {
            gCameraState = 6;
            gVisibleFighters = 1;
        } else {
            gCameraState = 2;
            gVisibleFighters = 3;
        }
    }
}

s16 Atan2_16();
s32 DebugPrintf();
extern s16 gFightAngle;

void UpdateFightAngle(Fighter *p, Fighter *q) {
    s32 rootZ;
    s32 rootX;

    rootX = q->rootX - p->rootX;
    rootZ = q->rootZ - p->rootZ;
    if ((rootX != 0) || (rootZ != 0)) {
        gFightAngle = Atan2_16(rootZ, rootX);
    } else {
        DebugPrintf("%h%vDirection:%04x", 1, 0xA, gFightAngle);
    }
    p->foeDir = gFightAngle;
    q->foeDir = gFightAngle - 0x8000;
}

extern u16 gSinTable[], gCosTable[], gCameraPitchSin, gCameraPitchCos;
extern u32 gFightDistance;
extern s32 gFighter1RootX, gFighter2RootX, gFighter1RootZ, gFighter2RootZ, gFighter1PosX, gFighter2PosX, gFighter1PosZ, gFighter2PosZ;

void LimitFightDistance(void) {
    s32 unused[2];
    s32 d = IntSqrt((gFighter1RootX - gFighter2RootX) * (gFighter1RootX - gFighter2RootX) + (gFighter1RootZ - gFighter2RootZ) * (gFighter1RootZ - gFighter2RootZ));

    gFightDistance = d;
    if ((u32) d > 0x2800) {
        s32 i = *(u16 *) &gFightAngle >> 4;
        s32 v, w;

        d -= 0x2800;
        v = d * (s16) gSinTable[i] >> 12;
        gFighter1PosX += v;
        gFighter2PosX -= v;
        w = d * (s16) gCosTable[i] >> 12;
        gFighter1PosZ += w;
        gFighter2PosZ -= w;
    }
}

typedef struct { u8 p0[0x360]; Motion *f360; u8 p364[0x300]; Motion *f664, *f668; u8 p66C[0x5C]; Motion *f6C8; } ActSet;
typedef struct { u8 p[48]; } Info48;
typedef struct {
    s16 player, p2, rotY, p6;
    s32 posX, posY, posZ;
    u8 p14[0x10];
    Motion *rootMotion, *rootFrame, *motion;
    s16 frame, p32, p34;
    u16 stateFlags;
    u8 p38[8];
    s16 holdFrames, p42, p44, inThrow;
    u8 p48[8];
    s16 homingState, p52;
    s32 homingX, homingZ;
    s16 juggleCount, airVelY;
    s32 airVelBack;
    s16 rootMode, p66, turnMode, p6A, wasHit, hasHit, hasMissed, numHitSegments, throwDamageNow;
    u8 p76[0xA];
    u16 foeAngleAbs, turnAngleAbs, foeAngle, turnAngle, p88;
    s16 turnFrom;
    s16 inAir, hasLanded, hasFallen, knockedOut, wasDamaged, damageTaken, counterHit, invincible, pushFrames, pushSpeed, knockbackFrames, pushAngle;
    s16 *knockback;
    s16 turnFrames, turnSpeed, mashLeft, pAE;
    u8 pB0[0xC];
    Info48 *reaction;
    u16 foeDir;
    s16 foeDirSide, drawRotY;
    u8 pC6[0x12A];
    s16 controller, p1F2;
    s32 inputPos;
    u8 input[1], inputLog[0x3C];
    u8 p235[0xA3];
    s32 rootX, rootY, rootZ;
} Pl;
extern s32 gMoveRemainderX[], gMoveRemainderZ[];
extern u16 gKeysHeld, gKeysHeld2;
extern ActSet *gMotions[];
extern Info48 gHitReactions[];
s16 SinQ15();
s16 CosQ15();

/* The entry before the current one in the 60-byte ring at f1F9 (f1F8[n] is f1F9[n - 1]). */
static inline u8 *prev(Pl *p) {
    u8 *q;

    if (p->inputPos != 0) {
        q = p->input;
        q += p->inputPos;
    } else {
        q = &p->inputLog[0x3B];
    }
    return q;
}

/* Has the other fighter reached the end of its move? */
static inline s32 finished(Pl *p, Pl *o) {
    Cancel *s;
    s32 n;

    if (p->inThrow != 0) {
        return 0;
    }
    if (o->inThrow == 0) {
        return 1;
    }
    for (s = o->motion->cancels; s->command != -1; s++) {
    }
    n = s->at ? s->at : *o->motion->anim;
    return o->frame >= n;
}

/* Part t/m of the way from angle `from` to `to` (or to its opposite when diff is over 90 degrees). */
#define turn(out, diff, from, to, t, m) { \
    s16 d; \
    s32 n, a; \
    if (diff < 0x4000) { \
        d = to - from; \
    } else { \
        d = from + 0x8000; \
        d = to - d; \
    } \
    a = t; \
    n = m; \
    if (n == 0) { \
        n = 1; \
    } \
    out = d * a / n + from; \
}

void UpdateFighterMovement(Pl *a, Pl *b) {
    Pl *p, *o;
    s32 i;

    for (i = 0, p = a; i < 2; i++, p = b) {
        p->wasHit = 0;
        p->hasHit = 0;
        p->hasMissed = 0;
        p->hasLanded = 0;
        p->hasFallen = 0;
        p->knockedOut = 0;
        p->wasDamaged = 0;
        p->damageTaken = 0;
        p->counterHit = 0;
    }
    for (i = 0, p = a; i < 2; i++, p = b) {
        p->foeAngle = p->rotY - p->foeDir;
        if (p->foeAngle > 0x7FFF) {
            p->foeAngleAbs = 0xFFFF - p->foeAngle;
        } else {
            p->foeAngleAbs = p->foeAngle;
        }
        if (gFightDistance > 0x200) {
            if (p->foeAngleAbs < 0x4000) {
                p->foeDirSide = p->foeDir;
            } else {
                p->foeDirSide = (s16) p->foeDir + 0x8000;
            }
        }
        p->turnAngle = p->turnFrom - p->foeDir;
        if (p->turnAngle > 0x7FFF) {
            p->turnAngleAbs = 0xFFFF - p->turnAngle;
        } else {
            p->turnAngleAbs = p->turnAngle;
        }
    }
    for (i = 0, p = a, o = b; i < 2; i++, p = b, o = a) {
        s32 push;

        if (p->mashLeft != 0) {
            if (finished(p, o)) {
                if (p->inputLog[p->inputPos] & 0xF0) {
                    p->mashLeft -= 2;
                }
                if ((p->inputLog[p->inputPos] & 0xF) != 5 && (p->inputLog[p->inputPos] & 0xF) != (*prev(p) & 0xF)) {
                    p->mashLeft -= 2;
                }
                if (p->mashLeft < 0) {
                    p->mashLeft = 0;
                }
            }
        }
        switch (p->homingState) {
        case 1:
            if (p->frame >= p->rootMotion->airStart) {
                s32 n = p->rootMotion->airEnd - p->frame;
                s32 far;

                if (n == 0) {
                    n = 1;
                }
                p->homingState = 2;
                if (p == b) {
                    n = -n;
                }
                if (p->motion->flags & 4) {
                    far = 0x800;
                } else if (p->motion->flags & 8) {
                    far = 0x1000;
                } else {
                    far = 0x800;
                }
                if (far < gFightDistance) {
                    n = (s32) (n * gFightDistance) / far;
                }
                p->homingX = (b->rootX - a->rootX) / n;
                p->homingZ = (b->rootZ - a->rootZ) / n;
                p->rootMode = 2;
            }
            break;
        case 2:
            p->posX += p->homingX;
            p->posZ += p->homingZ;
            if (p->frame >= p->rootMotion->airEnd) {
                p->homingState = 0;
                p->homingX = 0;
                p->homingZ = 0;
                p->posX = p->rootX;
                p->posZ = p->rootZ;
            }
            break;
        }
        if (p->motion->airStart != 0 && p->frame >= p->motion->airStart - 1 && p->frame <= p->motion->airEnd) {
            s32 v = p->motion->speed;

            if (v != 0) {
                s32 x = p->posX;
                s32 z = p->posZ;

                gMoveRemainderX[i] += v * SinQ15(p->rotY) / 0x7FFF;
                gMoveRemainderZ[i] += v * CosQ15(p->rotY) / 0x7FFF;
                p->posX -= gMoveRemainderX[i] >> 8;
                p->posZ -= gMoveRemainderZ[i] >> 8;
                gMoveRemainderX[i] += (p->posX - x) << 8;
                gMoveRemainderZ[i] += (p->posZ - z) << 8;
            }
        }
        if (p->juggleCount != 0) {
            p->airVelY += 6;
            p->posY += p->airVelY;
            p->posX += SinQ15(p->rotY + 0x8000) * p->airVelBack / 0x7FFF;
            p->posZ += CosQ15(p->rotY + 0x8000) * p->airVelBack / 0x7FFF;
            if (p->airVelY > 0 && p->posY >= -440) {
                p->posX = p->rootX;
                p->posY = 0;
                p->posZ = p->rootZ;
                if (p->juggleCount != 0) {
                    p->hasFallen = 1;
                }
                p->juggleCount = 0;
                p->airVelY = 0;
                p->airVelBack = 0;
                p->rootMode = 2;
            }
        }
        if (gCharacters[p->player] == 0x10) {
            Motion *m = p->motion;
            u16 pad = p->player == 0 ? gKeysHeld : gKeysHeld2;

            if (p->controller >= 3) {
                pad |= 0x60;
            }
            if ((pad & 0x60) && p->frame < m->hitStart && (m == gMotions[p->player]->f664 || m == gMotions[p->player]->f668 || m == gMotions[p->player]->f360)) {
                p->posX += SinQ15(p->foeDirSide) * 60 / 0x7FFF;
                p->posZ += CosQ15(p->foeDirSide) * 60 / 0x7FFF;
            }
        }
        if (p->turnFrames != 0) {
            p->turnFrames--;
            p->rotY += p->turnSpeed;
        }
        push = 0;
        if (p->pushFrames > 0) {
            p->pushFrames--;
            push = p->pushSpeed;
        }
        if (p->knockbackFrames > 0) {
            p->knockbackFrames--;
            push += *p->knockback++;
        }
        if (push != 0) {
            p->posX += push * SinQ15(p->pushAngle) / 0x7FFF;
            p->posZ += push * CosQ15(p->pushAngle) / 0x7FFF;
        }
        switch (p->turnMode) {
        case 1:
            if (p->frame < p->motion->hitStart) {
                p->drawRotY = p->rotY;
            } else if (gMotions[p->player]->f6C8 == p->motion) {
                if (gCharacters[p->player] == 6 || gCharacters[p->player] == 0x10) {
                    if (gCharacters[(p->player + 1) & 1] == 9) {
                        p->drawRotY = p->rotY;
                    }
                }
            } else {
                p->drawRotY = p->foeDirSide;
            }
            break;
        case 2:
            if (p->motion->airStart == 0) {
                turn(p->drawRotY, p->foeAngleAbs, p->rotY, p->foeDir, p->frame, *p->motion->anim);
            } else if (p->frame < p->motion->airEnd) {
                turn(p->drawRotY, p->foeAngleAbs, p->rotY, p->foeDir, p->frame, p->motion->airEnd);
            } else {
                p->drawRotY = p->foeDirSide;
            }
            break;
        case 3:
            if (p->frame < 9) {
                turn(p->drawRotY, p->turnAngleAbs, p->turnFrom, p->foeDir, p->frame, 8);
            } else if (p->frame == 9) {
                p->rotY = p->drawRotY = p->foeDirSide;
            } else {
                p->drawRotY = p->rotY;
            }
            break;
        case 4:
            if (p->frame < 9) {
                turn(p->drawRotY, p->turnAngleAbs, p->turnFrom, p->foeDir, p->frame, 8);
            } else if (p->frame == 9) {
                p->rotY = p->drawRotY = p->foeDirSide;
            } else {
                p->drawRotY = p->rotY;
            }
            break;
        case 0:
            p->drawRotY = p->rotY;
            break;
        }
    }
    for (i = 0, p = a, o = b; i < 2; i++, p = b, o = a) {
        if (p->invincible > 0) {
            p->invincible--;
        }
        p->throwDamageNow = 0;
        if (p->frame >= p->motion->hitStart && p->frame <= p->motion->hitEnd) {
            if (p->motion->hitFrom2 != 0) {
                p->numHitSegments = 2;
            } else {
                p->numHitSegments = 1;
            }
        } else {
            p->numHitSegments = 0;
        }
        if (p->juggleCount != 0 || (p->frame >= p->motion->airStart && p->frame <= p->motion->airEnd)) {
            p->inAir = 1;
        } else {
            p->inAir = 0;
        }
        if (p->frame == p->motion->airEnd && p->holdFrames == -1 && p->frame != 1 && p->rootMode != 2) {
            if (p->stateFlags & STANCE_DOWN) {
                p->hasFallen = 1;
                StartCameraShake(0);
            } else {
                p->hasLanded = 1;
            }
        }
        p->reaction = &gHitReactions[o->motion->reaction];
    }
    if (a->inThrow == 0 && b->inThrow == 0) {
        SaveOldPositions(a, b);
    }
}

#undef turn

s32 AnimateFighter();
s32 SaveOldHitPoints();
s32 UpdateHitPoints();
extern s16 gVisibleFighters;

void DrawFighters(s32 p, s32 q) {
    if (gVisibleFighters & 1) {
        if (gPaused == 0) {
            SaveOldHitPoints(p);
        }
        AnimateFighter(p);
        if (gPaused == 0) {
            UpdateHitPoints(p);
        }
    }
    if (gVisibleFighters & 2) {
        if (gPaused == 0) {
            SaveOldHitPoints(q);
        }
        AnimateFighter(q);
        if (gPaused == 0) {
            UpdateHitPoints(q);
        }
    }
}

extern u8 gCameraState;
extern s16 gIntroCameraIndex;
extern s16 gAttractViewState;
extern u16 gAttractViewIndex;
extern u16 gRoundsPlayed;

void UpdateCamera(Fighter *a, Fighter *b) {
    if (gDemoMode != 0) {
        switch (gAttractViewState) {
        case 0:
            StartAttractView(gAttractViewIndex & 3, a, b);
            gAttractViewIndex++;
            gAttractViewState++;
            break;
        case 1:
            UpdateAttractView(a, b);
            break;
        }
    } else {
        switch (gCameraState) {
        case 0:
            StartIntroCamera(gIntroCameraIndex, &((Fighter *) &gFighters)[0], &((Fighter *) &gFighters)[1]);
            InitMatchCamera();
            gIntroCameraIndex++;
            gCameraState++;
            break;
        case 1:
            if ((s16) UpdateIntroCamera() != 0) {
                gCameraState++;
            }
            break;
        case 2:
            UpdateMatchCamera(&((Fighter *) &gFighters)[0], &((Fighter *) &gFighters)[1]);
            break;
        case 3:
            if (gRoundsPlayed & 1) {
                StartWinCameraA(a);
            } else {
                StartWinCameraB(a);
            }
            gCameraState = 5;
            break;
        case 4:
            if (gRoundsPlayed & 1) {
                StartWinCameraA(b);
            } else {
                StartWinCameraB(b);
            }
            gCameraState = 5;
            break;
        case 5:
            if (a->roundResult > 0) {
                if (gRoundsPlayed & 1) {
                    UpdateWinCameraA(a);
                } else {
                    UpdateWinCameraB(a);
                }
            } else if (b->roundResult > 0) {
                if (gRoundsPlayed & 1) {
                    UpdateWinCameraA(b);
                } else {
                    UpdateWinCameraB(b);
                }
            }
            break;
        case 6:
            SetOverheadCamera(&((Fighter *) &gFighters)[0]);
            break;
        case 7:
            SetOverheadCamera(&((Fighter *) &gFighters)[1]);
            break;
        }
    }
    UpdateScreenSides(a, b);
}

extern u8 gCameraState;

s32 IsRoundCamera(void) {
    return (u8) gCameraState < 2U;
}

s32 IsMatchEndCamera(void) {
    return (u32) (gCameraState - 6) < 2U;
}

s32 ClearInputHistory();
s32 UpdateFighterInput();
extern s16 gInputMode;

void UpdateFighterInputs(s32 p, s32 q) {
    switch (gInputMode) {
    case 0:
        ClearInputHistory(p);
        ClearInputHistory(q);
        break;
    case 1:
        UpdateFighterInput(p);
        UpdateFighterInput(q);
        break;
    case 2:
        break;
    }
}

typedef struct { s16 x; u8 p[14]; } V10;
typedef struct { u8 p0[0x14]; u16 id_model; u8 p16[0x16]; Motion *motion; s16 frame; u8 p32[0x152]; V10 bodyRadii[4]; } Ch;
extern s16 gBodySphereRadii[];

void UpdateBodySpheres(Ch *p) {
    s16 i = 0;
    s16 j = p->id_model * 4;

    switch (p->motion->bodyShape) {
    case 0:
        for (i = 0; i < 4; i++) {
            p->bodyRadii[i].x = gBodySphereRadii[j++];
        }
        break;
    case 1:
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        break;
    case 2:
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        break;
    case 3:
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        break;
    case 4:
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        break;
    case 5:
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        break;
    case 6:
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        break;
    case 7:
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        break;
    case 8:
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = 0; j++;
        break;
    case 9:
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = 0; j++;
        break;
    case 10:
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = 0; j++;
        break;
    case 11:
        break;
    case 12:
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = 0; j++;
        break;
    case 13:
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = 0; j++;
        break;
    case 14:
        p->bodyRadii[i++].x = gBodySphereRadii[j++];
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = 0; j++;
        break;
    case 15:
        for (i = 0; i < 4; i++) {
            p->bodyRadii[i].x = gBodySphereRadii[j++] >> 1;
        }
        break;
    case 16:
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = 0; j++;
        p->bodyRadii[i++].x = 0; j++;
        break;
    case 17:
        if (p->frame < p->motion->hitEnd) {
            for (i = 0; i < 4; i++) {
                p->bodyRadii[i].x = gBodySphereRadii[j++] >> 1;
            }
        } else {
            for (i = 0; i < 4; i++) {
                p->bodyRadii[i].x = gBodySphereRadii[j++];
            }
        }
        break;
    }
}

s32 PushFightersApart();

void SeparateFighters(Fighter *a, Fighter *b) {
    Fighter *p = a;
    s32 i;

    if (a->inThrow == 0 && b->inThrow == 0) {
        PushFightersApart();
        for (i = 0; i < 2; i++) {
            p->posX += p->separateX;
            p->posY += p->separateY;
            p->posZ += p->separateZ;
            p->rootX += p->separateX;
            p->rootY += p->separateY;
            p->rootZ += p->separateZ;
            p = b;
        }
    }
}

extern s32 gHitResult1, gHitResult2;

void ApplyHits(void *a, void *b) {
    s32 hit = CheckHits(a, b, &gHitResult1, &gHitResult2);
    Fighter *p = a;
    Fighter *q = b;
    s32 bit = 1;
    s16 i = 0;

    do {
        if ((hit & bit) && (p->attackFlags & q->stateFlags & STANCES_UP) && p->hitDone == 0) {
            p->hitDone = 1;
            p->hitLanded = 1;
            p->hasHit = 1;
            q->inHitReaction = 1;
            q->wasHit = 1;
            if (p->damage != 0 || q->inAir != 0) {
                q->wasDamaged = 1;
                q->invincible = 4;
            }
        } else if ((Motion *) p->motion->hitEnd == p->frame && p->hitLanded == 0) {
            p->hasMissed = 1;
        }
        i++;
        p = b;
        q = a;
        bit = 2;
    } while (i < 2);
}

typedef struct { s16 player; u8 p2[2]; s16 rotY; u8 p6[0x10]; s16 costume, isDevil; u8 p1A[0x12]; u8 *motion; s16 frame; u8 p32[2]; s16 damage; u8 p36[2]; u16 attackFlags, guardFlags; u8 p3C[0xC]; s16 isThrowing; u8 p4A[0x22]; s16 wasHit; u8 p6E[6]; s16 throwDamageNow; u8 p76[0x1C]; s16 knockedOut, wasDamaged, damageTaken, counterHit; u8 p9A[0x12A]; s32 life; u8 p1C8[0x110]; s32 rootX, rootY, rootZ; u8 p2E4[0x3B4]; s32 headY; u8 p69C[0x998]; } Fi_8DAC;
extern s32 gHitResult1;
extern s32 gHitResult2;

void ApplyDamage(Fi_8DAC *a, Fi_8DAC *b) {
    Fi_8DAC *p = a, *q = b;
    s32 *t;
    s32 i;
    s16 d;

    if (gRoundDecided != 0) {
        return;
    }
    for (t = &gHitResult1, i = 0; i < 2; i++, p = b, t = &gHitResult2, q = a) {
        if (q->isThrowing != 0) {
            if (q->throwDamageNow != 0) {
                p->life -= q->damage << 16;
                StartCameraShake(1);
            }
        } else if (p->wasHit != 0) {
            if (p->guardFlags & q->attackFlags) {
                p->life -= 0;
                StartHitEffect(2, 2, t);
                RecordHitEffect(2, 2, t);
            } else if ((d = q->damage) != 0) {
                if (p->damage != 0) {
                    if (p->frame < p->motion[0x20]) {
                        if (q->isDevil != 0 && q->costume != 0 && gCharacters[q->player] == 0) {
                            d += q->damage / 2 + p->damage / 2;
                        } else {
                            d += q->damage / 4 + p->damage / 4;
                        }
                        p->counterHit = 1;
                    }
                }
                p->life -= d << 16;
                StartDamageEffect(d, p, 1 - i, t);
                p->damageTaken = d;
            } else {
                StartHitEffect(2, 1, t);
                RecordHitEffect(2, 1, t);
            }
        }
        if (p->life <= 0) {
            p->life = 0;
            p->knockedOut = 1;
            if (gKnockoutMarked == 0) {
                MarkReplayStart(q);
                gKnockoutMarked = 1;
            }
        }
    }
}

s32 StartThrown();
s32 ContinueThrown();
s32 ChooseNextMotion();
s32 ChooseHitReaction();
s32 ShiftMotion();
extern u16 gFrameCount;

void UpdateFighterActions(Fighter *a, Fighter *b) {
    Fighter *first, *second, *p, *q;
    s32 i, firstReady, secondReady;

    if (gFrameCount & 1) {
        p = first = a;
        q = b;
    } else {
        p = first = b;
        q = a;
    }
    second = q;
    for (i = 0; i < 2; i++) {
        ChooseNextMotion(p, q);
        if (p->life == 0 && !(p->nextMotion->stateFlags & STANCE_DOWN) && p->wasHit != 0) {
            p->inAir = 1;
            ChooseHitReaction(p, q);
        }
        p = second;
        q = first;
    }
    p = first;
    q = second;
    firstReady = p->nextMotion != 0 && p->frame >= p->nextFrame;
    secondReady = q->nextMotion != 0 && q->frame >= q->nextFrame;
    if (p->nextShift == 1 && firstReady) {
        StartThrown(q, p);
        ShiftMotion(p, q);
        ShiftMotion(q, p);
        return;
    }
    if (q->nextShift == 1 && secondReady) {
        StartThrown(p, q);
        ShiftMotion(q, p);
        ShiftMotion(p, q);
        return;
    }
    if (p->nextShift == 3 && firstReady) {
        ContinueThrown(q, p);
        ShiftMotion(p, q);
        ShiftMotion(q, p);
        return;
    }
    i = 0;
    if (q->nextShift == 3 && secondReady) {
        ContinueThrown(p, q);
        ShiftMotion(q, p);
        ShiftMotion(p, q);
        return;
    }
    p = first;
    q = second;
    do {
        ShiftMotion(p, q);
        i++;
        p = second;
        q = first;
    } while (i < 2);
}

typedef struct { s16 r, pad; s32 rr; s32 rest[3]; } Sphere;
typedef struct { u8 pad[0x14]; s16 id_model; u8 pad2[0x11E]; Sphere hurtRadii[4]; } Body;
extern s16 gHurtSphereRadii[][4];

void InitHurtSpheres(Body *p) {
    s16 *row = gHurtSphereRadii[p->id_model];
    s16 i;

    for (i = 0; i < 4; i++) {
        s32 r = row[i];

        p->hurtRadii[i].r = r;
        p->hurtRadii[i].rr = r * r;
    }
}
