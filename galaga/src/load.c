#include "game.h"

void InitSound(void) {
    SsInit();
    SsSetStereo();
    SsSetTickMode(0x1000);
    SsStart();
    SsSetMVol(0x7F, 0x7F);
    printf("OpenHead(Galaga) Start...");
    if (SsVabOpenHeadSticky(gGalagaVabHead, 0, 0x4EC80) == 0) {
        printf(gDoneText);
    } else {
        printf("Failed.\n");
    }
    printf("TransBody(Galaga) Start...");
    if (SsVabTransBody(gGalagaVabBody, 0) == 0) {
        printf(gDoneText);
    } else {
        printf("Failed.\n");
    }
    printf("TransCompleted(Galaga) Start...");
    SsVabTransCompleted(1);
    printf(gDoneText);
}

void UpdateSound(void) {
    SsSeqCalledTbyT();
}


void PlaySound(sound) s16 sound; {
    SsUtKeyOnV(gSoundVoices[sound], 0, sound, 0, 0x3C, 0, 0x5C, 0x5C);
}

INCLUDE_RODATA("asm/nonmatchings/load", gSoundVoices);

void PlayHitSound(kind) s16 kind; {
    s16 sound;

    switch (kind) {
    case 3:
        sound = 4;
        break;
    case 1:
    case 5:
        sound = 0;
        break;
    case 2:
    case 4:
    case 6:
    case 7:
    case 9:
        sound = 2;
        break;
    case 0:
    case 8:
        sound = 1;
        break;
    }
    PlaySound(sound);
}

INCLUDE_RODATA("asm/nonmatchings/load", gDiscPaths);

void FindDiscFiles(void) {
    DiscFile *file;
    s32 i;
    u8 mode[4];

    gLoadJob = 0;
    gJobStep = 0;
    i = 0;
    file = gDiscFiles;
loop:
    if (FindFile(&file->file, file->path) != 0) {
        file->found = 1;
    } else {
        file->found = -1;
        printf("[%s] not found.\n", file->path);
    }
    i++;
    file++;
    if (i < 6) goto loop;
    gTrackCount = CdGetToc(gDiscToc);
    mode[0] = 0x80;
    CdControl(0xE, mode, 0);
}

/* Leaves the results of the game and the disc's track list for TEKKEN.EXE, then starts it.
 * TEKKEN.EXE (CheckDevilUnlock) opens Devil Kazuya when the last stage was perfect with at most one continue and no cheat. */
s32 LeaveGalaga(void) {
    u8 *n = &gDiscToc[0].track;
    s32 *src = (s32 *) gDiscToc;
    s32 *dst;
    s32 i;

    dst = (s32 *) 0x80140000;
    dst[0] = gDoubleShip;
    dst[1] = gFirstStagePerfect;
    dst[2] = gLastStagePerfect;
    dst[3] = gContinuesUsed;
    dst[4] = gCheatUsed;
    dst = (s32 *) 0x80140200;
    *n = gTrackCount;
    for (i = 0; i <= gTrackCount; i++) {
        *dst++ = *src++;
    }
    LaunchTekken();
}

/* One step of loading, called every frame: textures, then sounds, then TEKKEN.EXE */
s32 LoadTekken(void) {
    s32 r = 1;
    s32 done;

    switch (gLoadJob) {
    case 0:
        done = LoadTextures();
        goto check;
    case 1:
        done = LoadWaves();
        goto check;
    case 2:
        done = LoadTekkenExe();
check:
        if (done < 0) {
            r = -1;
        }
        break;
    case 3:
        r = 0;
        break;
    default:
        printf("Unknown read job %d\n", gLoadJob);
        exit(1);
        break;
    }
    return r;
}

s32 LoadTextures(void) {
    DiscFile *file = &gDiscFiles[0];
    s32 r = 1;
    s32 left;

    switch (gJobStep) {
    case 0:
        if (file->found <= 0) {
            ShowLoadError(2);
            printf("TIM [%s] not found.\n", file->path);
            gLoadJob = -1;
            r = -1;
        } else {
            gJobStep++;
        }
        break;
    case 1:
        if (StartFileRead(&file->file, 0x80010000) == 0) {
            ShowLoadError(3);
            printf("TIM read defused.\n");
        } else {
            gJobStep++;
        }
        break;
    case 2:
        left = ((s32 (*)()) GetReadStatus)();
        if (left == 0) {
            gJobStep++;
        } else if (left < 0) {
            ShowLoadError(6);
            printf("Tim read error.\n");
            gLoadJob = -1;
            r = -1;
        }
        break;
    case 3:
        gTimPack = (TimPack *) 0x80010000;
        gTimIndex = 0;
        gJobStep++;
        break;
    case 4:
        if (gTimIndex < gTimPack->count) {
            gPackedTim = (u8 *) gTimPack;
            gPackedTim += ((u32 *) gTimPack)[gTimIndex * 2 + 1];
            LoadTim(gPackedTim);
            gTimIndex++;
        } else {
            gJobStep++;
        }
        break;
    case 5:
        r = 0;
        gJobStep = 0;
        gLoadJob++;
        printf("Tex job complete.\n");
        break;
    default:
        ShowLoadError(0);
        printf("Unknown TIM job.\n");
        gLoadJob = -1;
        break;
    }
    return r;
}

s32 ReadWave(void) {
    DiscFile *file;
    s32 r = 1;
    s32 left;

    switch (gWaveStep) {
    case 0:
        file = &gDiscFiles[gWaveHeadFile];
        if (file->found < 0) {
            ShowLoadError(2);
            printf("Wave head [%s] not found.\n", file->path);
            gLoadJob = -1;
            r = -1;
        }
        file = &gDiscFiles[gWaveBodyFile];
        if (file->found < 0) {
            ShowLoadError(2);
            printf("Wave body [%s] not found.\n", file->path);
            gLoadJob = -1;
            r = -1;
        } else {
            gWaveStep++;
        }
        break;
    case 1:
        file = (DiscFile *) &gDiscFiles[0].file;
        if (StartFileRead(&file[gWaveHeadFile], gWaveHeadDest) == 0) {
            ShowLoadError(3);
            printf("Read wave head defused.\n");
        } else {
            gWaveStep++;
        }
        break;
    case 2:
        left = ((s32 (*)()) GetReadStatus)();
        if (left == 0) {
            gWaveStep++;
            printf("Wave head at $%08x\n", gWaveHeadDest);
        } else if (left < 0) {
            gLoadJob = -1;
            r = -1;
            ShowLoadError(6);
            printf("Wave head read error.\n");
        }
        break;
    case 3:
        file = (DiscFile *) &gDiscFiles[0].file;
        if (StartFileRead(&file[gWaveBodyFile], gWaveBodyDest) != 0) {
            gWaveStep++;
        } else {
            ShowLoadError(3);
            printf("Read wave body defused.\n");
        }
        break;
    case 4:
        left = ((s32 (*)()) GetReadStatus)();
        if (left == 0) {
            gWaveStep++;
            printf("Wave body at $%08x\n", gWaveBodyDest);
        } else if (left < 0) {
            gLoadJob = -1;
            r = -1;
            ShowLoadError(6);
            printf("Wave body read error.\n");
        }
        break;
    case 5:
        r = 0;
        break;
    default:
        ShowLoadError(0);
        printf("Unknown VAB trans job.\n");
        gLoadJob = -1;
        break;
    }
    return r;
}

s32 LoadWaves(void) {
    s32 r = 1;
    s32 left;

    switch (gJobStep) {
    case 0:
        gWaveVab = 2;
        gWaveHeadFile = 1;
        gWaveBodyFile = 2;
        gWaveHeadDest = 0x80130000;
        gWaveBodyDest = 0x800D0000;
        gWaveSpuDest = 0x1000;
        gWaveStep = 0;
        gJobStep++;
        break;
    case 1:
        left = ReadWave();
        if (left == 0) {
            gJobStep++;
        } else if (left < 0) {
            printf("Error at wave #0.\n");
            r = -1;
        }
        break;
    case 2:
        gWaveVab = 3;
        gWaveHeadFile = 3;
        gWaveBodyFile = 4;
        gWaveHeadDest = 0x80138000;
        gWaveBodyDest = 0x800FAAA0;
        gWaveSpuDest = 0x2BAA0;
        gWaveStep = 0;
        gJobStep++;
        break;
    case 3:
        left = ReadWave();
        if (left == 0) {
            gJobStep++;
        } else if (left < 0) {
            printf("Error at wave #1.\n");
            r = -1;
        }
        break;
    case 4:
        r = 0;
        gJobStep = 0;
        gLoadJob++;
        printf("Wave job complete.\n");
        break;
    default:
        ShowLoadError(0);
        printf("Unknown Wave job.\n");
        gLoadJob = -1;
        break;
    }
    return r;
}

void LoadTim(u8 *tim) {
    TIM_IMAGE im;

    if (OpenTIM(tim) == -1) {
        printf("TIM OPEN ERROR! in LoadTim()\n");
    }
    ReadTIM(&im);
    if (im.prect->x != 0 || im.prect->y != 0) {
        LoadImage(im.prect, im.paddr);
    }
    if ((im.mode & 8) && (im.crect->x != 0 || im.crect->y != 0)) {
        LoadImage(im.crect, im.caddr);
    }
}

s32 LoadTekkenExe(void) {
    DiscFile *file = &gDiscFiles[5];
    s32 r = 1;
    s32 left, n;

    switch ((s32) gJobStep) {
    case 0:
        if (file->found > 0) {
            gJobStep = 1;
        } else {
            ShowLoadError(2);
            printf("Exe file [%s] not found.\n", file->path);
            r = -1;
        }
        break;
    case 1:
        left = StartExeLoad(&file->file);
        if (left == 0) {
            gJobStep++;
            break;
        }
        switch (left) {
        case 1:
            ShowLoadError(1);
            break;
        case 2:
            ShowLoadError(3);
            break;
        default:
            ShowLoadError(0);
            break;
        }
        break;
    case 2:
        left = GetExeSectorsLeft();
        if (left == 0) {
            gJobStep++;
        } else if (left < 0) {
            ShowLoadError(6);
            gJobStep = -1;
            r = -1;
        }
        break;
    case 3:
        r = 0;
        gJobStep = 0;
        gLoadJob++;
        break;
    default:
        ShowLoadError(0);
        printf("Unknown tekken job.\n");
        gLoadJob = -1;
        break;
    }
    return r;
}


/* Paints one pixel of video memory in the colour of the error */
void ShowLoadError(s32 color) {
    RECT r;

    r.x = 0x92;
    r.y = 0x1E0;
    r.w = 1;
    r.h = 1;
    ClearImage(&r, gErrorColors[color][0], gErrorColors[color][1], gErrorColors[color][2]);
}

INCLUDE_RODATA("asm/nonmatchings/load", gErrorColors);
