#include "common.h"

typedef struct { u8 min, sec, sect, track; } Loc;
typedef struct { char *name, *path; u16 frames, next; u8 volume[4]; u16 width, height; s16 grey, found; u8 pos[24]; } Movie;

extern Loc gTracks[];
extern Movie *gMovie;
extern s32 gVlcBuffers[];

INCLUDE_RODATA("asm/nonmatchings/code_80079D8C", gTrackVolumes);

INCLUDE_RODATA("asm/nonmatchings/code_80079D8C", D_8001DED4);

INCLUDE_RODATA("asm/nonmatchings/code_80079D8C", gStageTracks);

INCLUDE_RODATA("asm/nonmatchings/code_80079D8C", gBgmTrackSets);

INCLUDE_RODATA("asm/nonmatchings/code_80079D8C", sCdReady);

typedef struct { s32 name, path, state; Loc pos; u32 size; u8 rest[16]; } Cpx;
extern u32 gCdMode;
extern Cpx gCpxFiles[];
extern s32 gSavedReadyCallback;
extern s32 gCpxPart;
extern s32 gCpxPartSectors;
extern s32 gCpxHeader;
extern s32 gCpxSectorsLeft;
extern s32 gCpxStatus;
extern u32 *gCpxDest;
void CpxHeaderReady();

s32 start_cd_read_complex(u32 n, u32 *dst) {
    u8 param[8];
    Cpx *f;

    MuteCd();
    StopMovieAudio();
    StopBgm();
    if (gCdMode != 0) {
        printf("CD-ROM mode collision.\n");
        printf("Now on mode #%d.\n", gCdMode);
        return 1;
    }
    if (n >= 35) {
        printf("Illegal complex-file No.%d\n", n);
        return 2;
    }
    MuteCd();
    f = &gCpxFiles[n];
    if (f->state < 0) {
        printf("Cpx-file #%d is not usable.($%08x)\n", n, f);
        return 2;
    }
    if (f->state == 0) {
        if (FindCdFile(&f->pos, f->path) == 0) {
            f->state = -1;
            printf("Cpx-file #%d not found.\n", n);
            return 2;
        }
        f->state = 1;
    }
    gCpxSectorsLeft = (f->size + 0x7FF) >> 11;
    printf("Load start [%s]\n", f->name);
    printf("Sectors %d\n", gCpxSectorsLeft);
    printf("Header will be stored: $%08x\n", &gCpxHeader);
    gCpxDest = dst;
    while (*gCpxDest != 0) {
        printf("Data on $%08x\n", *gCpxDest++);
    }
    param[0] = 0x80;
    if (CdControl(14, param, 0) == 0) {
        gCpxSectorsLeft = 0;
        printf("Cpx-read mode set failed.\n");
        return 3;
    }
    if (CdControl(6, &f->pos, 0) == 0) {
        gCpxSectorsLeft = 0;
        printf("Cpx-read read command set failed.\n");
        return 4;
    }
    gSavedReadyCallback = CdReadyCallback(CpxHeaderReady);
    gCpxDest = dst;
    gCpxPart = 0;
    gCpxPartSectors = 1;
    gCdMode = 3;
    gCpxStatus = gCpxSectorsLeft;
    return 0;
}

extern s32 gCpxPart;
extern s32 gCpxPartSectors;
extern s32 gCpxSectorsLeft;
extern s32 gCpxStatus;

s32 GetCpxReadStatus(s32 *status) {
    status[0] = gCpxPart;
    status[1] = gCpxPartSectors;
    status[2] = gCpxSectorsLeft;
    return gCpxStatus;
}

s32 RunMovie();
extern s32 gMovieResult;
extern u32 gCdMode;

s32 PlayMovie(void) {
    s32 r = 0;

    if (gCdMode == 4) {
        r = gMovieResult = RunMovie(0);
    }
    return r;
}

extern u32 gCdMode;

void UpdateCd(void) {
    switch (gCdMode) {
    case 1:
        UpdateBgm();
        break;
    case 5:
        UpdateMovieAudio();
        break;
    case 4:
        printf("Movie ???\n");
        gCdMode = 0;
        break;
    default:
        printf("Unknown CD job\n");
        gCdMode = 0;
        break;
    case 0:
    case 2:
        break;
    }
}

s32 GetMovieResult(void) {
    return gMovieResult;
}

s32 StFreeRing();
void MuteCd();
void SetCdVolume();
void printf();
s32 DecDCTReset();
s32 DecDCToutCallback();
s32 CdReadyCallback();
s32 CdControlB();
s32 CdDataCallback();
s32 StGetNext();

void StopMovieAudio(void) {
    s32 header[8];
    s32 volume[2];
    s32 mode[2];
    s32 data[2];
    if (gCdMode == 5)
    {
        while (StGetNext(data, header) == 0) {
            StFreeRing(data[0]);
        }

        ((s8 *) volume)[0] = 0;
        ((s8 *) volume)[1] = 0;
        ((s8 *) volume)[2] = 0;
        ((s8 *) volume)[3] = 0;
        ((s32 (*)()) SetCdVolume)(volume);
        *(u8 *) mode = 0x80;
        CdControlB(0xE, mode, 0);
        DecDCTReset(0);
        DecDCToutCallback(0);
        CdReadyCallback(0);
        CdDataCallback(0);
        CdControlB(9, 0, 0);
        ((s32 (*)()) MuteCd)();
        gCdMode = 0;
        ((s32 (*)()) printf)("Movie ADPCM Stopped.\n");
    }
}

typedef struct { Loc pos; u32 size; u8 name[16]; } File;
extern s32 sLine;
extern s32 gCdPath;
extern s32 sCdFilePos;
extern s32 sCdFileSize;
extern s32 sCdSeekFailed;
extern s32 sCdReadFailed;
extern s32 sCdReadError;
extern s32 sCdReadComplete;

s32 ReadFileByName(s32 name, s32 dst) {
    File f;
    u8 param[8];
    s32 left;

    StopMovieAudio();
    printf(&sLine, name);
    MakeCdPath(name, &gCdPath);
    printf(&sLine, &gCdPath);
    MuteCd();
    if (CdSearchFile(&f, &gCdPath) == 0) {
        printf("[%s] not found.\n", &gCdPath);
        exit(1);
    }
    CdSetDebug(0);
    printf(&sCdFilePos, f.name, f.pos.min, f.pos.sec, f.pos.sect);
    printf(&sCdFileSize, f.size, dst);
    param[0] = 0x80;
    CdControl(14, param, 0);
    if (CdControl(2, &f.pos, 0) == 0) {
        printf(&sCdSeekFailed);
        exit(1);
    }
    gCdMode = 2;
    if (CdRead((f.size + 0x7FF) >> 11, dst, 0x80) == 0) {
        printf(&sCdReadFailed);
        exit(1);
    }
    while ((left = CdReadSync(1, 0)) > 0) {
        VSync(0);
    }
    if (left < 0) {
        printf(&sCdReadError);
        exit(1);
    }
    printf(&sCdReadComplete);
    gCdMode = 0;
    return f.size;
}

INCLUDE_RODATA("asm/nonmatchings/code_80079D8C", sCdFilePos);

INCLUDE_RODATA("asm/nonmatchings/code_80079D8C", sCdFileSize);

INCLUDE_RODATA("asm/nonmatchings/code_80079D8C", sCdSeekFailed);

INCLUDE_RODATA("asm/nonmatchings/code_80079D8C", sCdReadFailed);

INCLUDE_RODATA("asm/nonmatchings/code_80079D8C", sCdReadError);

INCLUDE_RODATA("asm/nonmatchings/code_80079D8C", sCdReadComplete);

void StopBgm();
s32 CdControl();
s32 CdReadSync();
s32 CdRead();
extern s32 sCdFilePos;
extern s32 sCdFileSize;
extern s32 sCdReadError;
extern s32 sCdReadComplete;

typedef struct { u8 pos[4]; s32 size; char name[16]; } CdFile;

s32 ReadCdFile(CdFile *file, int dst) {
    s32 mode[2];
    s32 result;
    u32 sectors;

    ((s32 (*)()) MuteCd)();
    ((s32 (*)()) StopMovieAudio)();
    ((s32 (*)()) StopBgm)();
    ((s32 (*)()) printf)(&sCdFilePos, file->name, file->pos[0], file->pos[1], file->pos[2]);
    ((s32 (*)()) printf)(&sCdFileSize, file->size, dst);
retry:
    *(u8 *) mode = 0x80;
    while (CdControl(0xE, mode, 0) == 0) {
        ((s32 (*)()) printf)("CD mode set defused in file read.\n");
    }
    while (CdControl(2, file, 0) == 0) {
        ((s32 (*)()) printf)("CD seek defused in file read.\n");
    }
    gCdMode = 2;
    sectors = (u32) (file->size + 0x7FF) >> 11;
    while (CdRead(sectors, dst, 0x80) == 0) {
        ((s32 (*)()) printf)("Read start defused in file read.\n");
    }
    do {
        result = CdReadSync(1, 0);
    } while (result > 0);
    gCdMode = 0;
    if (result < 0) {
        ((s32 (*)()) printf)(&sCdReadError);
        goto retry;
    }
    ((s32 (*)()) printf)(&sCdReadComplete);
    return file->size;
}

s32 FindCdFile();
void SetMovieBuffers();
void InitMovieScreen();
void printf();
extern Movie gMovies[];

s32 OpenMovie(u32 id) {
    Movie *movie;

    if (id >= 12) {
        ((s32 (*)()) printf)("Illegal Movie #%d\n", id);
        return 0;
    }
    movie = &gMovies[id];
    gMovie = movie;
    if (movie->found < 0) {
        ((s32 (*)()) printf)("Cannot watch [%s]\n", movie->name);
        return 0;
    }
    if (movie->found == 0) {
        if (FindCdFile(movie->pos, movie->path) == 0) {
            gMovie->found = -1;
            return 0;
        }
        gMovie->found = 1;
    }
    ((s32 (*)()) SetMovieBuffers)(0x80140000, 0x8014FA00, 0x8016F400, 0x8015F400, 0x20);
    InitMovieScreen(gMovie->width, gMovie->height);
    ((s32 (*)()) printf)("VLC #0 at $%08x - %08x\n", 0x80140000, 0x8014F9FF);
    ((s32 (*)()) printf)("VLC #1 at $%08x - %08x\n", 0x8014FA00, 0x8015F3FF);
    ((s32 (*)()) printf)("Rngbuf at $%08x - %08x\n", 0x8015F400, 0x8016F3FF);
    ((s32 (*)()) printf)("IMGbuf at $%08x - %08x\n", 0x8016F400, 0x80194BFF);
    ((s32 (*)()) printf)("[%s] coming soon.\n", gMovie->name);
    gCdMode = 4;
    return 1;
}

typedef struct { u8 b[8]; } Name8;
extern s32 gTrackCount;
extern s32 gBgmState;
extern s32 gBgmRepeat;
extern s32 gCdFading;
extern u8 gCdVolume;
extern s32 gBgmTrack;
extern Name8 gTrackVolumes[];

s32 PlayBgm(track, repeat) u8 track; s32 repeat; {
    u8 param[8];

    if (gCdMode == 1 && track == gBgmTrack) {
        FadeCdVolume(&gCdVolume, &gTrackVolumes[track], 5);
        gBgmRepeat = repeat;
        return 1;
    }
    if (gCdMode == 5) {
        StopMovieAudio();
    }
    if ((u32) gCdMode >= 2 || track < 2 || gTrackCount < track) {
        return 0;
    }
    gBgmState = 0;
    gBgmTrack = track;
    gBgmRepeat = repeat;
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x7F, 0x7F);
    FadeCdVolume(0, &gTrackVolumes[gBgmTrack], 0);
    SetCdVolume(&gCdVolume);
    gCdFading = 0;
    param[0] = 5;
    CdControl(14, param, 0);
    printf("CD-DA play at %02x'%02x\"%02x (#%dtrk)\n", gTracks[gBgmTrack].min, gTracks[gBgmTrack].sec, gTracks[gBgmTrack].sect, gBgmTrack);
    gCdMode = 1;
    return 1;
}

extern const s8 D_8001DED4[][8];

s32 RestoreBgmVolume(void) {
    if (gCdMode != 1 || gCdFading != 0) {
        return 1;
    }
    return FadeCdVolume(&gCdVolume, D_8001DED4[gBgmTrack], 5);
}

void FadeCdVolume();
extern s32 gBgmRepeat;
extern u8 gCdVolume;

s32 FadeOutBgm(s32 frames) {
    if (gCdMode != 1) {
        return 1;
    }
    FadeCdVolume(&gCdVolume, 0, frames);
    gBgmRepeat = 0;
    return 0;
}

s32 CdControl();

void StopBgm(void) {
    if (gCdMode == 1) {
        FadeCdVolume(0, 0, 0);
        CdControl(9, 0, 0);
        gCdMode = 0;
    }
}

s32 PlayBgm();
extern s32 gStageTracks;
extern u8 gBgmOption;

s32 PlayStageBgm(u32 stage) {
    u8 *tracks;

    if (stage >= 11 || gBgmOption == 2) {
        return 0;
    }
    tracks = (u8 *) &gStageTracks;
    if (gBgmOption != 0) {
        tracks = (u8 *) &gStageTracks + 14;
    }
    return PlayBgm(tracks[stage], 1);
}

extern u8 gSelectTracks[];

s32 PlaySelectBgm(void) {
    s32 track;

    if (gBgmOption == 2) {
        return 1;
    }
    track = gBgmOption != 0 ? 14 : 0;
    return PlayBgm(gSelectTracks[track], 1);
}

typedef struct { u8 a, b; } Vol;
extern const Vol gBgmTrackSets[];

void PlayCreditsBgm(void) {
    PlayBgm(gBgmTrackSets[gBgmOption ? 7 : 0].a, 0);
}

void PlayNameEntryBgm(void) {
    PlayBgm(gBgmTrackSets[gBgmOption ? 7 : 0].b, 0);
}

s32 OpenMovie();
extern s32 gEndingMovies;

s32 OpenEndingMovie(u32 character) {
    if (character < 8U)
    {
        return OpenMovie(((s32 *) &gEndingMovies)[character]);
    }
    if (character)
    {
        return 0;
    }
    else
    {
        return 0;
    }
}

s32 OpenTitleMovie(u32 id) {
    s32 result;

    if (id < 4) {
        result = OpenMovie(id);
    } else {
        result = 0;
    }
    return result;
}

u8 *MakeCdPath(u8 *src, u8 *dst) {
    u8 *d = dst;
    s32 dot = 0;
    u8 c;

    while ((c = *src++) != 0) {
        if (c == '/') {
            c = '\\';
            dot = 0;
        }
        if ((u8) (c - 'a') < 26) {
            c -= 0x20;
        }
        *d = c;
        if (c == '.') {
            dot = 1;
        }
        d++;
    }
    if (!dot) {
        *d++ = '.';
    }
    *d++ = ';';
    *d++ = '1';
    *d = 0;
    return dst;
}

void CopyCdFileInfo();
typedef struct { u8 b[0x18]; } CdFileInfo;
typedef struct { s32 known; CdFileInfo info; u8 p1C[8]; } CpxFile;
extern CdFileInfo gCpxFileInfo[];
extern CpxFile gCpxFileTable[];



void InitCpxFiles(void) {
    s32 pad[6];
    s32 i;

    for (i = 0; i < 35; i++) {
        ((s32 (*)()) CopyCdFileInfo)(&gCpxFileInfo[i], &gCpxFileTable[i].info);
        gCpxFileTable[i].known = 1;
    }
}

s32 CdReadyCallback();
s32 CdGetSector();
s32 CdDataCallback();
extern s32 gSavedDataCallback;
extern s32 gCpxHeader;
void CpxHeaderLoaded();
void CpxSectorReady();

void CpxHeaderReady(void) {
    CdReadyCallback(&CpxSectorReady);
    gSavedDataCallback = CdDataCallback(&CpxHeaderLoaded);
    CdGetSector(&gCpxHeader, 0x200);
}

void CpxNextSector();
extern s32 D_801263C0;
extern s32 *gCpxHeaderPtr;
void CpxSectorLoaded();

void CpxHeaderLoaded(void) {
    CdDataCallback(&CpxSectorLoaded);
    gCpxHeaderPtr = (s32 *) &gCpxHeader;
    gCpxHeaderPtr++;
    D_801263C0 = *gCpxHeaderPtr++;
    CpxNextSector();
}

extern s32 gCpxWritePtr;

void CpxSectorReady(void) {
    CdGetSector(gCpxWritePtr, 0x200);
    gCpxWritePtr += 0x800;
}

void CpxNextSector();

void CpxSectorLoaded(void) {
    CpxNextSector();
}

INCLUDE_RODATA("asm/nonmatchings/code_80079D8C", gEndingMovies);

void CpxNextSector(void) {
    s32 r = 7;

    if (--gCpxSectorsLeft <= 0) {
        r = 6;
    }
    if (--gCpxPartSectors <= 0) {
        do {
            gCpxPart++;
            gCpxPartSectors = *gCpxHeaderPtr++;
            if (gCpxPartSectors < 0) {
                r &= ~2;
            }
            gCpxWritePtr = *gCpxDest++;
            if (gCpxWritePtr == 0) {
                r &= ~4;
            }
        } while (r == 7 && gCpxPartSectors <= 0);
    }
    if (r == 7) {
        gCpxStatus = gCpxSectorsLeft;
    } else {
        CdReadyCallback(gSavedReadyCallback);
        CdDataCallback(gSavedDataCallback);
        CdControl(9, 0, 0);
        gCdMode = 0;
        if (r != 0) {
            gCpxStatus = r - 8;
        } else {
            gCpxStatus = 0;
        }
        printf("Cpx-read end in $%02x\n", (u8) gCpxStatus);
        if (0) {
            printf("Movie file number???\n");
        }
    }
}

void CopyCdFileInfo();
s32 DecDCTReset();
typedef struct { u8 b[0x18]; } MovieFileInfo;
extern MovieFileInfo gMovieFileInfo[];

extern s32 gNextMovie;

void InitMovies(void) {
    s32 i;

    DecDCTReset(0);
    gNextMovie = -1;
    for (i = 0; i < 12; i++) {
        ((s32 (*)()) CopyCdFileInfo)(&gMovieFileInfo[i], gMovies[i].pos);
        gMovies[i].found = 1;
    }
    gMovieResult = 0;
}

extern s32 gMovieVlcBuffer;
extern s32 gMovieRing;
extern s32 gMovieRingSize;
extern s32 gMovieImage;

void SetMovieBuffers(s32 vlc0, s32 vlc1, s32 image, s32 ring, s32 ringSize) {
    gVlcBuffers[0] = vlc0;
    gMovieVlcBuffer = vlc1;
    gMovieImage = image;
    gMovieRing = ring;
    gMovieRingSize = ringSize;
}

s32 SetDefDrawEnv();
s32 SetDefDispEnv();
extern s32 gMovieImagePtr;
extern s32 gMovieWidth;
extern s32 gMovieHeight;
extern s32 gMovieSliceSize;
extern s32 gMovieDrawEnvs;
extern s8 D_800E80E6;
extern s8 D_800E80E8;
extern s8 D_800E8142;
extern s8 D_800E8144;
extern s32 gMovieDispEnvs;
typedef struct { s32 img, rect, done; RECT r[2]; RECT slice; } Dec;
extern Dec gMovieDecoder;

typedef struct { u8 p0[0x16]; u8 dtd, dfe, isbg, r, g, b; u8 dr[0x40]; } MovieDrawEnv;
typedef struct { u8 b[0x14]; } MovieDispEnv;
void InitMovieScreen(w, h) s16 w; s16 h; {
    s32 uw = (u16) w, uh = (u16) h;
    MovieDrawEnv *draw = (MovieDrawEnv *) &gMovieDrawEnvs;
    MovieDispEnv *disp = (MovieDispEnv *) &gMovieDispEnvs;

    SetDefDrawEnv(&draw[0], 0, 0, uw, uh);
    SetDefDrawEnv(&draw[1], 0, uh, uw, uh);
    draw[1].dtd = draw[0].dtd = 0;
    draw[1].isbg = draw[0].isbg = 0;
    SetDefDispEnv(&disp[0], 0, uh, uw, uh);
    SetDefDispEnv(&disp[1], 0, 0, uw, uh);
    gMovieDecoder.r[0].x = 0;
    gMovieDecoder.r[0].y = 0;
    gMovieDecoder.r[0].w = w;
    gMovieDecoder.r[0].h = h;
    gMovieDecoder.r[1].x = 0;
    gMovieDecoder.r[1].y = h;
    gMovieDecoder.r[1].w = w;
    gMovieDecoder.r[1].h = h;
    gMovieDecoder.img = 0;
    gMovieWidth = uw;
    gMovieHeight = uh;
    gMovieSliceSize = uh * 8;
    gMovieImagePtr = gMovieImage;
}

void ResetMovieSlice(s32 buffer) {
    gMovieDecoder.rect = buffer;
    gMovieDecoder.slice.x = gMovieDecoder.r[buffer].x;
    gMovieDecoder.slice.y = gMovieDecoder.r[buffer].y;
    gMovieDecoder.slice.w = 0x10;
    gMovieDecoder.slice.h = *(u16 *) &gMovieHeight;
}

typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 b[0x14]; } DispEnv;
typedef struct { u8 b[0x5C]; } DrawEnv;
extern s32 gActiveBuffer;
extern s32 gMovieFrame;

s32 RunMovie(void) {
    Rect r;
    s32 ret, n;

    printf("Blocked in Seek");
    if (CdControlB(2, gMovie->pos, 0) == 0) {
        printf("Seek failed.");
        return 1;
    }
    printf(" ... END\n");
    ResetMovieSlice(gActiveBuffer);
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x7F, 0x7F);
    FadeCdVolume(0, gMovie->volume, 0);
    SetCdVolume(&gCdVolume);
    StartMovieStream(0x0FFFFFFF);
    if (DecodeMovieFrame() < 0) {
        ret = -1;
    } else {
        while (1) {
            DecDCTin(gVlcBuffers[gMovieDecoder.img], 2);
            DecDCTout(gMovieImagePtr, gMovieSliceSize);
            if (DecodeMovieFrame() < 0) {
                ret = 1;
                break;
            }
            WaitMovieFrame();
            DrawSync(0);
            VSync(0);
            n = gMovieDecoder.rect;
            PutDispEnv(&((DispEnv *) &gMovieDispEnvs)[n]);
            PutDrawEnv(&((DrawEnv *) &gMovieDrawEnvs)[n]);
            if (gMovie->frames < gMovieFrame) {
                gNextMovie = gMovie->next;
                ret = 1;
                break;
            }
            if (IsMovieSkipped(gMovie) != 0 && gMovieFrame < gMovie->frames - 4) {
                gNextMovie = -1;
                ret = -1;
                break;
            }
        }
    }
    func_8007B6E4();
    gCdMode = 5;
    if (ret < 0 || gNextMovie <= 0) {
        StopMovieAudio();
    }
    r.x = 0;
    r.y = 0;
    r.w = 0x200;
    r.h = 0x1E0;
    ClearImage(&r, gMovie->grey, gMovie->grey, gMovie->grey);
    r.x = 0;
    r.y = 0;
    r.w = 0x200;
    r.h = 10;
    ClearImage(&r, 0, 0, 0);
    r.x = 0;
    r.y = 0xF0;
    r.w = 0x200;
    r.h = 10;
    ClearImage(&r, 0, 0, 0);
    return ret;
}

s32 StSetRing();
s32 StSetStream();
void StartMovieRead();
s32 DecDCTReset();
s32 DecDCToutCallback();
extern s32 gMovieStreamState;
void MovieSliceDone();

void StartMovieStream(s32 endFrame) {
    gMovieStreamState = 0;
    gMovieDecoder.done = 0;
    DecDCTReset(0);
    DecDCToutCallback(&MovieSliceDone);
    StSetRing(gMovieRing, gMovieRingSize);
    StSetStream(0, 1, endFrame, 0, 0);
    StartMovieRead();
}

s32 CdRead2();

void StartMovieRead(void) {
    do {

    } while (CdRead2(0x1C0) == 0);
}

extern u32 gMovieDecodedFrame;
extern u32 gMovieReadyFrame;

s32 DecodeMovieFrame(void) {
    s32 n = 0x800000;
    s32 next;

    while ((next = NextMovieFrame()) == 0) {
        if (gMovieStreamState == 3) {
            return -2;
        }
        if (--n <= 0) {
            return -1;
        }
    }
    gMovieDecoder.img = gMovieDecoder.img ? 0 : 1;
    DecDCTvlc(next, gVlcBuffers[gMovieDecoder.img]);
    StFreeRing(next);
    if (gMovieDecodedFrame < gMovieReadyFrame) {
        gMovieDecodedFrame = gMovieReadyFrame;
    }
    return 0;
}

extern s32 gMovieFrame, gMovieWidth, gMovieHeight, gMovieStreamState;

/* PsyQ StHEADER: the header of a movie sector */
typedef struct { u16 id, type, secCount, nSectors; u32 frameCount, frameSize; u16 width, height; u32 headm, headv; } StHEADER;

s32 *NextMovieFrame(void) {
    s32 *head;
    StHEADER *info;
    s32 n = 0x800000;

    while (StGetNext(&head, &info) != 0) {
        if (--n <= 0) {
            return 0;
        }
    }
    gMovieFrame = info->frameCount;
    if (head[0] != info->headm || head[1] != info->headv || gMovieWidth != info->width || gMovieHeight != info->height) {
        gMovieStreamState = 3;
        return 0;
    }
    return head;
}

void func_8007B6E4(void) {
}

void WaitMovieFrame(void) {
    s32 n = 0x800000;

    while (gMovieDecoder.done == 0) {
        if (--n == 0) {
            DecDCTReset(1);
            gMovieDecoder.slice.x = gMovieDecoder.r[gMovieDecoder.rect].x;
            gMovieDecoder.slice.y = gMovieDecoder.r[gMovieDecoder.rect].y;
            gMovieImagePtr = gMovieImage;
        }
    }
    gMovieDecoder.done = 0;
}

s32 ReadPads();
extern u16 gPadHeld;
extern u16 gPadHeld2;
extern u16 gPadPressed;
extern u16 gPadPressed2;

s32 IsMovieSkipped(void) {
    ReadPads();
    return ((gPadPressed | gPadPressed2) & 0x800) && (gPadHeld | gPadHeld2) == 0x800;
}

void MovieSliceDone(void) {
    LoadImage(&gMovieDecoder.slice, gMovieImagePtr);
    gMovieDecoder.slice.x += gMovieDecoder.slice.w;
    gMovieImagePtr += gMovieSliceSize * 4;
    if (gMovieDecoder.slice.x < gMovieDecoder.r[gMovieDecoder.rect].x + gMovieDecoder.r[gMovieDecoder.rect].w) {
        DecDCTout(gMovieImagePtr, gMovieSliceSize);
    } else {
        gMovieDecoder.rect = gMovieDecoder.rect ? 0 : 1;
        gMovieDecoder.slice.x = gMovieDecoder.r[gMovieDecoder.rect].x;
        gMovieDecoder.slice.y = gMovieDecoder.r[gMovieDecoder.rect].y;
        gMovieImagePtr = gMovieImage;
        gMovieDecoder.done = 1;
    }
}

s32 GetTrackList();
extern s32 gTrackCount;
extern s32 gBgmTrack;
extern s32 gCdFading;
extern s32 gCdFadeFrames;
extern s32 gCdFadeLeft;

void InitBgm(void) {
    s32 i;

    gBgmTrack = -1;
    gBgmRepeat = 0;
    gCdFading = 0;
    gCdFadeFrames = 10000;
    gCdFadeLeft = 0;
    gTrackCount = GetTrackList(&gTracks);
    ((s32 (*)()) printf)("%d Tracks\n", gTrackCount);
    ((s32 (*)()) printf)("All CD length %02x'%02x\"%02x\n", gTracks[0].min, gTracks[0].sec, gTracks[0].sect);
    for (i = 0; i <= gTrackCount + 1; i++) {
        ((s32 (*)()) printf)("#%02d: %02x'%02x\"%02x\n", i, gTracks[i].min, gTracks[i].sec, gTracks[i].sect);
    }
}

extern s32 gGalagaCheat;
extern s32 gGalagaDoubleShip;
extern s32 gGalagaFirstStagePerfect;
extern s32 gGalagaContinues;
extern s32 gGalagaLastStagePerfect;
extern s32 gBootDoubleShip;
extern s32 gBootFirstStagePerfect;
extern s32 gBootLastStagePerfect;
extern s32 gBootContinues;
extern s32 gBootCheat;

void CopyBootResult(void) {
    gGalagaDoubleShip = gBootDoubleShip;
    gGalagaFirstStagePerfect = gBootFirstStagePerfect;
    gGalagaLastStagePerfect = gBootLastStagePerfect;
    gGalagaContinues = gBootContinues;
    gGalagaCheat = gBootCheat;
}

extern s32 D_800B8004;
extern s32 gBgmWait;

void UpdateBgm(void) {
    u8 param[8];
    u8 result[8];
    s32 end;

    if (gCdFading != 0 && UpdateCdFade() != 0) {
        gBgmState = 2;
    }
    switch (gBgmState) {
    case 0:
        if (CdControl(3, &gTracks[gBgmTrack], 0) != 0) {
            gBgmWait = 0;
            D_800B8004 = 100;
            gBgmState++;
        } else {
            printf("CD play defused.\n");
        }
        break;
    case 1:
        if (CdReady(1, result) == 1) {
            gBgmWait = 0;
            gBgmState++;
        } else {
            gBgmWait++;
            if (gBgmWait > 90) {
                gBgmState = 0;
            }
        }
        break;
    case 2:
        end = 0;
        if (CdReady(1, result) == 1) {
            gBgmWait = 0;
            if (D_800B8004 < result[1]) {
                end = 1;
            } else {
                D_800B8004 = result[1];
            }
        } else {
            gBgmWait++;
        }
        if (gBgmWait > 90) {
            end = 1;
        }
        if (end) {
            if (gBgmRepeat != 0) {
                printf("CD track repeat.\n");
                gBgmState = 0;
            } else {
                printf("CD track end.\n");
                gBgmState++;
            }
        }
        break;
    case 3:
        param[0] = 0x80;
        if (CdControl(14, param, 0) != 0) {
            printf("CD in double speed.\n");
            gCdMode = 0;
        } else {
            printf("CD command defused.\n");
        }
        break;
    default:
        printf("Unknown CD state.\n");
        gCdMode = 0;
        break;
    }
}

s32 StFreeRing();
void StopMovieAudio();
void printf();
s32 StGetNext();

void UpdateMovieAudio(void) {
    s32 header[8];
    s32 data[2];
    s32 i;

    if (--gNextMovie < 0) {
        StopMovieAudio();
        gNextMovie = -1;
        return;
    }
    for (i = 0; StGetNext(data, header) == 0; i++) {
        StFreeRing(data[0]);
    }
    if (i != 0) {
        ((s32 (*)()) printf)("%d ring buffers trashed.\n", i);
    }
}

s32 CdSyncCallback();
extern s8 gCdSyncStatus;
extern s32 gCdSyncResult;
extern s32 gCdSyncResult1;

void CdSyncDone(state, words) s8 state; s32 *words; {
    gCdSyncStatus = state;
    gCdSyncResult = words[0];
    gCdSyncResult1 = words[1];
    CdSyncCallback(0);
}

extern s32 gCdSilence;
extern s32 gCdFading;
extern s32 gCdFadeFrames;
extern s32 gCdFadeLeft;
extern u8 gCdVolume1;
extern u8 gCdVolume2;
extern u8 gCdVolume3;
extern u8 gCdFadeFrom;
extern u8 gCdFadeFrom1;
extern u8 gCdFadeFrom2;
extern u8 gCdFadeFrom3;
extern u8 gCdFadeTo;
extern u8 gCdFadeTo1;
extern u8 gCdFadeTo2;
extern u8 gCdFadeTo3;

void FadeCdVolume(u8 *from, u8 *to, s32 frames) {
    if (from == NULL) {
        from = (u8 *) &gCdSilence;
    }
    if (to == NULL) {
        to = (u8 *) &gCdSilence;
    }
    gCdFadeFrom = from[0];
    gCdFadeFrom1 = from[1];
    gCdFadeFrom2 = from[2];
    gCdFadeFrom3 = from[3];
    gCdFadeTo = to[0];
    gCdFadeTo1 = to[1];
    gCdFadeTo2 = to[2];
    gCdFadeTo3 = to[3];
    if (frames <= 0) {
        gCdVolume = gCdFadeTo;
        gCdVolume1 = gCdFadeTo1;
        gCdVolume2 = gCdFadeTo2;
        gCdVolume3 = gCdFadeTo3;
        gCdFading = 0;
        return;
    }
    gCdFadeFrames = frames;
    gCdFadeLeft = frames;
    gCdFading = 1;
}

s32 LerpCdVolume();
void SetCdVolume();
extern s32 gCdFading;
extern s32 gCdFadeLeft;
extern u8 gCdVolume1;
extern u8 gCdVolume2;
extern u8 gCdVolume3;
extern u8 gCdFadeFrom;
extern u8 gCdFadeFrom1;
extern u8 gCdFadeFrom2;
extern u8 gCdFadeFrom3;
extern u8 gCdFadeTo;
extern u8 gCdFadeTo1;
extern u8 gCdFadeTo2;
extern u8 gCdFadeTo3;

s32 UpdateCdFade(void) {
    s32 left;
    s32 silent;

    left = gCdFadeLeft - 1;
    gCdFadeLeft = left;
    if (left <= 0) {
        gCdVolume = gCdFadeTo;
        gCdVolume1 = gCdFadeTo1;
        gCdVolume2 = gCdFadeTo2;
        gCdVolume3 = gCdFadeTo3;
    } else {
        gCdVolume = LerpCdVolume(gCdFadeFrom, gCdFadeTo);
        gCdVolume1 = LerpCdVolume(gCdFadeFrom1, gCdFadeTo1);
        gCdVolume2 = LerpCdVolume(gCdFadeFrom2, gCdFadeTo2);
        gCdVolume3 = LerpCdVolume(gCdFadeFrom3, gCdFadeTo3);
    }
    if ((gCdVolume == gCdFadeTo) && (gCdVolume1 == gCdFadeTo1) && (gCdVolume2 == gCdFadeTo2) && (gCdVolume3 == gCdFadeTo3)) {
        gCdFading = 0;
    }
    SetCdVolume((u8 *) &gCdVolume);
    silent = 0;
    if ((gCdVolume == 0) && (gCdVolume1 == 0) && (gCdVolume2 == 0)) {
        silent = gCdVolume3 == 0;
    }
    return silent;
}

extern s32 gCdFadeFrames;

s32 LerpCdVolume(s32 from, s32 to) {
    return (to - ((s32) (((to & 0xFF) - (from & 0xFF)) * gCdFadeLeft) / (s32) gCdFadeFrames)) & 0xFF;
}

void MuteCd(void) {
    u8 volume[4];

    volume[0] = 0;
    volume[1] = 0;
    volume[2] = 0;
    volume[3] = 0;
    SetCdVolume(volume);
}

s32 CdMix();
extern u8 gStereoOption;

void SetCdVolume(u8 *volume) {
    u8 mix[8];

    if (gStereoOption != 0) {
        mix[0] = volume[0];
        mix[1] = volume[1];
        mix[2] = volume[2];
        mix[3] = volume[3];
    } else {
        mix[0] = volume[0] >> 1;
        mix[1] = volume[0] >> 1;
        mix[2] = volume[2] >> 1;
        mix[3] = volume[2] >> 1;
    }
    CdMix(mix);
}

void func_8007C21C(void) {
}

void CopyCdFileInfo(s32 *src, s32 *dst) {
    s32 i;

    for (i = 6; i > 0; i--) {
        *dst++ = *src++;
    }
}

typedef struct { u8 r, g, b, n; } Quad;

s32 GetTrackList(Quad *dst) {
    Quad *src = (Quad *) 0x80140200;
    s32 n = src->n;
    s32 i;

    for (i = n; i >= 0; i--) {
        dst->r = src->r;
        dst->g = src->g;
        dst->b = src->b;
        dst->n = 0;
        dst++;
        src++;
    }
    return n;
}

INCLUDE_ASM("asm/nonmatchings/code_80079D8C", func_8007C2B0);

void printf(void) {
}

void __main(void) {
}
