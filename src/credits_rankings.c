#include "common.h"
#include "fighter.h"

typedef struct { s32 time; u16 character, rounds; u8 name[4]; } Rank_D494;
extern Rank_D494 gTimeRanking[];
typedef struct { u16 a, b, c; } Tri;
typedef struct { Tri t[17]; } Row;
typedef struct { u32 tag; u8 r, g, b, code; s16 x, y; u8 u, v; u16 clut; s16 w, h; } Sprt;
extern Row gVersusRecords[];
extern Tri gVersusTotals[];
extern u8 gVersusLastCharacter[];

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gGlyphNumbers);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gLetterWheel);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gRudeInitials);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", D_8001B32C);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gInitialsGlyphs);

typedef struct { u16 x, y, w, h; } URect;

typedef struct { s16 vx, vy, vz, pad; } EntSv;
typedef struct { s16 m[3][3]; s32 t[3]; } EntMtx;
typedef struct { s32 flag; EntMtx m, w; s32 p44[3]; } EntCrd;
typedef struct { s32 v; EntCrd *c; s32 w[7]; } EntMdl;
typedef struct { s16 pal; u8 *s; } EntCredit;
typedef struct { u8 c[3]; } Name3;
extern Name3 gInitials;
extern s32 gInitialsCount;
extern s32 gNameEntryTimer;
extern s32 gLetterWheelPos;
extern s32 gLetterWheelSpeed;
extern u8 gSelectedLetter;
extern u8 gCreditsSkipped;
extern s32 gLetterWheelAngle;
extern s32 gCreditsTextureSet;
extern s32 gFadeLevel;
extern s32 gModeTimer;
extern s16 gModeStep;
extern u16 gDemoMode;
extern s32 gStepTimer;
extern u16 gPadHeld[];
extern u16 gPadPressed;
extern u8 gLetterWheel[];
extern s16 gGameMode;
extern s8 gEndingCharacter;
extern s32 gTotalPlays;
extern EntCredit gCreditLines[];
extern u8 *GetFighterModelBuffer();
extern u16 GetClearSide();
extern u16 GetClearCharacter();
extern s32 DrawLetterWheel();
extern s32 DrawFlyingLetter();

void UpdateEndingMode(void) {
    EntMdl models[45];
    EntCrd coords[45];
    EntSv rots[225];
    EntMtx mtx;
    u8 *dst = GetFighterModelBuffer(0);
    u8 *src = GetFighterModelBuffer(1);
    u8 ch;
    s32 i;

    switch (gModeStep) {
    case 0:
        ((u8 *) &gInitials)[0] = 0x20;
        ((u8 *) &gInitials)[1] = 0x20;
        ((u8 *) &gInitials)[2] = 0x20;
        ((u8 *) &gInitials)[3] = 0;
        gInitialsCount = 0;
        gNameEntryTimer = 0x708;
        gLetterWheelPos = 0xD0;
        gSelectedLetter = 0x41;
        gLetterWheelSpeed = 0;
        gFadeLevel = 0x20;
        gModeTimer = 0;
        gModeStep = 9;
        gDemoMode = 0;
        gStepTimer = 0;
        break;
    case 1: {
        s16 r = GetClearSide();
        u16 btn = gPadHeld[r];
        s16 pad = r;

        i = 0;

        if (btn & 0x4000) {
            i--;
        }
        if (btn & 0x1000) {
            i++;
        }
        if (btn & 0x8000) {
            i--;
        }
        if (btn & 0x2000) {
            i++;
        }
        if ((btn & 0xC000) == 0xC000) {
            i -= 2;
        }
        if ((btn & 0x3000) == 0x3000) {
            i += 2;
        }
        if (i == 0) {
            if (gLetterWheelPos & 0xF) {
                if (gLetterWheelSpeed > 1) {
                    gLetterWheelSpeed = gLetterWheelSpeed / 2;
                }
                if (gLetterWheelSpeed < -1) {
                    gLetterWheelSpeed = gLetterWheelSpeed / 2;
                }
            } else {
                gLetterWheelSpeed = 0;
            }
        } else {
            gLetterWheelSpeed = i;
        }
        gLetterWheelPos += gLetterWheelSpeed;
        if (gInitialsCount < 3) {
            if (gLetterWheelPos < 0) {
                gLetterWheelPos = 0x28F;
            }
            if (gLetterWheelPos >= 0x290) {
                gLetterWheelPos = 0;
            }
        } else {
            if (gLetterWheelPos < 0x270) {
                gLetterWheelPos = 0x270;
            }
            if (gLetterWheelPos > 0x280) {
                gLetterWheelPos = 0x280;
            }
        }
        gLetterWheelAngle = (0xBE8 - ((u32) ((gLetterWheelPos << 20) / 41 / 16 + 0x80) >> 8)) & 0xFFF;
        ch = gLetterWheel[(gLetterWheelPos + 8) / 16];
        if (ch != gSelectedLetter) {
            PlaySystemSe(2, 0x17);
            gSelectedLetter = ch;
        }
        if ((&gPadPressed)[pad] & 0xF0) {
            PlaySystemSe(1, 0);
            switch (ch) {
            case 0:
                for (i = gInitialsCount; i < 3; i++) {
                    ((u8 *) &gInitials)[i] = 0x20;
                }
                CensorInitials();
                gStepTimer = 0;
                gModeStep = 3;
                break;
            case 0x1D:
                ((u8 *) &gInitials)[gInitialsCount] = 0x20;
                gInitialsCount--;
                if (gInitialsCount < 0) {
                    gInitialsCount = 0;
                }
                break;
            default:
                ((u8 *) &gInitials)[gInitialsCount] = ch;
                gStepTimer = 0;
                gModeStep++;
                break;
            }
        }
        gNameEntryTimer--;
        if (gNameEntryTimer < 0 && gModeStep != 3) {
            for (i = gInitialsCount; i < 3; i++) {
                ((u8 *) &gInitials)[i] = 0x20;
            }
            gInitialsCount = 3;
            gNameEntryTimer = 0;
            CensorInitials();
            gStepTimer = 0;
            gModeStep = 3;
        }
        break;
    }
    case 2:
        ch = ((u8 *) &gInitials)[gInitialsCount];
        gStepTimer++;
        if (gStepTimer > 8) {
            if (ch == 0) {
                gModeStep++;
            } else {
                gInitialsCount++;
                if (gInitialsCount >= 3) {
                    gInitialsCount = 3;
                    gLetterWheelPos = 0x280;
                    gSelectedLetter = 0x28;
                }
                gModeStep--;
            }
        }
        break;
    case 3:
        gStepTimer++;
        if (gStepTimer > 0x20) {
            AddTimeRanking((u8 *) &gInitials);
            gModeStep++;
        }
        break;
    case 4:
        StopBgm();
        CloseEndingVab();
        gFadeLevel = 0;
        AutoSave();
        gGameMode = 3;
        gModeStep = 0;
        break;
    case 5:
        gStepTimer = 0;
        gFadeLevel++;
        if (gFadeLevel >= 0x9F) {
            gCreditsSkipped = 0;
            PlayCreditsBgm();
            gModeStep++;
        }
        break;
    case 6:
        gStepTimer++;
        if (gStepTimer > 0xE00) {
            gFadeLevel = 0x9F;
            gModeStep++;
        }
        if ((&gPadPressed)[(s16) GetClearSide()] & 0x800) {
            gCreditsSkipped = 1;
            gFadeLevel = 0x9F;
            FadeOutBgm(0x78);
            gModeStep++;
        }
        break;
    case 7:
        gFadeLevel--;
        if (gFadeLevel <= 0) {
            gStepTimer = 0;
            if (IsTimeRanked() == 0) {
                gModeStep = 4;
            } else {
                if (gCreditsSkipped == 1) {
                    PlayNameEntryBgm();
                }
                gModeStep = 1;
            }
        }
        break;
    case 8:
        OpenEndingMovie((u8) gEndingCharacter);
        gModeStep = 5;
        break;
    case 9:
        gStepTimer++;
        if (gStepTimer > 3) {
            LoadEndingVab();
            func_80081700();
            GsSetProjection(1000);
            if (gCreditsTextureSet < 0) {
                i = (u32) (((s32 (*)()) GetClearCharacter)() + gTotalPlays) % 3;
                gCreditsTextureSet = i;
            } else {
                gCreditsTextureSet = (gCreditsTextureSet + 1) % 3;
                i = gCreditsTextureSet;
            }
            LoadTextureSet(i + 5);
            LoadAlphabetModels(src);
            DecompressNlz(src, dst);
            GsMapModelingData(dst + 4);
            InitPacketBuffers();
            if ((u8) gEndingCharacter < 8) {
                gModeStep = 8;
            } else {
                gModeStep = 5;
            }
        }
        break;
    }
    switch (gModeStep) {
    case 1:
    case 2:
    case 3: {
        EntMdl *m;
        EntCrd *c;
        EntSv *r;
        s32 n;

        if (!(gNameEntryTimer & 0x10) && gInitialsCount < 3) {
            DrawNameEntryCursor();
        }
        DrawNameEntryFrame();
        DrawNameEntryCountdown();
        DrawBackdrop(3, 0x80);
        SetNameEntryView(&mtx);
        ResetModelPackets(dst);
        r = rots;
        c = coords;
        m = models;
        n = DrawLetterWheel(m, c, r, gLetterWheelAngle, ch, dst);
        r += n;
        c += n;
        m += n;
        if (gModeStep == 2) {
            n = DrawFlyingLetter(m, c, r, ((u8 *) &gInitials)[gInitialsCount], gStepTimer << 9, dst);
            r += n;
            c += n;
            m += n;
        }
        DrawEnteredLetters(m, c, r, dst);
        DrawTotalTimeRank(0x104, 0x82);
        break;
    }
    case 5:
    case 6:
    case 7: {
        s16 top, y;

        if (gModeStep == 5 || gModeStep == 7) {
            DrawBlackFade(gFadeLevel < 0x20 ? 0 : gFadeLevel - 0x20, 1);
        }
        DrawCreditsMask();
        if (gStepTimer < 0xDE0) {
            top = gStepTimer / 32 * 2;
            for (i = top; i < top + 0x20; i += 2) {
                DrawCreditLine(0, (i - top) / 2 * 16 - gStepTimer % 32 / 2, gCreditLines[i].pal, gCreditLines[i].s);
                DrawCreditLine(1, (i - top) / 2 * 16 - gStepTimer % 32 / 2, gCreditLines[i + 1].pal, gCreditLines[i + 1].s);
            }
        }
        if (gStepTimer > 0xC00) {
            y = (gStepTimer - 0xC00) / 2;
            if (y >= 0x88) {
                y = 0x87;
            }
            DrawCreditsLogo(0x30, 0xF0 - y);
        }
        DrawCreditsBackdrop(gStepTimer >> 2);
        break;
    }
    default:
        DrawBlackFade(0, 0);
        break;
    }
}

typedef struct { s32 v; } S32;
typedef struct { s32 score; u16 who, pad; s32 c; } Rank;
extern S32 gCharacterUse[];
extern Rank gStreakRanking[];
extern Name3 gRudeInitials[], gInitials, *gCleanInitials[];

u16 GetClearCharacter();

void CensorInitials(void) {
    s16 r = GetClearCharacter();
    s32 i;

    for (i = 0; gRudeInitials[i].c[0] != '0'; i++) {
        if (gInitials.c[0] == gRudeInitials[i].c[0] && gInitials.c[1] == gRudeInitials[i].c[1] && gInitials.c[2] == gRudeInitials[i].c[2]) {
            gInitials = *gCleanInitials[r % 17];
            break;
        }
    }
}

s32 GsSetRefView2();

/* PsyQ GsRVIEW2 */
typedef struct { s32 vpx, vpy, vpz, vrx, vry, vrz, rz; void *super; } GsRVIEW2;

void SetNameEntryView(GsRVIEW2 *view) {
    view->vpx = 0;
    view->vpy = 0;
    view->vpz = 0x2EE0;
    view->vrx = 0;
    view->vry = 0;
    view->vrz = 0;
    view->rz = 0;
    view->super = 0;
    GsSetRefView2();
}

typedef struct { s32 f0; u32 *ot; } Draw;
typedef struct { s16 vx, vy, vz, pad; } SV;
typedef struct { s32 attribute; void *coord2; u8 p8[0x1C]; } Pa;
typedef struct { s32 flag; s16 m[10]; s32 t[3]; u8 w[0x2C]; } Qa;
extern Draw *gOt;
extern s16 gSinTable[];
extern u8 gLetterWheel[];
extern s32 gGlyphNumbers[];
extern s32 GsWSMATRIX[];
extern s16 gModeStep;
extern s32 gSelectedLetterX;
extern s32 gSelectedLetterY;
extern s32 gSelectedLetterZ;

s32 DrawLetterWheel(p, q, r, base, sel, m) Pa *p; Qa *q; SV *r; s32 base; u8 sel; s32 m; {
    s32 i, n, col;
    s32 ang;
    u16 h;

    for (i = 0; i < 41; r++, q++, p++, i++) {
        n = gGlyphNumbers[gLetterWheel[i]];
        if (n < 0) {
            continue;
        }
        p->coord2 = q;
        ang = (base + ((i - 20) * 25575 + 128) / 256) & 0xFFF;
        InitCoordinate(0, q);
        q->t[2] = gSinTable[ang] * 5 / 8;
        if (q->t[2] <= 0) {
            continue;
        }
        q->t[1] = -gSinTable[ang + 0x400] * 5 / 8;
        q->t[0] = q->t[1] / 2 + 0x110;
        q->flag = 0;
        LinkModel(m + 12, p, n);
        h = ang;
        h -= 0x400;
        r->vx = h & 0xFFF;
        r->vy = -r->vx;
        r->vz = 0;
        q->flag = 0;
        MakeRotMatrix(r, q->m);
        q->flag = 0;
        GetScreenMatrix(q, q->w, GsWSMATRIX);
        SetRotTransMatrix(q->w);
        if (gLetterWheel[i] == sel && gModeStep != 3) {
            col = 0xFF;
            gSelectedLetterX = q->t[0];
            gSelectedLetterY = q->t[1];
            gSelectedLetterZ = q->t[2];
        } else {
            col = 0x808080;
        }
        DrawModel(p, gOt, col);
    }
}

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 flag; MATRIX m, w; s32 p44[3]; } Coord;
typedef struct { s32 v; Coord *c; s32 w[7]; } Model;
typedef struct { s16 x, y, z, w; } SV_BAC4;
extern s32 gInitialsCount;
extern Name3 gInitials;

s32 DrawEnteredLetters(Model *a, Coord *b, SV_BAC4 *c, s32 *d) {
    s32 i, k, n;
    s16 unused;

    for (i = 0, n = 0; i < gInitialsCount && i < 3; i++) {
        k = gGlyphNumbers[gInitials.c[i]];
        if (k >= 0) {
            a->c = b;
            InitCoordinate(0, b);
            b->flag = 0;
            LinkModel(d + 3, a, k);
            c->x = 0;
            c->y = 0;
            c->z = 0;
            b->m.t[0] = i * -0x180 - 0x300;
            b->m.t[1] = 0x400;
            b->m.t[2] = 0x1000;
            b->flag = 0;
            MakeRotMatrix(c, &b->m);
            b->flag = 0;
            GetScreenMatrix(b, &b->w, (MATRIX *) &GsWSMATRIX);
            SetRotTransMatrix(&b->w);
            DrawModel(a, *(s32 *) &gOt, 0x808080);
            c++;
            b++;
            a++;
            n++;
        }
    }
    return n;
}

typedef struct { s16 x, y, z, w; } SV_BC54;

s32 DrawFlyingLetter(a, b, rot, n, t, p) Model *a; Coord *b; SV_BC54 *rot; u8 n; s32 t; u8 *p; {
    s32 r = 0;
    s32 id, k;

    if (t > 0x1000) {
        t = 0x1000;
    }
    id = gGlyphNumbers[n];
    if (id >= 0) {
        a->c = b;
        InitCoordinate(0, b);
        b->flag = 0;
        LinkModel(p + 0xC, a, id);
        rot->x = 0;
        rot->y = 0;
        rot->z = 0;
        
        b->m.t[0] = ((0x1000 - t) * gSelectedLetterX + -(gInitialsCount * 0x180 + 0x300) * t) / 4096;
        b->m.t[1] = ((0x1000 - t) * gSelectedLetterY + t * 0x400) / 4096;
        b->m.t[2] = ((0x1000 - t) * gSelectedLetterZ + t * 0x1000) / 4096;
        b->flag = 0;
        MakeRotMatrix(rot, &b->m);
        b->flag = 0;
        GetScreenMatrix(b, &b->w, (MATRIX *) &GsWSMATRIX);
        SetRotTransMatrix(&b->w);
        DrawModel(a, (u32 **) gOt, 0x808080);
        r = 1;
    }
    return r;
}

extern u16 gScreenY;
extern u8 * gPrimPtr;
extern u32 * gOverlayOt;
extern const s16 gInitialsGlyphs[];

void DrawCreditLine(s16 a, s16 y, s16 pal, u8 *s) {
    s16 cx = pal * 16;
    s16 x = 0x120;
    s16 y2 = y;
    SPRT *p;
    u8 *q = s;
    u8 c;

    if (a == 0) {
        while (*q != 0) {
            c = *q++ - 0x20;
            if (c > 0x20 && c < 0x7B && gInitialsGlyphs[(u8) c * 3] >= 0) {
                x -= gInitialsGlyphs[(u8) c * 3 + 2];
            } else {
                x -= 10;
            }
        }
        x -= 0x30;
    }
    p = (SPRT *) gPrimPtr;
    while (*s != 0) {
        c = *s++;
        if (c == '\n') {
            x = 0; break;
        }
        if (c > 0x20 && c < 0x7B && gInitialsGlyphs[((u8) c - 0x20) * 3] >= 0) {
            c -= 0x20;
            SetSprt(p);
            SetSemiTrans(p, 0);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->x0 = x;
            p->y0 = y2 + gScreenY;
            p->clut = getClut(cx + 0xC0, 0x1FE);
            p->u0 = gInitialsGlyphs[(u8) c * 3];
            p->v0 = gInitialsGlyphs[(u8) c * 3 + 1] - 0x80;
            p->h = 16;
            p->w = gInitialsGlyphs[(u8) c * 3 + 2];
            x += 2;
            x += gInitialsGlyphs[(u8) c * 3 + 2];
            AddPrim(gOverlayOt, p);
            p++;
        } else {
            x += 10;
        }
    }
    SetDrawMode(p, 0, 0, getTPage(0, 0, 0x280, 0), 0);
    AddPrim(gOverlayOt, p);
    p = (SPRT *) ((DR_MODE *) p + 1);
    gPrimPtr = (u8 *) p;
}

s32 jprint();
extern s32 sNameEntryCount;
extern s32 gNameEntryTimer;

void DrawNameEntryCountdown(void) {
    s32 tens;

    jprint("%H%V%fCOUNT DOWN", 0x32, 0x3C, 0);
    jprint(&sNameEntryCount, 0x7C, 0x50, 1, (s32) ((s32) gNameEntryTimer / 60) % 10);
    tens = gNameEntryTimer / 600;
    if (tens != 0) {
        jprint(&sNameEntryCount, 0x64, 0x50, 1, tens);
    }
}


void DrawCreditsLogo(s32 x, s32 y) {
    s32 i;
    SPRT *p = (SPRT *) gPrimPtr;

    for (i = 0; i < 7; i++) {
        SetSprt(p);
        SetSemiTrans(p, 0);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->x0 = x + i * 64;
        p->y0 = y + gScreenY;
        p->u0 = (i & 3) << 6;
        p->v0 = 0xC0;
        p->clut = 0x7800;
        p->w = i != 6 ? 0x40 : 0x28;
        p->h = 0x24;
        AddPrim(gOverlayOt, p);
        p++;
        if (i == 3 || i == 6) {
            SetDrawMode(p, 0, 0, getTPage(0, 0, 0x280 + (i >> 2) * 64, 0), 0);
            AddPrim(gOverlayOt, p);
            p = (SPRT *) ((DR_MODE *) p + 1);
        }
    }
    gPrimPtr = (u8 *) p;
}

extern u16 gNameEntryFrame[];

void DrawNameEntryFrame(void) {
    s32 i;
    u16 *t = gNameEntryFrame;
    TILE *p = (TILE *) gPrimPtr;

    for (i = 0; i < 4; i++) {
        p->r0 = 0xFF;
        p->g0 = 0xFF;
        p->b0 = 0;
        p->x0 = *t++;
        p->y0 = *t++ + gScreenY;
        p->w = *t++;
        p->h = *t++;
        SetTile(p);
        SetSemiTrans(p, 0);
        AddPrim(gOverlayOt, p);
        p++;
    }
    gPrimPtr = (u8 *) p;
}

typedef struct { u32 tag; u8 r, g, b, code; s16 x, y, w, h; } Tile;
extern s32 gInitialsCount;
extern u32 * gOverlayOt;
extern u16 gScreenY;
extern u8 * gPrimPtr;

void DrawNameEntryCursor(void) {
    Tile *p = (Tile *) gPrimPtr;

    p->r = 0xFF;
    p->g = 0;
    p->b = 0;
    p->w = 0x30;
    p->h = 3;
    p->x = gInitialsCount * 0x30 + 0x14A;
    p->y = gScreenY + 0xD4;
    SetTile(p);
    SetSemiTrans(p, 0);
    AddPrim(*(s32 *) &gOverlayOt, p);
    p++;
    gPrimPtr = (u8 *) p;
}

void DrawCreditsMask(void) {
    TILE *t;
    POLY_G4 *p;

    t = (TILE *) gPrimPtr;
    setlen(t, 3);
    t->code = 0x60;
    t->r0 = 1;
    t->g0 = 1;
    t->b0 = 1;
    t->code &= ~2;
    t->x0 = 0;
    t->y0 = gScreenY;
    t->w = 0x200;
    t->h = 0x1A;
    addPrim(gOverlayOt, t);
    t++;
    setlen(t, 3);
    t->code = 0x60;
    t->r0 = 1;
    t->g0 = 1;
    t->b0 = 1;
    t->code &= ~2;
    t->x0 = 0;
    t->y0 = gScreenY + 0xE0;
    t->w = 0x200;
    t->h = 0x10;
    addPrim(gOverlayOt, t);
    t++;
    gPrimPtr = (u8 *) t;
    p = (POLY_G4 *) t;
    SetPolyG4(p);
    SetSemiTrans(p, 1);
    p->x0 = 0;
    p->y0 = gScreenY + 0x1A;
    p->x1 = 0x200;
    p->y1 = gScreenY + 0x1A;
    p->x2 = 0;
    p->y2 = gScreenY + 0x1A + 0x10;
    p->x3 = 0x200;
    p->y3 = gScreenY + 0x1A + 0x10;
    p->r0 = 0xFF;
    p->g0 = 0xFF;
    p->b0 = 0xFF;
    p->r1 = 0xFF;
    p->g1 = 0xFF;
    p->b1 = 0xFF;
    p->r2 = 0;
    p->g2 = 0;
    p->b2 = 0;
    p->r3 = 0;
    p->g3 = 0;
    p->b3 = 0;
    AddPrim(gOverlayOt, p);
    p++;
    SetPolyG4(p);
    SetSemiTrans(p, 1);
    p->x0 = 0;
    p->y0 = gScreenY + 0xD0;
    p->x1 = 0x200;
    p->y1 = gScreenY + 0xD0;
    p->x2 = 0;
    p->y2 = gScreenY + 0xD0 + 0x10;
    p->x3 = 0x200;
    p->y3 = gScreenY + 0xD0 + 0x10;
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    p->r1 = 0;
    p->g1 = 0;
    p->b1 = 0;
    p->r2 = 0xFF;
    p->g2 = 0xFF;
    p->b2 = 0xFF;
    p->r3 = 0xFF;
    p->g3 = 0xFF;
    p->b3 = 0xFF;
    AddPrim(gOverlayOt, p);
    p++;
    SetDrawMode(p, 0, 0, getTPage(0, 2, 0, 0x300), 0);
    AddPrim(gOverlayOt, p);
    p = (POLY_G4 *) ((DR_MODE *) p + 1);
    gPrimPtr = (u8 *) p;
}

void DrawCreditsBackdrop(s16 x) {
    SPRT *p = (SPRT *) gPrimPtr;
    s32 i, j, y;
    s16 v;

    x -= 0xC0;
    if (x < 0) {
        x = 0;
    }
    if (x > 0x200) {
        x = 0x200;
    }
    y = 0x1A;
    for (j = 0; j < 4; j++) {
        v = x;
        for (i = 0; i < 9; i++) {
            SetSprt(p);
            SetSemiTrans(p, 0);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->x0 = i * 64 - (v & 0x3F);
            p->y0 = y + gScreenY;
            p->u0 = v & 0xC0;
            p->v0 = y;
            p->clut = getClut(0, (v >> 8) + 0x1E1);
            p->w = 0x40;
            p->h = j < 3 ? 0x40 : 0x10;
            AddPrim(gOverlayOt, p);
            p++;
            if (v < 0x300) {
                SetDrawMode(p, 0, 0, getTPage(1, 0, 0x280 + ((v & 0x300) >> 1), 0x100), 0);
            } else {
                SetDrawMode(p, 0, 0, getTPage(1, 0, 0x380, 0), 0);
            }
            AddPrim(gOverlayOt, p);
            p = (SPRT *) ((DR_MODE *) p + 1);
            v += 0x40;
        }
        y += 0x40;
    }
    gPrimPtr = (u8 *) p;
}

extern s8 gEndingCharacter;

void SetEndingCharacter(s8 character) {
    gEndingCharacter = character;
}

extern s32 gTotalPlays;
extern s32 gRankingPage;
extern s32 gRankingRow;
extern s32 gNextRankingPage;
extern s32 gNewRankIndex;
extern const u8 gDefaultTimeNames[][4];

void InitRankings(void) {
    s32 unused[512];
    s32 i;

    gTotalPlays = 0;
    gRankingPage = 2;
    gRankingRow = 0;
    gNextRankingPage = -1;
    gNewRankIndex = -1;
    for (i = 16; i >= 0; i--) {
        gCharacterUse[i].v = 0;
    }
    for (i = 0; i < 16; i++) {
        gStreakRanking[i].score = 4 - (i >> 2);
        gStreakRanking[i].who = 7 - (i & 7);
    }
    for (i = 0; i < 16; i++) {
        
        gTimeRanking[i].time = (i + 50) * 3600;
        gTimeRanking[i].character = gDefaultTimeNames[i][3] - '0';
        gTimeRanking[i].name[0] = gDefaultTimeNames[i][0];
        gTimeRanking[i].name[1] = gDefaultTimeNames[i][1];
        gTimeRanking[i].name[2] = gDefaultTimeNames[i][2];
        gTimeRanking[i].rounds = 2;
    }
}

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", sNameEntryCount);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gDefaultTimeNames);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gStreakIcons);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gRankLetters);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gNameImages);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", D_8001B714);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gUsageBarColors);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", D_8001B77C);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", D_8001B780);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", D_8001B784);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gRankingRowHeights);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gBackdrops);

extern s16 gGameMode;
extern u16 gPadHeld[2];
extern s32 gRankingRowEnd;
extern s32 gRankingFade;
extern s32 gRankingStep;
extern s32 gFadeLevel;
extern s32 gStepTimer;

s32 UpdateRankingMode(void) {
    u8 unused[0x9018];
    u16 pad;
    u32 t;

    if (CheckStartButton() != 0) {
        return 1;
    }
    func_800628D4(0);
    switch (gModeStep) {
    case 0:
        LoadTextureSet(1);
        gRankingPage++;
        gRankingRow = 0;
        gRankingRowEnd = 8;
        pad = gPadHeld[1];
        if (pad & 0x2000) {
            gRankingPage = 0;
        }
        if (pad & 0x8000) {
            gRankingPage = 1;
        }
        if (pad & 0x1000) {
            gRankingPage = 2;
        }
        switch (gNextRankingPage) {
        case 0:
            gRankingPage = 0;
            gRankingRowEnd = 0x10;
            break;
        case 1:
            gRankingPage = 1;
            gRankingRowEnd = 0x10;
            break;
        case 2:
            gRankingPage = 2;
            break;
        }
        gRankingPage %= 3;
        gFadeLevel = 0;
        gNextRankingPage = -1;
        gRankingFade = 1;
        gStepTimer = 0x20;
        if (gRankingPage < 2) {
            gRankingStep = 0;
        } else {
            gRankingStep = 3;
        }
        gModeStep++;
        break;
    case 1:
        switch (gRankingPage) {
        case 0:
            DrawBackdrop(1, 0x80);
            jprint("%H%V%c%p%fRANKING", 0xB8, 0xD, 1, 4, 1);
            break;
        case 1:
            DrawBackdrop(2, 0x80);
            jprint("%H%V%c%p%fRANKING 2P GAME WINS", 0x20, 0xD, 1, 4, 1);
            break;
        case 2:
            DrawBackdrop(0, 0x80);
            jprint("%H%V%c%p%fCHARACTERS", 0x88, 0xD, 1, 4, 1);
            break;
        }
        switch (gRankingFade) {
        case 1:
            DrawBlackFade(gFadeLevel, 0);
            gFadeLevel += 4;
            if (gFadeLevel >= 0x7F) {
                gRankingFade = 0;
            }
            break;
        case 2:
            DrawBlackFade(gFadeLevel, 0);
            gFadeLevel -= 4;
            if (gFadeLevel <= 0) {
                gRankingFade = 0;
            }
            break;
        default:
            switch (gRankingStep) {
            case 0:
                if (gRankingRow >= 4) {
                    DrawRankingPage(gRankingPage, gRankingRow - 4, gStepTimer - 0x20);
                }
                DrawRankingPage(gRankingPage, gRankingRow, gStepTimer);
                if (--gStepTimer <= 0) {
                    gStepTimer = 0xD0;
                    gRankingStep++;
                }
                break;
            case 1:
                DrawRankingPage(gRankingPage, gRankingRow, 0);
                if (--gStepTimer <= 0) {
                    gStepTimer = 0x20;
                    gRankingRow += 4;
                    if (gRankingRow < gRankingRowEnd) {
                        gRankingStep = 0;
                    } else {
                        gStepTimer = 8;
                        gRankingStep = 5;
                        gFadeLevel = 0x7F;
                        gRankingFade = 2;
                    }
                }
                break;
            case 2:
                break;
            case 3:
                if (gRankingRow >= 4) {
                    DrawCharacterRanking(gRankingRow - 4, gStepTimer - 0x20, 0);
                }
                DrawCharacterRanking(gRankingRow, gStepTimer, 0);
                if (--gStepTimer <= 0) {
                    gStepTimer = 0x100;
                    gRankingStep++;
                }
                break;
            case 4:
                t = 0x100 - gStepTimer;
                if (t > 0x20) {
                    t = 0x20;
                }
                DrawCharacterRanking(gRankingRow, 0, t);
                if (--gStepTimer <= 0) {
                    gStepTimer = 0x20;
                    gRankingRow += 4;
                    if (gRankingRow < 8) {
                        gRankingStep = 3;
                    } else {
                        gStepTimer = 8;
                        gRankingStep = 5;
                        gFadeLevel = 0x7F;
                        gRankingFade = 2;
                    }
                }
                break;
            case 5:
                DrawBlackFade(0, 0);
                if (--gStepTimer <= 0) {
                    gRankingStep++;
                }
                break;
            case 6:
                DrawBlackFade(0, 0);
                gNewRankIndex = -1;
            default:
                gModeStep = 0;
                gGameMode = 1;
                gRankingStep = 0;
                break;
            }
            break;
        }
        break;
    }
}

extern s32 gTotalPlays;
extern s32 gNextRankingPage;
extern s32 gNewRankIndex;

void CountCharacterUse(s32 n) {
    gTotalPlays++;
    gCharacterUse[n % 17].v++;
    gNewRankIndex = -1;
    gNextRankingPage = 2;
}

extern s32 gNextRankingPage;

void AddStreakRanking(s32 who, s32 score) {
    s32 i;
    s32 me = who % 17;

    if (score >= 100) {
        score = 99;
    }
    for (i = 0; i < 16; i++) {
        if (gStreakRanking[i].score < score) {
            break;
        }
    }
    if (i < 16) {
        u16 w = me;

        for (; i < 16; i++) {
            s32 s = gStreakRanking[i].score;
            u16 t = gStreakRanking[i].who;

            gStreakRanking[i].score = score;
            gStreakRanking[i].who = w;
            score = s;
            w = t;
        }
        gNextRankingPage = 1;
    }
}

typedef struct { s32 time; u16 x, y; } Lap;
extern Lap gStageTimes[];

void ResetStageTimes(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        gStageTimes[i].time = 0;
        gStageTimes[i].y = 0;
        gStageTimes[i].x = 0;
    }
}

void SetStageTime(s32 i, s16 x, s16 y, s32 time) {
    gStageTimes[i].time = time;
    gStageTimes[i].y = y;
    gStageTimes[i].x = x;
}

extern u16 gClearSide;

u16 GetClearSide(void) {
    return gClearSide;
}

extern u16 gClearCharacter;

u16 GetClearCharacter(void) {
    return gClearCharacter;
}

extern s32 gNewRankIndex;

s32 IsTimeRanked(void) {
    s32 i, sum = 0;
    s32 b, c;

    b = gStageTimes[0].x;
    c = gStageTimes[0].y;
    for (i = 0; i < 9; i++) {
        sum += gStageTimes[i].time;
        if (gStageTimes[i].x != b || gStageTimes[i].y != c) {
            return 0;
        }
    }
    for (i = 0; i < 16; i++) {
        if (sum < gTimeRanking[i].time) {
            gNewRankIndex = i;
            return 1;
        }
    }
    return 0;
}

s32 IsSamePlayerClear(void) {
    s32 i;
    u16 y = gStageTimes[0].y;
    u16 x = gStageTimes[0].x;

    for (i = 1; i < 9; i++) {
        if (y != gStageTimes[i].y) {
            return 0;
        }
        if (x != gStageTimes[i].x) {
            return 0;
        }
    }
    return 1;
}

extern u8 gRoundsOption;

void AddTimeRanking(u8 *name) {
    u8 cur[3];
    u8 old[3];
    s32 i;
    s32 sum = 0;
    u16 stage, who;

    for (i = 0; i < 9; i++) {
        sum += gStageTimes[i].time;
    }
    stage = gClearCharacter % 17u;
    who = gRoundsOption + 1;
    if (sum > 0x57030) {
        sum = 0x57030;
    }
    for (i = 0; i < 16; i++) {
        if (gTimeRanking[i].time > sum) {
            break;
        }
    }
    if (i < 16) {
        cur[0] = *name++;
        cur[1] = *name++;
        cur[2] = *name++;
        for (; i < 16; i++) {
            s32 t = gTimeRanking[i].time;
            u16 a = gTimeRanking[i].character;
            u16 b = gTimeRanking[i].rounds;

            old[0] = gTimeRanking[i].name[0];
            old[1] = gTimeRanking[i].name[1];
            old[2] = gTimeRanking[i].name[2];
            gTimeRanking[i].time = sum;
            gTimeRanking[i].character = stage;
            gTimeRanking[i].rounds = who;
            gTimeRanking[i].name[0] = cur[0];
            gTimeRanking[i].name[1] = cur[1];
            gTimeRanking[i].name[2] = cur[2];
            sum = t;
            stage = a;
            who = b;
            cur[0] = old[0];
            cur[1] = old[1];
            cur[2] = old[2];
        }
        gNextRankingPage = 0;
    }
}

typedef struct { s32 time; s16 character, rounds; s32 name; } Rank_D654;
extern s32 gStepTimer;
extern u8 gStreakStyle;

void DrawRankingPage(s32 kind, s32 idx, s32 t) {
    s32 rank[16];
    s16 y = 0x46;
    s16 x;
    Rank_D654 *p, *q;
    s32 i, j, prev;

    if (kind == 0) {
        p = &((Rank_D654 *) &gTimeRanking)[idx];
        q = (Rank_D654 *) &gTimeRanking;
    } else {
        p = &((Rank_D654 *) &gStreakRanking)[idx];
        q = (Rank_D654 *) &gStreakRanking;
    }
    j = 0;
    prev = -1;
    for (i = 0; i < 16; i++, q++) {
        if (q->time != prev) {
            j = i;
            prev = q->time;
        }
        rank[i] = j;
    }
    for (i = 0; i < 4; i++) {
        if (t >= 9 && t < 24) {
            for (j = 0; j < 9; j++) {
                DrawPortrait(j * 0x3A, y - 0x15, (j + t) & 7);
            }
        } else {
            switch (i) {
            case 0:
                x = 8 - t * 16;
                break;
            case 1:
                x = t * 16 + 0x28;
                break;
            case 2:
                x = 0x18 - t * 16;
                break;
            case 3:
                x = t * 16 + 0x36;
                break;
            }
            DrawRank(x, y, rank[idx]);
            DrawPortrait(x + 0x60, y - 0x15, p->character);
            if (gRankingPage == 0) {
                if (gNewRankIndex != i + gRankingRow || (gStepTimer & 0x30) != 0x10) {
                    DrawClearTime(x + 0xAF, y, p->time, p->rounds);
                    DrawInitials(x + 0x16E, y, &p->name);
                }
            } else if (gStreakStyle == 0) {
                DrawStreakIcons(x + 0xAC, y, p->time);
                if (p->time / 10 != 0) {
                    jprint("%H%V%p%f%1d", x + 0x198, y, 4, 1, p->time / 10);
                }
                jprint("%H%V%p%f%1d", x + 0x1B0, y, 4, 1, p->time % 10);
            } else {
                if (p->time >= 10) {
                    jprint("%H%V%p%f%1d", x + 0xA8, y, 4, 1, p->time / 10);
                }
                jprint("%H%V%p%f%1d WINS", x + 0xF0, y, 4, 1, p->time % 10);
            }
        }
        y += 0x2C;
        idx++;
        p++;
    }
}

typedef struct { s32 rank, id, val; } Rk;
typedef struct { s32 v; } Sc;
extern s32 gUnlockedCharacters;

void DrawCharacterRanking(s32 n, s32 side, s32 scale) {
    Rk r[17];
    s32 used[17];
    s32 i, j, k, bits, best, idx;
    s32 rank, last;
    Rk *q;
    u32 total, v, pct;
    s16 x;
    s16 y;

    bits = gUnlockedCharacters;
    for (i = 0; i < 17; i++) {
        if (bits & 1) {
            used[i] = 0;
        } else {
            used[i] = 1;
        }
        bits >>= 1;
    }
    total = 0;
    rank = 0;
    last = 0;
    for (i = 0; i < 17; i++) {
        best = 0;
        idx = 0;
        for (j = 0; j < 17; j++) {
            if (used[j] == 0) {
                k = gCharacterUse[j].v;
                if (k >= best) {
                    best = k;
                    idx = j;
                }
            }
        }
        if (last != best) {
            last = best;
            rank = i;
        }
        used[idx] = 1;
        r[i].rank = rank;
        r[i].id = idx;
        r[i].val = best;
        total += best;
    }
    if (total == 0) {
        pct = 0;
    } else {
        pct = r[0].val * 1000 / total;
    }
    if (pct > 1000) {
        pct = 1000;
    }
    y = 0x46;
    for (i = 0; i < 4; i++) {
        if ((u32) (side - 9) < 15) {
            for (j = 0; j < 9; j++) {
                DrawPortrait(j * 0x3A, y - 0x15, (j + side) & 7);
            }
        } else {
            switch (i) {
            case 0:
                x = 8 - side * 16;
                break;
            case 1:
                x = side * 16 + 0x28;
                break;
            case 2:
                x = 0x18 - side * 16;
                break;
            case 3:
                x = side * 16 + 0x36;
                break;
            }
            q = &r[n + i];
            DrawRank(x, y, q->rank);
            DrawPortrait(x + 0x60, y - 0x15, q->id);
            DrawNameImage(x + 0xA8, y - 0x10, q->id);
            if (total == 0) {
                v = 0;
            } else {
                v = q->val * 1000 / total;
            }
            if (v > 1000) {
                v = 1000;
            }
            DrawUsageBar(x + 0x150, y + 6, v, pct, scale, r[n + i].id);
            DrawPercent(x + 0x150, y, v * scale >> 5);
        }
        y += 0x2C;
    }
}

typedef struct { s32 time; s16 character, rounds; u8 name[4]; } Rank_D654_DE7C;
extern const s32 gRankingRowHeights[];
extern s32 gCharacterNames[];

void DrawRankingList(s32 kind) {
    s32 rank[17];
    s32 used[17];
    Rk r[17];
    s32 i, j, n, h, x, y, bits, best, idx, cur, last, total;
    Rank_D654_DE7C *p;

    if (kind != 2) {
        p = (Rank_D654_DE7C *) &gStreakRanking;
        if (kind == 0) {
            p = (Rank_D654_DE7C *) &gTimeRanking;
        }
        j = 0;
        bits = -1;
        for (i = 0; i < 16; i++) {
            if (p[i].time != bits) {
                j = i;
                bits = p[i].time;
            }
            rank[i] = j;
        }
    } else {
        bits = gUnlockedCharacters;
        j = 0;
        for (i = 0; i < 17; i++) {
            if (bits & 1) {
                used[i] = 0;
                j++;
            } else {
                used[i] = 1;
            }
            bits >>= 1;
        }
        h = gRankingRowHeights[j];
        total = 0;
        cur = 0;
        last = 0;
        for (i = 0; i < 17; i++) {
            best = 0;
            idx = -1;
            for (j = 0; j < 17; j++) {
                if (used[j] == 0) {
                    n = gCharacterUse[j].v;
                    if (n >= best) {
                        best = n;
                        idx = j;
                    }
                }
            }
            if (last != best) {
                last = best;
                cur = i;
            }
            used[idx] = 1;
            r[i].rank = cur;
            r[i].id = idx;
            r[i].val = best;
            total += best;
        }
    }
    y = 0x1D;
    switch (kind) {
    case 0:
        jprint2("%H%V%c%p%fRANKING", 0xD0, 0xD, 5, 4, 0);
        x = 0x28;
        break;
    case 1:
        jprint2("%H%V%c%p%fRANKING 2P GAME WINS", 0x70, 0xD, 5, 4, 0);
        x = 0x58;
        break;
    case 2:
        jprint2("%H%V%c%p%fCHARACTERS", 0xC0, 0xD, 5, 4, 0);
        x = 0x10;
        break;
    }
    if (kind != 2) {
        for (i = 0; i < 16; i++) {
            if (rank[i] + 1 < 10) {
                jprint2("%H%V%c%p%f%1d", x + 6, y, 6, 4, 0, rank[i] + 1);
            } else {
                jprint2("%H%V%c%p%f%2d", x, y, 6, 4, 0, rank[i] + 1);
            }
            if (kind == 0) {
                DrawClearTimeSmall(x + 0x28, y, p[i].time, p[i].rounds);
                DrawInitialsSmall(x + 0xD0, y, p[i].name);
                jprint2(gCharacterNames[p[i].character], 0, 0, x + 0x120, y);
            } else {
                if (p[i].time >= 10) {
                    jprint2("%H%V%c%p%f%1d", x + 0x30, y, 0, 4, 0, p[i].time / 10);
                }
                jprint2("%H%V%c%p%f%1d WINS", x + 0x40, y, 0, 4, 0, p[i].time % 10);
                jprint2(gCharacterNames[p[i].character], 0, 0, x + 0xC0, y);
            }
            y += 0xD;
        }
    } else {
        for (i = 0; i < 17; i++) {
            if (r[i].id == -1) {
                break;
            }
            if (r[i].rank + 1 < 10) {
                jprint2("%H%V%c%p%f%1d", x + 6, y, 6, 4, 0, r[i].rank + 1);
            } else {
                jprint2("%H%V%c%p%f%2d", x, y, 6, 4, 0, r[i].rank + 1);
            }
            jprint2(gCharacterNames[r[i].id], 0, 0, x + 0x28, y);
            if (total == 0) {
                j = 0;
            } else {
                j = r[i].val * 1000 / total;
            }
            if (j > 1000) {
                j = 1000;
            }
            DrawUsageBar(x + 0x180, y, r[i].val, r[0].val, 0x24, r[i].id);
            DrawPercentSmall(x + 0x180, y, j);
            y += h;
        }
    }
}

void DrawPortrait(x, y, n) s16 x; s16 y; s32 n; {
    Sprt *p = (Sprt *) gPrimPtr;

    SetSprt(p);
    SetSemiTrans(p, 0);
    p->r = 0x80;
    p->g = 0x80;
    p->b = 0x80;
    p->x = x;
    p->y = y + gScreenY;
    p->u = (n & 3) << 6;
    p->v = ((s16) n >> 2) * 40;
    p->clut = (((s16) n >> 4) + 0x1FC) << 6 | ((((n & 0xF) * 16 + 0x100) >> 4) & 0x3F);
    p->w = 0x3C;
    p->h = 0x28;
    AddPrim(gOverlayOt, p);
    p++;
    SetDrawMode(p, 0, 0, GetGraphType() == 1 || GetGraphType() == 2 ? 10 : 10, 0);
    AddPrim(gOverlayOt, p);
    p = (Sprt *) ((u8 *) p + 12);
    gPrimPtr = (u8 *) p;
}

typedef struct { u8 u, v, w, h; u16 clut; } Cell;
extern u8 *gPrimPtr;
extern u16 gScreenY;
extern Cell gNameImages[];
extern u32 *gOverlayOt;

void DrawNameImage(x, y, n) s16 x; s32 y; s16 n; {
    Sprt *s = (Sprt *) gPrimPtr;
    s32 unused[4];

    SetSprt(s);
    SetSemiTrans(s, 0);
    s->r = 0x80;
    s->g = 0x80;
    s->b = 0x80;
    s->x = x;
    s->y = y + gScreenY;
    s->u = gNameImages[n].u;
    s->v = gNameImages[n].w;
    s->clut = 0x7F58;
    s->w = gNameImages[n].clut;
    s->h = 0x10;
    AddPrim(gOverlayOt, s);
    s++;
    if (GetGraphType() != 1) {
        GetGraphType();
    }
    SetDrawMode(s, 0, 0, 0xB, 0);
    AddPrim(gOverlayOt, s);
    s = (Sprt *) ((u8 *) s + 0xC);
    gPrimPtr = (u8 *) s;
}

typedef struct { u32 r : 5, g : 5, b : 5, p : 1; } Cl;
extern const u8 gStreakIcons[];

void DrawStreakIcons(s32 x, s32 y, s32 n) {
    s16 buf[10];
    s32 i, k, u, v;
    s16 w, cnt, c;
    SPRT *p;
    s16 *q;

    if (n > 0) {
        k = -1;
        for (i = 9; i >= 0; i--) {
            buf[i] = k;
        }
        k = n - 10;
        if (k < 0) {
            k = 0;
        }
        for (i = 0; k < n;) {
            buf[i] = (u32) k < 0x2F ? gStreakIcons[k] : 10;
            k++;
            i++;
            if (i >= 10) {
                break;
            }
        }
        if (n > 10) {
            w = 0x14CC;
        } else {
            w = 0xD000 / n;
        }
        if (w > 0x2000) {
            w = 0x2000;
        }
        q = &buf[9];
        p = (SPRT *) gPrimPtr;
        cnt = 0;
        for (i = 0; i < 10; i++, q--) {
            if (*q >= 0) {
                SetSprt(p);
                SetSemiTrans(p, 0);
                p->r0 = 0x80;
                p->g0 = 0x80;
                p->b0 = 0x80;
                p->x0 = x + w * cnt / 256;
                p->y0 = y + gScreenY;
                u = (*q & 7) << 5;
                p->u0 = u;
                v = (*q >> 3) * 20 - 60;
                p->v0 = v;
                p->clut = getClut((*q & 0xF) * 16 + 0x100, (*q >> 4) + 0x1FE);
                p->w = 0x20;
                p->h = 0x14;
                AddPrim(gOverlayOt, p);
                p++;
                cnt++;
            }
        }
        SetDrawMode(p, 0, 0, getTPage(0, 0, 0x240, 0), 0);
        AddPrim(gOverlayOt, p);
        p = (SPRT *) ((DR_MODE *) p + 1);
        gPrimPtr = (u8 *) p;
    }
}

extern s32 sCharFormat;

void DrawInitials(x, y, name) s16 x; s16 y; u8 *name; {
    s32 i;

    for (i = 0; i < 3; i++, name++) {
        if (*name != ' ') {
            jprint(&sCharFormat, x, y, 4, 1, *name);
            switch (*name) {
            default:
                x += 0x1B;
                break;
            case '.':
            case 'I':
                x += 0x12;
                break;
            case 'M':
                x += 0x1F;
                break;
            case 'W':
                x += 0x22;
                break;
            }
        } else {
            x += 0x1A;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", sCharFormat);

s32 jprint2();

void DrawInitialsSmall(x, y, name) s16 x; s16 y; u8 *name; {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (*name != ' ') {
            jprint2("%H%V%p%f%c%C", x, y, 4, 1, 0, *name);
        }
        x += 0x10;
        name++;
    }
}

extern s8 sTwoDigitFormat[];
extern s8 sPercentFraction[];

void DrawPercent(x, y, v) s16 x; s16 y; u32 v; {
    if (v >= 1000) {
        jprint("%H%V%p%f1", x, y, 4, 1);
        jprint("%H%V%p%f00", x + 0x10, y, 4, 1);
        jprint("%H%V%p.0%%", x + 0x3E, y + 10, 4);
    } else {
        if (v >= 100) {
            jprint(sTwoDigitFormat, x + 0x10, y, 4, 1, v / 10);
        } else {
            jprint("%H%V%p%f%1d", x + 0x28, y, 4, 1, v / 10);
        }
        jprint(sPercentFraction, x + 0x3E, y + 10, 4, v % 10);
    }
}

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", sTwoDigitFormat);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", sPercentFraction);

void DrawPercentSmall(x, y, n) s16 x; s16 y; u32 n; {
    if (n >= 1000) {
        jprint2("%H%V%p%f%c100.0%%", x, y, 4, 0, 0);
    } else {
        if (n >= 100) {
            jprint2("%H%V%p%f%c%2d", (s16) x + 0x10, y, 4, 0, 0, n / 10);
        } else {
            jprint2("%H%V%p%f%c%1d", (s16) x + 0x20, y, 4, 0, 0, n / 10);
        }
        jprint2("%H%V%p%f%c.%1d%%", (s16) x + 0x30, y, 4, 0, 0, n % 10);
    }
}

void DrawClearTime(x, y, t, d) s16 x; s16 y; u32 t; s16 d; {
    u32 m = t / 3600;

    if (m > 99) {
        m = 99;
    }
    if (m >= 10) {
        jprint(sTwoDigitFormat, x, y, 4, 1, m);
    } else {
        jprint("%H%V%p%f%1d", x + 0x18, y, 4, 1, m);
    }
    m = t % 3600;
    jprint("%H%V%p%f'%2d''%2d", x + 0x30, y, 4, 1, m / 60, m % 60 * 100 / 60);
    if (d != 2) {
        jprint("%H%V%p%1d", x + 0xA0, y + 10, 4, d);
    }
}

extern s8 sClearTimeTwoDigits[];
extern s8 sClearTimeOneDigit[];

void DrawClearTimeSmall(x, y, t, d) s16 x; s16 y; u32 t; s16 d; {
    u32 m = t / 3600;

    if (m > 99) {
        m = 99;
    }
    if (m >= 10) {
        jprint2(sClearTimeTwoDigits, x, y, 4, 1, 0, m);
    } else {
        jprint2(sClearTimeOneDigit, x + 0x10, y, 4, 1, 0, m);
    }
    m = t % 3600;
    jprint2("%H%V%p%f'%2d\"%2d", x + 0x20, y, 4, 1, m / 60, m % 60 * 100 / 60);
    if (d != 2) {
        jprint2("%H%V%p%f(%1d)", x + 0x70, y, 4, 1, d);
    }
}

typedef struct { u8 a, b, c, d; } Gl;
extern const Gl gRankLetters[];

void DrawRank(x, y, n) s16 x; s16 y; s32 n; {
    if (gRankLetters[n].a != ' ') {
        jprint((const s8 *) &sCharFormat, x, y, 4, 1, gRankLetters[n].a);
    }
    jprint("%H%V%p%f%C%C%C", x + 20, y, 4, 1, gRankLetters[n].b, gRankLetters[n].c, gRankLetters[n].d);
}

typedef struct { u8 s[3], f0[3], t0[3], f1[3], t1[3]; } BarCol;
extern const BarCol gUsageBarColors[];
extern u16 gScreenY;
extern u8 *gPrimPtr;
extern u32 *gOverlayOt;

void DrawUsageBar(x, y, val, max, scale, id) s16 x; s16 y; s32 val; u32 max; s32 scale; s16 id; {
    POLY_G4 *p;
    s16 w;
    s32 r0, g0, b0; s32 b1, r1, g1;
    s32 full;

    if (max == 0) {
        w = 0;
    } else {
        full = scale * 140;
        w = (val * full) / max >> 5;
    }
    if (w != 0) {
        p = (POLY_G4 *) gPrimPtr;
        SetPolyG4(p);
        p->x0 = x - w;
        p->x1 = x;
        p->x2 = x - w;
        p->x3 = x;
        r0 = gUsageBarColors[id].f0[0];
        g0 = gUsageBarColors[id].f0[1];
        b0 = gUsageBarColors[id].f0[2];
        r1 = gUsageBarColors[id].f1[0];
        g1 = gUsageBarColors[id].f1[1];
        b1 = gUsageBarColors[id].f1[2];
        p->y0 = y + gScreenY;
        p->y1 = y + gScreenY;
        p->y2 = y + 12 + gScreenY;
        p->y3 = y + 12 + gScreenY;
        p->r0 = r0;
        p->g0 = g0;
        p->b0 = b0;
        p->r1 = r1;
        p->g1 = g1;
        p->b1 = b1;
        p->r2 = r0;
        p->g2 = g0;
        p->b2 = b0;
        p->r3 = r1;
        p->g3 = g1;
        p->b3 = b1;
        AddPrim(gOverlayOt + 2, p++);
        SetPolyG4(p);
        p->x0 = x - w - 8;
        p->x1 = x - w;
        p->x2 = x - w - 8;
        p->x3 = x - w;
        r0 = gUsageBarColors[id].s[0];
        g0 = gUsageBarColors[id].s[1];
        b0 = gUsageBarColors[id].s[2];
        p->y0 = y - 4 + gScreenY;
        p->y1 = y + gScreenY;
        p->y2 = y + 8 + gScreenY;
        p->y3 = y + 12 + gScreenY;
        p->r0 = r0;
        p->g0 = g0;
        p->b0 = b0;
        p->r1 = r0;
        p->g1 = g0;
        p->b1 = b0;
        p->r2 = r0;
        p->g2 = g0;
        p->b2 = b0;
        p->r3 = r0;
        p->g3 = g0;
        p->b3 = b0;
        AddPrim(gOverlayOt + 2, p++);
        SetPolyG4(p);
        p->x0 = x - w - 8;
        p->x1 = x - 8;
        p->x2 = x - w;
        p->x3 = x;
        r0 = gUsageBarColors[id].t0[0];
        g0 = gUsageBarColors[id].t0[1];
        b0 = gUsageBarColors[id].t0[2];
        r1 = gUsageBarColors[id].t1[0];
        g1 = gUsageBarColors[id].t1[1];
        b1 = gUsageBarColors[id].t1[2];
        p->y0 = y - 4 + gScreenY;
        p->y1 = y - 4 + gScreenY;
        p->y2 = y + gScreenY;
        p->y3 = y + gScreenY;
        p->r0 = r0;
        p->g0 = g0;
        p->b0 = b0;
        p->r1 = r1;
        p->g1 = g1;
        p->b1 = b1;
        p->r2 = r0;
        p->g2 = g0;
        p->b2 = b0;
        p->r3 = r1;
        p->g3 = g1;
        p->b3 = b1;
        AddPrim(gOverlayOt + 2, p++);
        SetDrawMode(p, 0, 1, getTPage(0, 2, 0x300, 0), 0);
        AddPrim(gOverlayOt + 2, ((DR_MODE *) p)++);
        gPrimPtr = (u8 *) p;
    }
}

void DrawClearTime();
void DrawRank();
extern u8 gRoundsOption;

void DrawTotalTimeRank(x, y) s16 x; s16 y; {
    s32 total = 0;
    s32 i, rank;

    for (i = 0; i < 9; i++) {
        total += gStageTimes[i].time;
    }
    for (rank = 0; rank < 16; rank++) {
        if (gTimeRanking[rank].time >= total) {
            break;
        }
    }
    DrawRank(x, y, rank);
    DrawClearTime(x + 0x30, y + 0x14, total, gRoundsOption + 1);
}


s32 GetCharacterUse(s32 character) {
    return gCharacterUse[character % 17].v;
}

void DrawBlackFade(s32 n, s32 small) {
    TILE *p = (TILE *) gPrimPtr;
    u32 *ot = gOverlayOt + 7;
    s32 c;

    p->code = 0x60;
    setlen(p, 3);
    p->b0 = p->g0 = p->r0 = ~(n * 2);
    p->code |= 2;
    if (small == 0) {
        p->x0 = 0;
        p->y0 = gScreenY;
        p->w = 0x200;
        p->h = 0xF0;
    } else {
        p->x0 = 0;
        p->y0 = gScreenY + 0x1A;
        p->w = 0x200;
        p->h = 0xC6;
    }
    addPrim(ot, p);
    p++;
    SetDrawMode(p, 0, 1, getTPage(0, 2, 0, 0), 0);
    addPrim(ot, p);
    p = (TILE *) ((DR_MODE *) p + 1);
    gPrimPtr = (u8 *) p;
}

extern s16 gBackdrops[][80];

void DrawBackdrop(s32 n, s32 lum) {
    POLY_G4 *p = *(POLY_G4 * *) &gPrimPtr;
    s32 i, k;

    for (i = 0, k = 0; i < 4 && (gBackdrops[n])[k] != -1; i++) {
        SetPolyG4(p);
        p->x0 = (gBackdrops[n])[k++];
        p->y0 = (gBackdrops[n])[k++] + (s16) gScreenY;
        p->x1 = (gBackdrops[n])[k++];
        p->y1 = (gBackdrops[n])[k++] + (s16) gScreenY;
        p->x2 = (gBackdrops[n])[k++];
        p->y2 = (gBackdrops[n])[k++] + (s16) gScreenY;
        p->x3 = (gBackdrops[n])[k++];
        p->y3 = (gBackdrops[n])[k++] + (s16) gScreenY;
        {
        u32 r, g, b;
        r = (gBackdrops[n])[k++] * lum;
        g = (gBackdrops[n])[k++] * lum;
        b = (gBackdrops[n])[k++] * lum;
        p->r0 = r >> 7;
        p->g0 = g >> 7;
        p->b0 = b >> 7;
        }
        {
        u32 r, g, b;
        r = (gBackdrops[n])[k++] * lum;
        g = (gBackdrops[n])[k++] * lum;
        b = (gBackdrops[n])[k++] * lum;
        p->r1 = r >> 7;
        p->g1 = g >> 7;
        p->b1 = b >> 7;
        }
        {
        u32 r, g, b;
        r = (gBackdrops[n])[k++] * lum;
        g = (gBackdrops[n])[k++] * lum;
        b = (gBackdrops[n])[k++] * lum;
        p->r2 = r >> 7;
        p->g2 = g >> 7;
        p->b2 = b >> 7;
        }
        {
        u32 r, g, b;
        r = (gBackdrops[n])[k++] * lum;
        g = (gBackdrops[n])[k++] * lum;
        b = (gBackdrops[n])[k++] * lum;
        p->r3 = r >> 7;
        p->g3 = g >> 7;
        p->b3 = b >> 7;
        }
        AddPrim(gOt->ot[1023] & 0xFFFFFF, p);
        p++;
    }
    (*(POLY_G4 * *) &gPrimPtr) = p;
}

extern u8 gCharacters[];
extern u8 gCostumes[];
extern u8 gCharacterChosen[];
extern u16 gPlayerJoined[];

void AssignCostume(s32 side) {
    s32 other = (side + 1) & 1;
    u8 c = gCharacters[side];

    if (gCharacterChosen[other] != 0 && c == gCharacters[other] && gCostumes[side] == gCostumes[other]) {
        if (gPlayerJoined[side] != 0 && gPlayerJoined[other] == 0) {
            gCostumes[other] = gCostumes[side] == 0;
        } else {
            gCostumes[side] = gCostumes[other] == 0;
        }
    }
    gCharacterChosen[side] = 1;
}

typedef struct { u8 a, b; } Pair;
extern Pair gFighterModelTable[];

void SetFighterModel(s32 fighter, s32 character, s32 costume) {
    Pair *p = &gFighterModelTable[character];

    ((Fighter *) fighter)->id_model = p->a;
    ((Fighter *) fighter)->motionFile = p->b;
    ((Fighter *) fighter)->costume = costume != 0;
    if (character == 0 && costume == 2) {
        ((Fighter *) fighter)->costume = 1;
        ((Fighter *) fighter)->isDevil = 1;
    } else {
        ((Fighter *) fighter)->isDevil = 0;
    }
}

typedef struct { u8 a, b; } Pick;
extern Pick gArcadeOpponents[];
extern u8 gHeihachiOpponents[];
extern u8 gSubBosses[];
extern u8 gRivals[];
extern u8 *gOpponentOrders[];
extern u16 gFrameCount;

void SetupArcadeOpponents(s32 n) {
    u8 *t;
    s32 k;
    u16 r;
    Pick *out;
    s32 i;
    
    u8 more;

    if (n == 9) {
        out = gArcadeOpponents;
        for (i = 0; i < 9; i++, out++) {
            out->a = gHeihachiOpponents[i];
            out->b = 8;
        }
        return;
    }
    r = gFrameCount & 0x3FFF;
    i = r % 6u;
    t = gOpponentOrders[i];
    if (n < 8) {
        more = 1;
        do {
            u8 *p = t + 7;

            if (*p == n) {
                p = t + 6;
            }
            if (*p != gRivals[n]) {
                break;
            }
            r += 1 + r % 5;
            i = r % 6;
            t = gOpponentOrders[i];
        } while (more);
    }
    out = gArcadeOpponents;
    if (n < 8) {
        for (i = 0; i < 8; i++, t++) {
            if (n != *t) {
                out->a = *t;
                out++;
            }
        }
    } else {
        for (i = 0; i < 8; i++, t++) {
            if (*t != gSubBosses[n]) {
                out->a = *t;
                out++;
            }
        }
    }
    out->a = gSubBosses[n];
    (++out)->a = 9;
    k = n >= 8;
    out = gArcadeOpponents;
    for (i = 0; i < 9; i++, out++) {
        if (k >= 9) {
            k = 8;
        }
        out->b = k++;
    }
}

extern u8 gArcadeCpuLevels[];

u8 GetCpuLevel(s32 stage) {
    return gArcadeCpuLevels[stage * 2];
}


u8 GetArcadeOpponent(s32 stage) {
    if (stage > 8) {
        stage = 8;
    }
    return gArcadeOpponents[stage].a;
}

s32 IsSamePlayerClear();
extern s32 gUnlockBits;
extern s32 gClearedCharacters;
extern s32 gUnlockedCharacters;

void RecordClear(s32 character, s32 credits) {
    gClearedCharacters |= 1 << character;
    if (character < 8 && IsSamePlayerClear() != 0) {
        gUnlockedCharacters |= 1 << ((u8 *) &gUnlockBits)[character];
        if (credits == 1) {
            gUnlockedCharacters |= 0x200;
        }
    }
}

extern s32 gCharListOrder;
extern s8 gVersusCharCount;
extern u8 gVersusCharList;

void BuildVersusCharList(void) {
    u8 *list = &gVersusCharList;
    s8 count = 0;
    s32 i;

    for (i = 0; i < 17; i++) {
        u8 character = ((u8 *) &gCharListOrder)[i];

        if (1 << character & gUnlockedCharacters) {
            *list++ = character;
            count++;
        }
    }
    gVersusCharCount = count;
}


void AddVersusResult(s32 a, s32 b, s32 how) {
    switch (how) {
    case 1:
        IncrementCapped(&gVersusRecords[a].t[b].a);
        IncrementCapped(&gVersusTotals[a].a);
        break;
    case 0:
        IncrementCapped(&gVersusRecords[a].t[b].c);
        IncrementCapped(&gVersusTotals[a].c);
        break;
    case -1:
        IncrementCapped(&gVersusRecords[a].t[b].b);
        IncrementCapped(&gVersusTotals[a].b);
        break;
    }
    gVersusLastCharacter[a] = b;
}

void IncrementCapped(u16 *count) {
    s32 n = *count;

    n++;
    if (n > 999) {
        n = 999;
    }
    *count = n;
}

void ClearVersusRecords(void) {
    s32 i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 17; j++) {
            gVersusRecords[i].t[j].a = 0;
            gVersusRecords[i].t[j].b = 0;
            gVersusRecords[i].t[j].c = 0;
        }
        gVersusTotals[i].a = 0;
        gVersusTotals[i].b = 0;
        gVersusTotals[i].c = 0;
        gVersusLastCharacter[i] = 0xFF;
    }
}

extern u8 gVersusResultStep;

void InitVersusResult(void) {
    gVersusResultStep = 0;
}

extern u16 gPadPressed;
extern u16 gPadPressed2;
extern s32 gModeTimer;

s32 UpdateVersusResult(void) {
    switch (gVersusResultStep) {
    case 0:
        BuildVersusCharList();
        gModeTimer = 0;
        gVersusResultStep++;
        FadeOutBgm(0x10);
    case 1:
        gModeTimer += 10;
        if (gModeTimer < 0x100) {
            DrawFade(gModeTimer, 7);
        } else {
            gVersusResultStep++;
        }
        break;
    case 2:
        if ((gPadPressed | gPadPressed2) & 0x8F0) {
            PlaySystemSe(2, 0x16);
            gModeTimer = 0x100;
            gVersusResultStep++;
        }
        break;
    case 3:
        gModeTimer -= 0x10;
        DrawFade(gModeTimer, 7);
        if (gModeTimer == 0) {
            gVersusLastCharacter[0] = 0xFF;
            gVersusLastCharacter[1] = 0xFF;
            return 1;
        }
        break;
    }
    DrawVersusResult();
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gFighterModelTable);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gSubBosses);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gHeihachiOpponents);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gUnlockBits);

INCLUDE_RODATA("asm/nonmatchings/credits_rankings", gCharListOrder);
