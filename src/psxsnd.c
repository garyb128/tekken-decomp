#include "common.h"
#include "fighter.h"

INCLUDE_RODATA("asm/nonmatchings/psxsnd", gVabSpuAddresses);

INCLUDE_RODATA("asm/nonmatchings/psxsnd", gVab2SpuAddress);

INCLUDE_RODATA("asm/nonmatchings/psxsnd", gVab3SpuAddress);

extern s8 gVabHead1[], gVabHead2[];

s8 *GetVabHeadBuffer(id) s16 id; {
    switch (id) {
    case 2:
        return (s8 *) 0x80130000;
    case 3:
        return (s8 *) 0x80138000;
    case 1:
        return gVabHead1;
    case 4:
        return gVabHead1;
    case 5:
        return gVabHead2;
    }
}

s16 SsVabOpenHead();
s32 printf();
extern s32 gVabSpuAddresses[];

void OpenVabHead(id, head) s16 id; s32 head; {
    if ((s16) ((s32 (*)()) SsVabOpenHead)(head, id, gVabSpuAddresses[id]) < 0) {
        printf("Failed.\n");
    }
}

s32 SsVabTransCompleted();
s32 printf();
s16 SsVabTransBody();
extern u8 sDone[];

void TransferVabBody(id, body) s16 id; s32 body; {
    if (SsVabTransBody(body, id) == -1) {
        printf("Failed. vab=%d\n", -1);
    }
    SsVabTransCompleted(1);
    printf(&sDone);
}

s16 SsVabOpenHead();
extern s32 gVab2SpuAddress;
extern s32 gVab3SpuAddress;

void LoadCommonVabs(void) {
    if (SsVabOpenHead(0x80130000, 2, gVab2SpuAddress) == -1) {
        printf("Common VAB open failed.\n");
    }
    ((s32 (*)()) TransferVabBody)(2, 0x80150000);
    if (SsVabOpenHead(0x80138000, 3, gVab3SpuAddress) == -1) {
        printf("SysVoice VAB open failed.\n");
    }
    ((s32 (*)()) TransferVabBody)(3, 0x8017AAA0);
}

void LoadHumanVh();
void LoadHumanVb();
extern u8 gWorkBuffer[];
extern u8 gLoadBuffer[];
extern u8 gCharacters[];
extern u8 gCharacter2;

void LoadVoiceVabs(void) {
    s8 *head;
    u8 *c = &gCharacters;
    u8 *buf;

    head = GetVabHeadBuffer(4);
    LoadHumanVh(*c, head);
    OpenVabHead(4, head);
    buf = gWorkBuffer;
    LoadHumanVb(*c, buf);
    TransferVabBody(4, buf);
    head = GetVabHeadBuffer(5);
    LoadHumanVh(gCharacter2, head);
    OpenVabHead(5, head);
    buf = gLoadBuffer;
    LoadHumanVb(gCharacter2, buf);
    TransferVabBody(5, buf);
}

s8 * GetVabHeadBuffer();
void OpenVabHead();
void CloseVab();
void ReadVabHeadFile();
void ReadVabBodyFile();
extern u8 gWorkBuffer[];

void LoadEndingVab(void) {
    s8 *head;
    u8 *buf;

    CloseVab(1);
    head = GetVabHeadBuffer(1);
    ReadVabHeadFile(1, head);
    OpenVabHead(1, head);
    buf = gWorkBuffer;
    ReadVabBodyFile(1, buf);
    TransferVabBody(1, buf);
}

extern s32 gVabSpuAddresses[];

void loadVabHead(id) s16 id; {
    s16 vab;
    s32 head;

    head = ((s32 (*)()) GetVabHeadBuffer)(id);
    printf("SsVabOpenHead...");
    vab = SsVabOpenHead(head, id, gVabSpuAddresses[id]);
    if (vab < 0) {
        printf("Failed.\n", vab);
        return;
    }
    printf("Done. vab=%d\n", vab);
}

extern u8 gLoadBuffer[];

void loadVabBody(vab) s16 vab; {
    u8 *body;
    s16 r;

    switch (vab) {
    case 0:
        body = gWorkBuffer;
        break;
    case 1:
        body = gWorkBuffer;
        break;
    case 2:
        body = gWorkBuffer;
        break;
    case 3:
        body = gWorkBuffer;
        break;
    case 4:
        body = gWorkBuffer;
        break;
    case 5:
        body = gLoadBuffer;
        break;
    default:
        printf("psxsnd.c:loadVabBody Undefined vh_id.\n");
        break;
    }
    printf("SsVabTransBody...");
    r = SsVabTransBody(body, vab);
    if (r == -1) {
        printf("Failed. vab=%d\n", r);
    } else {
        printf("Done. vab=%d\n", r);
    }
    printf("SsVabTransCompleted...");
    SsVabTransCompleted(1);
    printf(sDone);
}

s32 SsVabClose();

void CloseVab(id) s16 id; {
    SsVabClose(id);
}

s32 SsVabClose();

void CloseEndingVab(void) {
    SsVabClose(1);
}

void CloseFightVabs(void) {
    SsVabClose(2);
    SsVabClose(3);
    SsVabClose(4);
    SsVabClose(5);
}

void CloseAllVabs(void) {
    SsVabClose(0);
    SsVabClose(1);
    SsVabClose(2);
    SsVabClose(3);
    SsVabClose(4);
    SsVabClose(5);
}

s32 SsEnd();
s32 SsQuit();

void QuitSound(void) {
    printf("Program Quit.\n");
    SsEnd();
    SsQuit();
}

s32 ClearVoiceSequences();
s32 func_8008F9DC();

void StopAllSe(void) {
    ClearVoiceSequences();
    func_8008F9DC(0);
}

extern u16 gNextSeVoice;

s16 PickSeVoice(bank, side) s16 bank; s16 side; {
    s16 voice;

    switch (bank & 3) {
    case 0:
        voice = side;
        break;
    case 1:
        voice = side + 2;
        break;
    case 2:
        voice = (gNextSeVoice = (gNextSeVoice + 1) & 0xF) + 4;
        break;
    }
    return voice;
}

s32 RecordSe();
void PlaySystemSe();

void PlayRecordedSe(bank, se) s16 bank; s16 se; {
    RecordSe(bank, se, 0);
    PlaySystemSe(bank, se);
}

INCLUDE_RODATA("asm/nonmatchings/psxsnd", gCharacterSes);

INCLUDE_RODATA("asm/nonmatchings/psxsnd", gCommonSes);

INCLUDE_RODATA("asm/nonmatchings/psxsnd", gSystemSes);

void PlaySystemSe(a, b) s16 a; s16 b; {
    s32 r = 0;

    switch (a) {
    case 0:
        r = 0;
        break;
    case 1:
        r = 0;
        break;
    case 2:
        r = 0;
        break;
    case 3:
        r = 0;
        break;
    case 4:
        r = 0;
        break;
    case 5:
        r = 1;
        break;
    case 6:
        r = 0;
        break;
    }
    StartSe(a, b, r);
}

void StartSe();

void PlayFighterSe(bank, se, player) s16 bank; s16 se; s16 player; {
    s16 vab;

    if (bank == 6) {
        vab = 5;
        if (player == 0) {
            vab = 4;
        }
    } else {
        vab = bank;
    }
    RecordSe(vab, se, player);
    StartSe(vab, se, player);
}

typedef struct { u16 l, r; } Vol2;
typedef struct { u16 v; s16 w; u8 p[0x1030]; } Snd;
extern Snd gFighterScreenPos[];

void CalcSeVolume(Vol2 *o, u16 vol, s16 side) {
    s16 d;
    s32 unused[2];
    u32 n, t, r, l;
    s32 x;

    d = gFighterScreenPos[side].w;
    d -= 0x400;
    if (d < 0) {
        d = 0;
    }
    if (d > 0x800) {
        d = 0x800;
    }
    n = vol;
    n = n * (s16) (0x800 - d) >> 11;
    d = gFighterScreenPos[side].v;
    x = *(s16 *) &gFighterScreenPos[side].v;
    if (x < 0) {
        d = 0;
    } else if (x > 0x200) {
        d = 0x200;
    }
    t = n * d / 512;
    r = vol - n / 2 + t;
    l = 2 * vol - r;
    if (r > 0x7F) {
        r = 0x7F;
    }
    if (l > 0x7F) {
        l = 0x7F;
    }
    o->r = (u8) r;
    o->l = (u8) l;
}

extern const u8 gCharacterSes[][2];
extern const u8 gCommonSes[][2];
extern const u8 gSystemSes[][2];
extern u8 *gVoiceSes[];
extern u8 gStereoOption;

void StartSe(n, k, side) s16 n; s16 k; s16 side; {
    Vol2 v;
    const u8 *s;
    s16 vc;
    s16 f;
    s16 c, bank;
    s16 d;

    switch (n) {
    case 0:
        break;
    case 1:
        s = gCharacterSes[k];
        break;
    case 2:
        s = gCommonSes[k];
        break;
    case 3:
        s = gSystemSes[k];
        break;
    case 4:
        s = gVoiceSes[gCharacters[0]];
        s += k * 2;
        break;
    case 5:
        s = gVoiceSes[gCharacters[1]];
        s += k * 2;
        break;
    case 6:
        n = 5;
        if (side == 0) {
            n = 4;
        }
        s = gVoiceSes[gCharacters[side]];
        s += k * 2;
        break;
    }
    c = *s++;
    bank = c & 3;
    c = c >> 2 & 1;
    f = c;
    vc = PickSeVoice(bank, side);
    d = *s;
    if (c && gStereoOption) {
        CalcSeVolume(&v, d, side);
    } else {
        v.l = d;
        v.r = d;
    }
    func_8008F020(vc, n, k, 0, 60, 0, v.l, v.r);
    if (f && gStereoOption) {
        func_8008F524(vc, n, k, 60, (gFighterScreenPos[side].v & 0x1FF) >> 2);
    }
}

extern s32 gJoinSeTimer;

void StartJoinSe(void) {
    gJoinSeTimer = 1;
}

void UpdateJoinSe(void) {
    s16 ch;

    if (gJoinSeTimer == 1) {
        ch = PickSeVoice(2, 0);
        func_8008F020(ch, 2, 0x16, 0, 0x3E, 0, 100, 100);
    } else if (gJoinSeTimer == 8) {
        ch = PickSeVoice(2, 0);
        func_8008F020(ch, 2, 0x16, 0, 0x3F, 0, 100, 100);
    } else if (gJoinSeTimer > 8) {
        gJoinSeTimer = 0;
    }
    if (gJoinSeTimer != 0) {
        gJoinSeTimer++;
    }
}

s32 exit();

void LoadHumanData(void) {
    printf("Human data is not usable on CDROM.\n");
    exit(1);
}

s32 ReadCdFile();
extern s32 gVabHeadFiles;

void ReadVabHeadFile(id) s16 id; {
    ReadCdFile((s8 *) &gVabHeadFiles + (id * 0x30));
}

extern s32 gVabBodyFiles;

void ReadVabBodyFile(id) s16 id; {
    ReadCdFile((s8 *) &gVabBodyFiles + (id * 0x30));
}

void LoadHumanVh(void) {
    printf("Human VH is not usable on CDROM.\n");
    exit(1);
}

void LoadHumanVb(void) {
    printf("Human VB is not usable on CDROM.\n");
    exit(1);
}

void LoadMotionData(void) {
    printf("Motion data is not usable on CDROM.\n");
    exit(1);
}

s32 ReadCdFile();
extern s32 gStageFiles;

void LoadStageArchive(s32 stage) {
    ReadCdFile((s8 *) &gStageFiles + (stage * 0x18));
}

extern s32 gAlphabetFile;

void LoadAlphabetModels(s32 dst) {
    ReadCdFile(&gAlphabetFile, dst);
}

extern s32 gBigFaceFile;

void LoadBigFaces(s32 dst) {
    ReadCdFile(&gBigFaceFile, dst);
}

typedef struct { s32 length; u8 *org; s32 a[3]; } Ot;
extern Ot gOts[];
extern u8 gOtBuffers[][0x1000], gDebugFontTim[];
extern RECT gInitScreenRect;

void InitGraphics(void) {
    RECT r = gInitScreenRect;
    s32 i;

    SetGraphDebug(0);
    GsInitGraph(0x200, 0xF0, 0, 1, 0);
    func_80083414(&r);
    GsDefDispBuff(0, 0, 0, 0xF0);
    for (i = 0; i < 2; i++) {
        gOts[i].length = 10;
        gOts[i].org = gOtBuffers[i];
    }
    func_80081700();
    GsSetProjection(0x3BB);
    func_80081EF0(1000);
    func_800810C4(10000);
    LoadDebugFont(0x3C0, 0x1C0, 0x3C0, 0x1D0, gDebugFontTim);
    func_80044D94();
    InitCommonMotions();
    InitDebugText();
}

void BeginDebugText();

void BeginDebugFrame(void) {
    BeginDebugText();
}

void LoadDebugFont(x, y, cx, cy, p) s16 x; s16 y; s16 cx; s16 cy; u32 *p; {
    RECT r;

    r.x = x;
    r.y = y;
    p += 2;
    r.w = ((u16 *) p)[4];
    r.h = ((u16 *) p)[5];
    LoadImage(&r, p + 3);
    p += *p >> 2;
    r.x = cx;
    r.y = cy;
    r.w = ((u16 *) p)[4];
    r.h = ((u16 *) p)[5];
    LoadImage(&r, p + 3);
}

void MakeBlackOpaque(u16 *tim) {
    s32 i = (((u32 *) tim)[2] >> 1) - 1;

    tim += 4;
    for (; i > 5; i--) {
        if (tim[i] == 0) {
            tim[i] = 0x421;
        }
    }
}

typedef struct { s16 m[3][3]; } Mat;
extern u16 gSinTable[];

/* rotation matrix from three angles */
Mat *MakeRotMatrix(u16 *r, Mat *m) {
    s16 *sn = (s16 *) gSinTable;
    s32 sx = sn[r[0] & 0xFFF];
    s32 cx = ((s16 *) &gSinTable[0x400])[r[0] & 0xFFF];
    s32 sy = sn[r[1] & 0xFFF];
    s32 cy = ((s16 *) &gSinTable[0x400])[r[1] & 0xFFF];
    s32 sz = sn[r[2] & 0xFFF];
    s32 cz = ((s16 *) &gSinTable[0x400])[r[2] & 0xFFF];

    m->m[0][0] = cy * cz / 4096;
    m->m[0][1] = cy * sz / 4096;
    m->m[0][2] = -sy;
    m->m[1][0] = sx * sy / 4096 * cz / 4096 - cx * sz / 4096;
    m->m[1][1] = sx * sy / 4096 * sz / 4096 + cx * cz / 4096;
    m->m[1][2] = sx * cy / 4096;
    m->m[2][0] = cx * sy / 4096 * cz / 4096 + sx * sz / 4096;
    m->m[2][1] = cx * sy / 4096 * sz / 4096 - sx * cz / 4096;
    m->m[2][2] = cx * cy / 4096;
    return m;
}

typedef struct { s32 tag; u8 r, g, b, code; s16 a[7]; s16 clut; s32 rest[4]; } Poly40;
extern Poly40 gDebugTextPolys[];
extern s16 gDebugTextX, gDebugTextY;

void InitDebugText(void) {
    s32 i;

    gDebugTextX = 0;
    gDebugTextY = 0;
    for (i = 0; i < 800; i++) {
        SetPolyFT4(&gDebugTextPolys[i]);
        gDebugTextPolys[i].clut = 0x1F;
        gDebugTextPolys[i].r = 0x80;
        gDebugTextPolys[i].g = 0x80;
        gDebugTextPolys[i].b = 0x80;
    }
}

extern s16 gDebugTextX;
extern s16 gDebugTextY;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } PolyFt4;
extern PolyFt4 *gDebugTextPoly;
extern s32 gDebugTextBuffer;
extern Poly40 gDebugTextPolys[];

void BeginDebugText(void) {
    gDebugTextX = 12;
    gDebugTextY = 16;
    gDebugTextBuffer = (gDebugTextBuffer + 1) & 1;
    gDebugTextPoly = (s8 *) &gDebugTextPolys + gDebugTextBuffer * 0x3E80;
}

typedef struct { u32 addr : 24, len : 8; } Tag;
extern u16 gScreenY;
extern u16 gDebugTextClut;
extern u32 **gOt;

void PutDebugChar(u32 c) {
    s16 x, y, u, v;

    if ((u8) c != '\n') {
        c -= 0x20;
        c &= 0xFF;
        if (c != 0) {
            u = (c & 0xF) * 8;
            v = (c >> 4) * 8 + 0xD0;
            y = gDebugTextY + gScreenY;
            gDebugTextPoly->x0 = gDebugTextX;
            gDebugTextPoly->y0 = y;
            gDebugTextPoly->x1 = gDebugTextX + 12;
            gDebugTextPoly->y1 = y;
            gDebugTextPoly->x2 = gDebugTextX;
            gDebugTextPoly->y2 = y + 8;
            gDebugTextPoly->x3 = gDebugTextX + 12;
            gDebugTextPoly->y3 = y + 8;
            gDebugTextPoly->u0 = u;
            gDebugTextPoly->v0 = v;
            gDebugTextPoly->u1 = u + 7;
            gDebugTextPoly->v1 = v;
            gDebugTextPoly->u2 = u;
            gDebugTextPoly->v2 = v + 7;
            gDebugTextPoly->u3 = u + 7;
            gDebugTextPoly->v3 = v + 7;
            gDebugTextPoly->clut = gDebugTextClut;
            ((Tag *) gDebugTextPoly)->addr = ((Tag *) gOt[1])->addr;
            ((Tag *) gOt[1])->addr = gDebugTextPoly;
            gDebugTextPoly++;
        }
        gDebugTextX += 12;
        if (gDebugTextX < 0x200) {
            return;
        }
    }
    gDebugTextX = 12;
    gDebugTextY += 8;
    if (gDebugTextY >= 0xF0) {
        gDebugTextY = 0x10;
    }
}

void DebugPrintf(char *fmt, ...) {
}

typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
extern u16 gSinTable[];

void MakeCameraMatrix(s32 *cam, Matrix *m) {
    Matrix r;
    s32 a;
    s16 s, c;

    a = -cam[2] & 0xFFF;
    s = ((s16 *) &gSinTable)[a];
    c = *((s16 *) &gSinTable + 0x400 + a);
    r.m[0][2] = 0;
    r.m[1][2] = 0;
    r.m[2][0] = 0;
    r.m[2][1] = 0;
    r.m[2][2] = 0x1000;
    r.m[0][0] = c;
    r.m[0][1] = -s;
    r.m[1][0] = s;
    r.m[1][1] = c;
    a = -cam[1] & 0xFFF;
    s = ((s16 *) &gSinTable)[a];
    c = *((s16 *) &gSinTable + 0x400 + a);
    m->m[0][1] = 0;
    m->m[1][0] = 0;
    m->m[1][1] = 0x1000;
    m->m[1][2] = 0;
    m->m[2][1] = 0;
    m->m[0][0] = c;
    m->m[0][2] = -s;
    m->m[2][0] = s;
    m->m[2][2] = c;
    MulMatrix(m, &r);
    a = -cam[0] & 0xFFF;
    s = ((s16 *) &gSinTable)[a];
    c = *((s16 *) &gSinTable + 0x400 + a);
    r.m[0][0] = 0x1000;
    r.m[0][1] = 0;
    r.m[0][2] = 0;
    r.m[1][0] = 0;
    r.m[2][0] = 0;
    r.m[1][1] = c;
    r.m[1][2] = s;
    r.m[2][1] = -s;
    r.m[2][2] = c;
    MulMatrix2(&r, m);
    m->m[1][0] = m->m[1][0] * 0xA00 / 4096;
    m->m[1][1] = m->m[1][1] * 0xA00 / 4096;
    m->m[1][2] = m->m[1][2] * 0xA00 / 4096;
    m->t[0] = m->t[1] = m->t[2] = 0;
    gte_apply_matrixl(m, -cam[5], -cam[6], -cam[7], &m->t[0], &m->t[1], &m->t[2]);
}

extern s16 Atan2();

void LookAtToCamera(s32 *p, s32 *out) {
    s16 dx = p[3] - p[0];
    s16 dz = p[5] - p[2];
    s16 dy = p[4] - p[1];

    out[0] = Atan2(IntSqrt(dx * dx + dz * dz), dy);
    out[1] = Atan2(dx, dz) - 0x400;
    out[2] = p[6];
    out[5] = p[0];
    out[6] = p[1];
    out[7] = p[2];
}

typedef struct { s32 a[9]; } Nine;
extern Nine gCamera;
extern u16 gSinTable[], gCosTable[], gCameraPitchSin, gCameraPitchCos;
extern s32 GsWSMATRIX;

void SetCameraFixed(Nine *p) {
    s32 unused[2];
    s32 i;

    gCamera = *p;
    gCamera.a[0] /= 65536;
    gCamera.a[1] /= 65536;
    gCamera.a[2] /= 65536;
    i = gCamera.a[0] & 0xFFF;
    gCameraPitchSin = gSinTable[i];
    gCameraPitchCos = gCosTable[i];
    MakeCameraMatrix(&gCamera, &GsWSMATRIX);
}

typedef struct { s32 v[9]; } Ang;
extern u16 gCosTable[];
extern u16 gCameraPitchSin;
extern u16 gCameraPitchCos;

void SetCamera(Ang *a) {
    s32 unused[2];

    (*(Ang *) &gCamera) = *a;
    gCameraPitchSin = gSinTable[a->v[0] & 0xFFF];
    gCameraPitchCos = gCosTable[a->v[0] & 0xFFF];
    MakeCameraMatrix(a, &GsWSMATRIX);
}

typedef struct { s32 x, y, z, pad; } Vec;
extern Vec gCameraX;
extern u16 gCameraPitchSin;
extern u16 gCameraPitchCos;

void SetCameraLookAt(s32 *v) {
    s16 dx = v[3] - v[0];
    s16 dz = v[5] - v[2];
    s16 dy = v[4] - v[1];
    s32 sum = dx * dx + dz * dz;
    s32 len = IntSqrt(sum + dy * dy);
    s32 flat = IntSqrt(sum);
    Vec *rot = (Vec *) &gCamera;

    (*(s16 *) &gCameraPitchSin) = (dy << 12) / len;
    (*(s16 *) &gCameraPitchCos) = (flat << 12) / len;
    rot->x = Atan2(flat, dy);
    (*(Vec *) &gCamera).y = Atan2(dx, dz) - 0x400;
    (*(Vec *) &gCamera).z = v[6];
    gCameraX.x = v[0];
    gCameraX.y = v[1];
    gCameraX.z = v[2];
    v[7] = 0;
    SetCamera(rot);
}

extern u16 gCameraPitchCos;
extern u16 gCameraPitchSin;

void GetCameraPitch(u16 *outSin, u16 *outCos) {
    *outSin = gCameraPitchSin;
    *outCos = gCameraPitchCos;
}

extern s16 gScreenSides[];
extern s16 gScreenSide2;

void UpdateScreenSides(Fighter *a, Fighter *b) {
    s32 unused[2];
    s16 r1 = Atan2(a->rootX - gCameraX.x, a->rootZ - gCameraX.z);
    s16 r2 = Atan2(b->rootX - gCameraX.x, b->rootZ - gCameraX.z);
    s16 *side = (s16 *) gScreenSides;
    s32 d = r2 - r1;

    if (!(d & 0x800)) {
        *side = (d & 0xFFF) >= 0;
    } else {
        *side = 0;
    }
    gScreenSide2 = gScreenSides[0] == 0;
}

extern s16 gScreenSides[];

s16 GetScreenSide(side) s16 side; {
    return ((s16 *) gScreenSides)[side];
}

extern Nine gFightCamera;
extern s16 gCameraPitches, gCameraPitchIndex, gCameraGoalAngle, gFightersAngle, gCameraStillTime, gCameraHold, gCameraRelease, gDebugView;
extern s32 gCameraAngle, gCameraAngleSpeed, gCameraYaw, gCameraPitch, gDebugViewHeight;

void InitFightCamera(s32 *a, s32 *b) {
    gFightCamera.a[5] = (a[2] + b[2]) / 2;
    gFightCamera.a[6] = -0x4EB;
    gCameraPitchIndex = 0;
    gCameraGoalAngle = 0;
    gCameraAngle = 0;
    gCameraAngleSpeed = 0;
    gFightersAngle = 0;
    gCameraYaw = 0;
    gCameraPitch = gCameraPitches << 16;
    gFightCamera.a[7] = (a[4] + b[4]) / 2 - 0x1D4F;
    gFightCamera.a[0] = gCameraPitch / 65536;
    gFightCamera.a[1] = 0;
    gFightCamera.a[2] = 0;
    gFightCamera.a[8] = 0;
    SetCamera(&gFightCamera);
    gCameraStillTime = 25;
    gCameraHold = 0;
    gCameraRelease = 0;
    gDebugView = 0;
    gDebugViewHeight = -0x2260;
}

typedef struct { u8 p0[4]; s16 rotY; u8 p6[2]; s32 posX, posY, posZ; u8 p14[0x18]; struct { u8 p[12]; s32 fC; } *motion; u8 p30[0x2A8]; s32 rootX, rootY, rootZ; u8 p2E4[0x3B4]; s32 headY; } Man;
typedef struct { s32 x, y, z; } Pt;
extern Pt gCameraTargets[];

void UpdateCameraTargets(Man *a, Man *b) {
    s16 i;
    Man *p;

    for (i = 0, p = a; i < 2; i++) {
        if (p->motion->fC & 0x1000000) {
            gCameraTargets[i].x = p->rootX;
            gCameraTargets[i].y = p->headY - 290;
            gCameraTargets[i].z = p->rootZ;
        } else {
            gCameraTargets[i].x = p->posX;
            gCameraTargets[i].y = p->headY - 290;
            gCameraTargets[i].z = p->posZ;
        }
        p = b;
    }
}

typedef struct { s16 x, y, z, pad; } Sv;
typedef struct Man_4E94 Man_4E94;
extern s16 gFightersAngle;
extern s16 gCameraStillTime;
extern s16 gCameraHold;
extern s16 gCameraRelease;
extern s16 gCameraGoalAngle;
extern s32 gCameraAngle;
extern s32 gCameraAngleSpeed;
extern s32 D_800D5EA4;

s32 UpdateCameraAngle(a, b, reset) Man_4E94 *a; Man_4E94 *b; s16 reset; {
    s32 unused[8];
    s32 x, y, z;
    Sv v, p, q;
    s16 snap = 0;
    s32 ret = 0;
    s16 ang, ang2;
    s32 d, e, f, k, dir, n, acc, goal, sg, cur2, cur, m;

    UpdateCameraTargets(a, b);
    x = (((s32 *) &gCameraTargets)[0] + ((s32 *) &gCameraTargets)[3]) / 2;
    y = (((s32 *) &gCameraTargets)[1] + ((s32 *) &gCameraTargets)[4]) / 2;
    z = (((s32 *) &gCameraTargets)[2] + ((s32 *) &gCameraTargets)[5]) / 2;
    SetObjectPosition(x, y, z);
    v.x = ((s32 *) &gCameraTargets)[0] - x;
    v.y = ((s32 *) &gCameraTargets)[1] - y;
    v.z = ((s32 *) &gCameraTargets)[2] - z;
    ProjectPoint(&v, &p);
    v.x = ((s32 *) &gCameraTargets)[3] - x;
    v.y = ((s32 *) &gCameraTargets)[4] - y;
    v.z = ((s32 *) &gCameraTargets)[5] - z;
    ProjectPoint(&v, &q);
    if (p.x < q.x) {
        ang = Atan2(((s32 *) &gCameraTargets)[3] - ((s32 *) &gCameraTargets)[0], ((s32 *) &gCameraTargets)[5] - ((s32 *) &gCameraTargets)[2]);
    } else {
        ang = Atan2(((s32 *) &gCameraTargets)[0] - ((s32 *) &gCameraTargets)[3], ((s32 *) &gCameraTargets)[2] - ((s32 *) &gCameraTargets)[5]);
    }
    e = (gFightersAngle - ang) & 0xFFF;
    e = e < 0x800 ? e : 0x1000 - e;
    if (e >= 0x17) {
        gCameraStillTime = 0;
    } else if (gCameraStillTime < 0x19) {
        gCameraStillTime++;
        if (gCameraStillTime == 0x19) {
            snap = 1;
        }
    }
    gFightersAngle = ang;
    if (gCameraHold != 0) {
        gCameraStillTime = 0;
    }
    if (gCameraRelease != 0 && gCameraHold != 0) {
        gCameraHold = 0;
        gCameraRelease = 0;
        gCameraStillTime = 0x19;
        snap = 1;
    }
    if (gCameraStillTime >= 0x19) {
        s32 e, k;
        gCameraStillTime = 0x19;
        e = (ang - gCameraGoalAngle) & 0xFFF;
        if ((e < 0x800 ? e : 0x1000 - e) >= 0xAB) {
            k = e < 0x800 ? e - 0xAA : 0xF56 - e;
            if (e != 0) {
                if (e & 0x800) {
                    k = -k;
                }
            } else {
                k = 0;
            }
            gCameraGoalAngle += k;
        }
    }
    d = (gCameraGoalAngle - gCameraAngle / 0x10000) & 0xFFF;
    acc = (!(d & 0x800) ? d : d | -0x1000) * 0x180;
    if (d != 0) {
        dir = !(d & 0x800) ? 1 : -1;
    } else {
        dir = 0;
    }
    if (gCameraAngleSpeed != 0 ? (gCameraAngleSpeed < 0 ? dir == -1 : dir == 1) : dir == 0) {
        m = gCameraAngleSpeed == 0 ? 0 : (-gCameraAngleSpeed < 0 ? -0x2800 : 0x2800);
        if (m != 0) {
            s32 n = (m + gCameraAngleSpeed) / -m;
            s32 cur = m + gCameraAngleSpeed;
            s32 last;
            s32 goal, sg, nxt;
            last = cur + n * m;
            goal = (cur + last - m) * n / 2 + last;
            sg = gCameraAngle / 0x10000 - gCameraGoalAngle != 0 ? (!((gCameraAngle / 0x10000 - gCameraGoalAngle) & 0x800) ? 1 : -1) : 0;
            nxt = goal + gCameraAngle;
            if (sg != (nxt / 0x10000 != gCameraGoalAngle ? (!((nxt / 0x10000 - gCameraGoalAngle) & 0x800) ? 1 : -1) : 0)) {
                acc = m;
            }
        }
    }
    gCameraAngleSpeed = acc + gCameraAngleSpeed * 115 / 128;
ang2 = gCameraAngleSpeed / 0x10000; k = ang2 < 0 ? -ang2 : ang2;
    if (k >= (d < 0x800 ? d : 0x1000 - d)) {
        gCameraAngle = gCameraGoalAngle << 16;
    } else {
        gCameraAngle += gCameraAngleSpeed;
    }
    if (snap) {
        s32 e = (gCameraGoalAngle - D_800D5EA4) & 0xFFF;
        if ((e < 0x800 ? e : 0x1000 - e) >= 0x2AB) {
            ret = 1;
            gCameraAngle = gCameraGoalAngle << 16;
        }
    }
    if (reset) {
        gFightersAngle = ang;
        gCameraGoalAngle = ang;
        gCameraAngle = ang << 16;
    }
    return ret;
}
