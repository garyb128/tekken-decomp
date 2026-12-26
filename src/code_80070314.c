#include "common.h"
#include "fighter.h"

INCLUDE_RODATA("asm/nonmatchings/code_80070314", gVersusRowHeights);

INCLUDE_RODATA("asm/nonmatchings/code_80070314", gVersusResultX);

INCLUDE_RODATA("asm/nonmatchings/code_80070314", D_8001BF00);

extern u16 gFrameCount;
extern const char sVersus1P[];
extern const char sVersus2P[];
extern const char sWinsLosesDraws[];
extern const char sDrawsLosesWins[];
extern const char sVersusTotal[];
extern u8 gVersusRowHeights[];
extern const u16 gVersusResultX[][3];
extern char *gVersusCountFormats[];
extern s8 * gCharacterNames[];
extern u16 gVersusTotals[][3];
extern u16 gVersusRecords[][17][3];
extern u8 gVersusCharList[];
extern u8 gVersusCharCount;
extern u8 gVersusLastCharacter[];

void DrawVersusResult(void) {
    s32 i, j, c;
    s16 step;
    s32 v;
    char *s;
    u16 y, x;

    DrawMenuBackground();
    jprint2("%c%H%VRESULT", 1, 0xD0, 0xE);
    jprint2(sVersus1P, 0, 0x5A, 0xF);
    jprint2(sVersus2P, 0, 0x190, 0xF);
    jprint2(sWinsLosesDraws, 1, 0xC, 0x1A, 1, 2, 5);
    jprint2(sDrawsLosesWins, 1, 0x134, 0x1A, 5, 2, 1);
    jprint2(sVersusTotal, 6, 0xD8, 0x25);
    for (i = 0; i < 2; i++) {
        v = gVersusTotals[i][0];
        s = gVersusCountFormats[v < 100 ? 0 : 1];
        jprint2(s, 1, 1, gVersusResultX[i][0], 0x25, v);
        v = gVersusTotals[i][1];
        s = gVersusCountFormats[v < 100 ? 0 : 1];
        jprint2(s, 1, 2, gVersusResultX[i][1], 0x25, v);
        v = gVersusTotals[i][2];
        s = gVersusCountFormats[v < 100 ? 0 : 1];
        jprint2(s, 1, 5, gVersusResultX[i][2], 0x25, v);
    }
    x = 0xC8;
    y = 0x36;
    step = ((const u8 *) &gVersusRowHeights)[gVersusCharCount];
    for (i = 0; i < gVersusCharCount; i++) {
        c = gVersusCharList[i];
        jprint2(((char * *) &gCharacterNames)[c], 1, 0, x, y);
        for (j = 0; j < 2; j++) {
            if (gVersusLastCharacter[j] != c || (gFrameCount & 0x18)) {
                v = gVersusRecords[j][c][0];
                s = gVersusCountFormats[v < 100 ? 0 : 1];
                jprint2(s, 1, 1, gVersusResultX[j][0], y, v);
                v = gVersusRecords[j][c][1];
                s = gVersusCountFormats[v < 100 ? 0 : 1];
                jprint2(s, 1, 2, gVersusResultX[j][1], y, v);
                v = gVersusRecords[j][c][2];
                s = gVersusCountFormats[v < 100 ? 0 : 1];
                jprint2(s, 1, 5, gVersusResultX[j][2], y, v);
            }
        }
        y += step;
    }
}

extern s8 gVersusCursor;
extern s8 gVersusCursor2;
extern s8 gHandicapCursor;
extern s8 gHandicapCursor2;

void ResetVersusCursors(void) {
    gVersusCursor2 = 0;
    gVersusCursor = 0;
    gHandicapCursor2 = 3;
    gHandicapCursor = 3;
}

extern u8 gVersusStep;
extern s8 gVersusPlayerStep;
extern s8 gVersusPlayerStep2;
extern s8 gVersusPlayerScreen;
extern s8 gVersusPlayerScreen2;

void InitVersusSelect(void) {
    gVersusStep = 0;
    gVersusPlayerStep2 = 0;
    gVersusPlayerStep = 0;
    gVersusPlayerScreen2 = 0;
    gVersusPlayerScreen = 0;
}

extern s32 gModeTimer;

s32 UpdateVersusSelect(void) {
    switch (gVersusStep) {
    case 0:
        BuildVersusCharList();
        gVersusStep++;
        PlaySelectBgm();
        gModeTimer = 0;
    case 1:
        gModeTimer += 10;
        if (gModeTimer < 0x100) {
            DrawFade(gModeTimer, 7);
        } else {
            gVersusStep++;
        }
        break;
    case 2:
        if ((UpdateVersusPlayer(0) != 0) & (UpdateVersusPlayer(1) != 0)) {
            gModeTimer = 0x100;
            gVersusStep++;
            FadeOutBgm(0x10);
        }
        break;
    case 3:
        gModeTimer -= 0x10;
        DrawFade(gModeTimer, 7);
        if (gModeTimer == 0) {
            return 1;
        }
        break;
    }
    DrawVersusSelect();
    return 0;
}

s32 UpdateVersusPlayer(s32 i) {
    switch (((u8 *) &gVersusPlayerStep)[i]) {
    case 0:
        if (SelectVersusCharacter(i) != 0) {
            ((u8 *) &gVersusPlayerStep)[i]++;
        }
        break;
    case 1:
        if (SelectHandicap(i) != 0) {
            ((u8 *) &gVersusPlayerStep)[i]++;
        }
        break;
    case 2:
        return 1;
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/code_80070314", sVersus1P);

INCLUDE_RODATA("asm/nonmatchings/code_80070314", sVersus2P);

INCLUDE_RODATA("asm/nonmatchings/code_80070314", sWinsLosesDraws);

INCLUDE_RODATA("asm/nonmatchings/code_80070314", sDrawsLosesWins);

INCLUDE_RODATA("asm/nonmatchings/code_80070314", sVersusTotal);

INCLUDE_RODATA("asm/nonmatchings/code_80070314", gVersusSelectX);

INCLUDE_RODATA("asm/nonmatchings/code_80070314", D_8001BF80);

extern const u16 gVersusSelectX[][3];

void DrawVersusSelect(void) {
    s32 i, v;
    char *s;

    DrawMenuBackground();
    jprint2(sVersusTotal, 4, 0xD8, 0xE);
    jprint2(sVersus1P, 0, 0x5A, 0xF);
    jprint2(sVersus2P, 0, 0x190, 0xF);
    jprint2(sWinsLosesDraws, 1, 0xC, 0x1A, 1, 2, 5);
    jprint2(sDrawsLosesWins, 1, 0x134, 0x1A, 5, 2, 1);
    if (((u8 *) &gVersusPlayerScreen)[0] == 0 || ((u8 *) &gVersusPlayerScreen)[1] == 0) {
        jprint2("%c%h%vPLAYER\n\nSELECT", 6, 0xD, 7);
    }
    for (i = 0; i < 2; i++) {
        v = gVersusTotals[i][0];
        s = gVersusCountFormats[v < 100 ? 0 : 1];
        jprint2(s, 1, 1, gVersusSelectX[i][0], 0x25, v);
        v = gVersusTotals[i][1];
        s = gVersusCountFormats[v < 100 ? 0 : 1];
        jprint2(s, 1, 2, gVersusSelectX[i][1], 0x25, v);
        v = gVersusTotals[i][2];
        s = gVersusCountFormats[v < 100 ? 0 : 1];
        jprint2(s, 1, 5, gVersusSelectX[i][2], 0x25, v);
        switch (((u8 *) &gVersusPlayerScreen)[i]) {
        case 0:
            DrawVersusCharList(i);
            break;
        case 1:
            DrawHandicap(i);
            break;
        }
    }
}

extern u16 gPadRepeat[];
extern u16 gPadPressed[];
extern u8 gVersusCharCount;
extern u8 gVersusCharList[];
extern u8 gCharacters[];
extern u8 gIsCpu[];
extern u8 gCostumes[];

s32 SelectVersusCharacter(s32 n) {
    u32 held = gPadRepeat[n];
    u32 sel;
    s32 move;
    u16 trig;

    ((u8 *) &gVersusPlayerScreen)[n] = 0;
    sel = ((u8 *) &gVersusCursor)[n];
    move = ((held >> 14) & 1) - ((held >> 12) & 1);
    if (move != 0) {
        PlaySystemSe(2, 0x17);
    }
    if (sel + move < gVersusCharCount) {
        sel = sel + move;
    } else {
        s32 next = sel + 1;

        sel = gVersusCharCount - next;
    }
    ((u8 *) &gVersusCursor)[n] = sel;
    if (gPadPressed[n] & 0xF0) {
        gCharacters[n] = gVersusCharList[sel];
        trig = gPadPressed[n];
        gIsCpu[n] = 0;
        gCostumes[n] = (trig & 0x60) != 0;
        AssignCostume(n);
        CountCharacterUse(gCharacters[n]);
        PlaySystemSe(2, 0x16);
        return 1;
    }
    return 0;
}

extern u8 *gPrimPtr;
extern u32 *gOverlayOt;
extern u16 gScreenY;
extern u16 gVersusListX[];
extern u8 gVersusRowHeights[];
extern s8 *gCharacterNames[];

void DrawVersusCharList(s32 n) {
    TILE *p;
    u32 *ot;
    u32 i;
    s32 c, col;
    u16 x = gVersusListX[n];
    s16 h = gVersusRowHeights[gVersusCharCount];
    u16 y = 0x32;

    for (i = 0; i < gVersusCharCount; i++) {
        c = gVersusCharList[i];
        col = 4;
        if (((u8 *) &gVersusCursor)[n] == i) {
            col = 6;
        }
        jprint2(gCharacterNames[c], 0, col, x, y);
        y = y + h;
    }
    p = (TILE *) gPrimPtr;
    ot = gOverlayOt;
    x = gVersusListX[n] - 8;
    y = gScreenY + (((u8 *) &gVersusCursor)[n] * gVersusRowHeights[gVersusCharCount] + 0x31);
    setlen(p, 3);
    p->code = 0x60;
    p->r0 = 0x20;
    p->g0 = 0x40;
    p->b0 = 0xFF;
    p->x0 = x;
    p->y0 = y;
    p->w = 0xB0;
    p->h = 10;
    addPrim(ot + 4, p);
    p++;
    gPrimPtr = (u8 *) p;
}

s32 PlaySystemSe();
extern u16 gPadRepeat[];
extern u16 gPadPressed[];
extern u8 gHandicap[];

s32 SelectHandicap(s32 side) {
    u32 pad = gPadRepeat[side];
    s32 cursor, d;

    ((s8 *) &gVersusPlayerScreen)[side] = 1;
    cursor = ((u8 *) &gHandicapCursor)[side];
    d = (pad >> 13 & 1) - (pad >> 15);
    if (d != 0) {
        PlaySystemSe(2, 0x17);
    }
    if ((u32) (cursor + d) < 8) {
        cursor += d;
    }
    ((u8 *) &gHandicapCursor)[side] = cursor;
    if (gPadPressed[side] & 0xF0) {
        gHandicap[side] = cursor;
        PlaySystemSe(2, 0x16);
        return 1;
    }
    return 0;
}

extern s32 gHandicapNames[];
extern u16 gHandicapNameX[];
extern u16 gHandicapTitleX[];
extern u16 gHandicapX[];

void DrawHandicap(s32 side) {
    s32 x, y, k;
    u32 i;
    u16 c = gVersusCharList[((u8 *) &gVersusCursor)[side]];

    k = c;
    jprint(((s32 *) &gCharacterNames)[k], 1, 0, gHandicapNameX[side], 0x64);
    jprint2("%c%H%VHANDICAP", 0, gHandicapTitleX[side], 0xA0);
    y = 0xB4;
    x = gHandicapX[side];
    jprint2("%c%H%Vl        m", 7, x, y);
    x += 0x10;
    for (i = 0; i < 8; i++) {
        if (((u8 *) &gHandicapCursor)[side] < i) {
            k = 4;
        } else if (i < 2) {
            k = 0;
        } else if (i < 4) {
            k = 1;
        } else if (i < 6) {
            k = 2;
        } else {
            k = 3;
        }
        jprint2(gHandicapNames[k], 7, x & 0xFFFF, y & 0xFFFF);
        x += 0x10;
    }
}

s32 PlaySystemSe();

u32 MoveMenuCursor(u32 pos, u32 count, s32 step) {
    u32 to = pos + step;

    pos = to < count ? to : count - 1 - pos;
    if (step != 0) {
        PlaySystemSe(2, 0x17);
    }
    return pos;
}

void BuildKeyMap();
void CheckDevilUnlock();
extern u8 gOptionMenu;
extern u8 gCharacterChange;
extern u8 gStreakStyle;
extern u8 gEffectTintOn;
extern s32 gClearedCharacters;
extern u8 gBgmOption;
extern u8 D_80126348;
extern u8 gTimeOption;
extern u8 gStereoOption;
extern u8 gDifficulty;
extern u8 gRoundsOption;
extern u32 gUnlockedCharacters;
extern u8 gDevilUnlocked;

void InitOptions(void) {
    gOptionMenu = 0;
    D_80126348 = 0;
    gStereoOption = 1;
    gBgmOption = 0;
    gDifficulty = 1;
    gRoundsOption = 1;
    gTimeOption = 2;
    gStreakStyle = 0;
    gCharacterChange = 0;
    gEffectTintOn = 1;
    gDevilUnlocked = 0;
    gUnlockedCharacters = 0xFF;
    gClearedCharacters = 0;
    BuildKeyMap(0);
    BuildKeyMap(1);
    CheckDevilUnlock();
}

INCLUDE_RODATA("asm/nonmatchings/code_80070314", gButtonBits);

INCLUDE_RODATA("asm/nonmatchings/code_80070314", gFixedKeyBits);

extern s16 gModeStep;
extern s16 gGameMode;
extern u8 gOptionCursor[];
extern u8 gOptionSubCursor[];

s32 UpdateOptionMode(void) {
    s32 i;

    switch (gModeStep) {
    case 0:
        for (i = 0; i < 6; i++) {
            gOptionCursor[i] = 0;
            gOptionSubCursor[i] = 0;
        }
        gOptionMenu = 0;
        gModeStep++;
    case 1:
        switch (gOptionMenu) {
        case 2:
            UpdateRecordsMenu();
            break;
        case 0:
        case 1:
        case 3:
            UpdateOptionMenu();
            break;
        case 4:
            UpdateMemoryCardMenu();
            break;
        case 5:
            UpdateKeyConfig();
            break;
        case 6:
            gModeStep++;
            break;
        }
        break;
    case 2:
        gGameMode = 4;
        gModeStep = 0;
        break;
    }
    return 0;
}

extern u16 gPadHeld[];
typedef struct { u8 *dst; char *name; char **opts; u8 type, max, act, val, kind, p11[3]; } Item;
typedef struct { Item *items; char *title; s32 n; u8 *dst; u8 action, value; } Menu;
extern Menu gOptionMenus[];
extern s32 sMenuItemFormat[];
#define PUT(s, c, x, y) do { jprint2(s, c, x, y); } while (0)

/* Option menu: move the cursor, change the values and draw every line. */
void UpdateOptionMenu(void) {
    char buf[256];
    s16 c;
    s32 i;
    u8 val;
    s32 x;
    s32 xx;
    s32 yy;
    s32 col;
    s32 valcol;
    u32 pad;
    s32 d;
    s32 e;
    Menu *m;
    s32 v;
    pad = gPadRepeat[0];
    pad |= gPadRepeat[1];
    d = pad >> 15;
    d = (pad >> 13 & 1) - d;
    m = &gOptionMenus[gOptionMenu];
    gOptionCursor[gOptionMenu] = MoveMenuCursor(gOptionCursor[gOptionMenu], m->n, (pad >> 14 & 1) - (pad >> 12 & 1));
    c = gOptionCursor[gOptionMenu];
    switch (m->items[c].type) {
    case 0:
        break;
    case 1:
        *m->items[c].dst = MoveMenuCursor(*m->items[c].dst, m->items[c].max, d);
        break;
    }
    c = gOptionCursor[gOptionMenu];
    switch (m->items[c].act) {
    case 0:
        break;
    case 1:
        if ((gPadPressed[0] | gPadPressed[1]) & 0x40) {
            PlayVoiceSequence(*m->items[c].dst, 0, 1);
            PlaySystemSe(2, *m->items[c].dst);
        }
        break;
    case 2:
        if ((gPadPressed[0] | gPadPressed[1]) & 0x800) {
            *m->items[c].dst = m->items[c].val;
            PlaySystemSe(2, 0x17);
        }
        break;
    case 3:
        if ((gPadPressed[0] | gPadPressed[1]) & 0x800) {
            *m->items[c].dst = m->items[c].val;
            PlaySystemSe(2, 0x17);
        }
        if ((gPadHeld[0] | gPadHeld[1]) == 0x103 && (gPadPressed[0] | gPadPressed[1]) == 0x100) {
            gEffectTintOn = (gEffectTintOn + 1) & 1;
        }
        break;
    }
    switch (m->action) {
    case 0:
        break;
    case 1:
        if ((gPadPressed[0] | gPadPressed[1]) & 0xF0) {
            *m->dst = m->value;
            PlaySystemSe(2, 0x17);
        }
        break;
    case 2:
        if ((gPadPressed[0] | gPadPressed[1]) & 0x810) {
            *m->dst = m->value;
            PlaySystemSe(2, 0x17);
        }
        break;
    }
    if (m->title != 0) {
        jprint2(m->title, 10, 2);
    }
    if (gOptionMenu != 1) {
        x = 2;
        v = 5;
    } else {
        x = 2;
        v = 4;
    }
    for (i = 0, xx = x, yy = v; i < m->n; yy += 3, i++) {
        val = *m->items[i].dst;
        col = 4;
        if (i == gOptionCursor[gOptionMenu]) {
            col = 6;
        }
        valcol = 0;
        if (m->items[i].type != 0 && m->items[i].val == *m->items[i].dst) {
            valcol = 5;
            if (gEffectTintOn == 0) {
                valcol = 1;
            }
        }
        memcpy(buf, sMenuItemFormat, 7);
        strcat(buf, m->items[i].name);
        switch (m->items[i].kind) {
        case 0:
            break;
        case 1:
            PUT(buf, col, xx, yy);
            break;
        case 2:
            PUT(buf, col, xx, yy);
            jprint2(m->items[i].opts[val], valcol, xx + 4, yy + 1, val);
            break;
        case 3:
            PUT(buf, col, xx, yy);
            jprint2("%c%h%v%1d", valcol, xx + 4, yy + 1, val);
            break;
        case 4:
            PUT(buf, col, xx, yy);
            jprint2("%c%h%v%2d", valcol, xx + 4, yy + 1, val);
            break;
        case 5:
            PUT(buf, col, xx, yy);
            jprint2("%c%h%v%3d", valcol, xx + 4, yy + 1, val);
            break;
        }
    }
    i = gOptionCursor[gOptionMenu];
    DrawMenuCursor((s16) x, v + i * 3, strlen(m->items[i].name));
    DrawMenuHelp();
    DrawMenuBackground();
}

extern u16 gMenuScroll;
extern u16 gMenuBgScroll;

void DrawMenuBackground(void) {
    s32 i, j;
    u16 y;
    u16 v;
    s16 x;
    SPRT *s;
    u8 *p;
    u32 *ot;

    gMenuScroll -= gFrameCount & 1;
    gMenuBgScroll = 0;
    v = (gMenuScroll + 0x80) % 0x80;
    gMenuScroll = v;
    y = gScreenY + gMenuScroll - 0x80;
    p = gPrimPtr;
    ot = gOverlayOt;
    for (i = 0; i < 6; i++, y += 0x40) {
        x = gMenuBgScroll - 0x100;
        for (j = 0; j < 6; j++, x += 0x80) {
            if ((i + j) % 2 == 0) {
                u8 *q = p;

                s = (SPRT *) q;
                setlen(s, 4);
                s->code = 0x64;
                s->code |= 1;
                s->x0 = x;
                s->y0 = y;
                s->u0 = 0x80;
                s->v0 = 0xC0;
                s->w = 0x80;
                s->h = 0x40;
                s->clut = getClut(0x60, 0x1FF);
                addPrim(ot, p);
                s++;
                p = (u8 *) s;
            }
        }
    }
    y = gScreenY;
    setlen(p, 3);
    ((TILE *) p)->code = 0x60;
    ((TILE *) p)->r0 = 0;
    ((TILE *) p)->g0 = 0;
    ((TILE *) p)->b0 = 0x40;
    ((TILE *) p)->x0 = 0;
    ((TILE *) p)->y0 = y;
    ((TILE *) p)->w = 0x200;
    ((TILE *) p)->h = 0xF0;
    addPrim(ot, p);
    p += sizeof(TILE);
    SetDrawMode(p, 0, 1, getTPage(0, 0, 0x3C0, 0x100), 0);
    addPrim(ot, p);
    p += sizeof(DR_MODE);
    gPrimPtr = p;
}

extern s32 sMenuItemFormat[];

void UpdateRecordsMenu(void) {
    char buf[256];
    s32 i, x, y, col, d;
    Menu *m;

    d = ((gPadRepeat[0] | gPadRepeat[1]) >> 14 & 1) - ((gPadRepeat[0] | gPadRepeat[1]) >> 12 & 1);
    m = &gOptionMenus[gOptionMenu];
    if (gOptionCursor[gOptionMenu] == 0) {
        gOptionSubCursor[gOptionMenu] = MoveMenuCursor(gOptionSubCursor[gOptionMenu], 3, d);
        if ((gPadPressed[0] | gPadPressed[1]) & 0x800) {
            gOptionCursor[gOptionMenu] = 1;
            PlaySystemSe(2, 0x17);
        }
        if ((gPadPressed[0] | gPadPressed[1]) & 0xF0) {
            *m->dst = m->value;
            PlaySystemSe(2, 0x17);
        } else {
            if (m->title != 0) {
                y = 2;
                jprint2(m->title, 10, y);
            }
            for (i = 0, x = 4, y = 5; i < m->n; i++, y += 3) {
                col = 4;
                if (i == gOptionSubCursor[gOptionMenu]) {
                    col = 6;
                }
                memcpy(buf, sMenuItemFormat, 7);
                strcat(buf, m->items[i].name);
                jprint2(buf, col, x, y);
            }
            {
                s32 k = gOptionSubCursor[gOptionMenu];
                s32 l = strlen(m->items[k].name);

                y = 5;
                y += k * 3;
                DrawMenuCursor(4, y, l);
            }
            DrawMenuHelp();
        }
    } else {
        DrawRankingList(gOptionSubCursor[gOptionMenu]);
        if ((gPadPressed[0] | gPadPressed[1]) & 0xF0) {
            gOptionCursor[gOptionMenu] = 0;
            PlaySystemSe(2, 0x17);
        }
    }
    DrawMenuBackground();
}

typedef struct { s16 t, kind; } Me;

void UpdateMemoryCardMenu(void) {
    char buf[256];
    s32 i, x, y, col, d;
    Menu *m;
    u16 b;

    d = ((gPadRepeat[0] | gPadRepeat[1]) >> 14 & 1) - ((gPadRepeat[0] | gPadRepeat[1]) >> 12 & 1);
    m = &gOptionMenus[gOptionMenu];
    switch (gOptionCursor[gOptionMenu]) {
    case 0:
        gOptionSubCursor[gOptionMenu] = MoveMenuCursor(gOptionSubCursor[gOptionMenu], 2, d);
        b = gPadPressed[0] | gPadPressed[1];
        if (b & 0x800) {
            InitSaveScreen();
            InitLoadScreen();
            gOptionCursor[gOptionMenu] = gOptionSubCursor[gOptionMenu] + 1;
            PlaySystemSe(2, 0x17);
        } else if (b & 0xF0) {
            *m->dst = m->value;
            PlaySystemSe(2, 0x17);
        }
        DrawMenuHelp();
        break;
    case 1:
        if (UpdateSaveScreen() != 0) {
            gOptionCursor[gOptionMenu] = 0;
        }
        break;
    case 2:
        if (UpdateLoadScreen() != 0) {
            gOptionCursor[gOptionMenu] = 0;
        }
        break;
    }
    if (m->title != 0) {
        y = 2; jprint2(m->title, 10, y);
    }
    for (i = 0, x = 4, y = 5; i < m->n; i++, y += 3) {
        col = 4;
        if (i == gOptionSubCursor[gOptionMenu]) {
            col = 6;
        }
        memcpy(buf, sMenuItemFormat, 7);
        strcat(buf, m->items[i].name);
        jprint2(buf, col, x, y);
    }
    { s32 k = gOptionSubCursor[gOptionMenu]; s32 l = strlen(m->items[k].name); y = k * 3 + 5; DrawMenuCursor(4, y, l); }
    DrawMenuBackground();
}

extern u16 gKeyMaps[][16], gButtonBits[], gFixedKeyBits[];
extern u8 gKeyConfigType[], *gKeyConfigs[][3];

void BuildKeyMap(s32 n) {
    u16 *d = gKeyMaps[n];
    s32 i = gKeyConfigType[n];
    u8 *s = gKeyConfigs[n][i];

    for (i = 0; i < 8; i++) {
        *d++ = gButtonBits[*s++];
    }
    for (i = 0; i < 8; i++) {
        *d++ = gFixedKeyBits[i];
    }
}

extern u8 gCustomKeys[][8];
extern u8 gDefaultCustomKeys[];

void ResetCustomKeys(s32 n) {
    s32 i;

    for (i = 0; i < 8; i++) {
        gCustomKeys[n][i] = gDefaultCustomKeys[i];
    }
}

INCLUDE_RODATA("asm/nonmatchings/code_80070314", D_8001C2B4);

INCLUDE_RODATA("asm/nonmatchings/code_80070314", gKeyLabelUvs);

INCLUDE_RODATA("asm/nonmatchings/code_80070314", gKeyLabelPositions);

INCLUDE_RODATA("asm/nonmatchings/code_80070314", gKeyLabelLines);

INCLUDE_RODATA("asm/nonmatchings/code_80070314", D_8001C328);

extern u16 gPadHeld[];
extern u8 gPadTypes[];
extern u8 gKeyConfigButton[];
extern u16 gKeyConfigX[];
extern char *gKeyTypeNames[];

void UpdateKeyConfig(void) {
    s32 i, d, k;
    u16 x;
    u8 *p;
    s32 n;

    for (i = 0; i < 2; i++) {
        d = (gPadRepeat[i] >> 13 & 1) - (gPadRepeat[i] >> 15);
        if (gKeyConfigType[i] == 2) {
            switch ((u8) gPadHeld[i]) {
            case 0x80:
                k = 8;
                break;
            case 0x10:
                k = 5;
                break;
            case 4:
                k = 3;
                break;
            case 0x40:
                k = 7;
                break;
            case 8:
                k = 4;
                break;
            case 0x20:
                k = 6;
                break;
            case 2:
                k = 2;
                break;
            case 1:
                k = 1;
                break;
            case 0xF0:
                ResetCustomKeys(i);
                k = 0;
                break;
            default:
                k = 0;
                break;
            }
            gKeyConfigButton[i] = k;
        } else {
            gKeyConfigButton[i] = 0;
        }
        n = gKeyConfigButton[i];
        if (n == 0) {
            gKeyConfigType[i] = MoveMenuCursor(gKeyConfigType[i], 3, d);
        } else {
            n--;
            gCustomKeys[i][n] = MoveMenuCursor(gCustomKeys[i][n], 9, d);
        }
        if (gPadTypes[i] == 0x23) {
            gKeyConfigButton[i] = 0;
            gKeyConfigType[i] = 0;
        }
        x = gKeyConfigX[i];
        jprint2(gKeyTypeNames[gKeyConfigType[i]], gKeyConfigType[i] != 2 ? 6 : 3, x + 0x20, 0x10010);
        if (gKeyConfigType[i] == 2) {
            DrawImage(0, (u16) (x + 0x1C), 0x1C, 0xC8, 10, 0x280, 0x1AA, 2, 0x7F5F);
        }
        if (gPadTypes[i] == 0x23) {
            DrawPadImage(i, 1, x, 0xFFF8);
        } else {
            DrawKeyLabels(i, gKeyConfigButton[i], x, 0xFFF8);
            DrawPadImage(i, 0, x, 0xFFF8);
        }
    }
    if ((gPadPressed[0] | gPadPressed[1]) & 0x800) {
        gOptionMenu = 1;
        gKeyConfigButton[1] = 0;
        gKeyConfigButton[0] = 0;
        BuildKeyMap(0);
        BuildKeyMap(1);
        PlaySystemSe(2, 0x17);
    }
    jprint2("%f%c%h%vEXIT:PUSH START", 1, 5, 0x11, 0x1B);
    DrawMenuBackground();
}

void DrawPadImage(s32 a, s32 b, s32 x, s32 y) {
    u16 u, x1, y1;

    if (b == 0) {
        x1 = x + 0x74;
        y1 = y + 0x86;
        u = a * 8 + 0x100;
        DrawImage(0, (u16) x1, (u16) y1, 0x18, 8, 0x2B0, (u16) u, 2, 0x7F5C);
        DrawImage(0, (u16) (x + 0x20), (u16) (y + 0x60), 0xC0, 0x50, 0x280, 0x100, 2, 0x7F5C);
    } else {
        DrawImage(0, (u16) (x + 0x20), (u16) (y + 0x60), 0xC0, 0x50, 0x280, 0x150, 2, 0x7F5E);
    }
}

typedef struct { u16 x, y; } P2;
typedef struct { u16 x0, y0, x1, y1; } L2;
typedef struct { u8 u, v; } Uv;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1; } LINE_F2;
extern u8 *gKeyConfigs[][3];
extern const Uv gKeyLabelUvs[];
extern const P2 gKeyLabelPositions[];
extern const L2 gKeyLabelLines[];

void DrawKeyLabels(side, sel, x, y) s32 side; s32 sel; u16 x; u16 y; {
    s32 i, k, c;
    u16 t;
    u16 lum;
    u16 code;
    u16 x0, y0, x1, y1, clut;
    u8 c1, c2;
    SPRT *p;
    u32 *ot;

    y += gScreenY;
    c = (gFrameCount << 3) & 0xFF;
    p = (SPRT *) gPrimPtr;
    ot = gOverlayOt + 2;
    t = c;
    sel--;
    if ((u32) t >= 0x80) {
        t = 0x100 - c;
    }
    lum = t;
    c1 = lum + 0x40;
    c2 = lum + 0x20;
    clut = 0x7F5D;
    for (i = 0; i < 8; i++) {
        c = gKeyConfigs[side][gKeyConfigType[side]][i];
        if (c < 8 || sel == i) {
            x0 = x + gKeyLabelPositions[i].x;
            y0 = y + gKeyLabelPositions[i].y;
            if (sel == i) {
                p->r0 = c1;
                p->g0 = c1;
                p->b0 = c1;
            } else {
                p->r0 = 0x80;
                p->g0 = 0x80;
                p->b0 = 0x80;
            }
            setlen(p, 4);
            p->code = 0x64;
            p->w = 0x3C;
            p->x0 = x0;
            p->y0 = y0;
            p->h = 0x12;
            p->u0 = gKeyLabelUvs[c].u;
            p->v0 = gKeyLabelUvs[c].v;
            p->clut = clut;
            addPrim(ot, p);
            p++;
            x0 = x + gKeyLabelLines[i].x0;
            y0 = y + gKeyLabelLines[i].y0;
            x1 = x + gKeyLabelLines[i].x1;
            y1 = y + gKeyLabelLines[i].y1;
            for (k = 0; k < 2; k++) {
                if (sel == i) {
                    p->r0 = 0xA0 - c2;
                    p->g0 = c2;
                    p->b0 = c2;
                } else {
                    p->r0 = 0;
                    p->g0 = 0xA0;
                    p->b0 = 0xA0;
                }
                code = 0x40;
                if (1) {
                    code = 0x42;
                }
                setlen(p, 3);
                p->code = code;
                ((LINE_F2 *) p)->x0 = x0 + k;
                ((LINE_F2 *) p)->y0 = y0;
                ((LINE_F2 *) p)->x1 = x1 + k;
                ((LINE_F2 *) p)->y1 = y1;
                addPrim(ot, p);
                p++;
            }
        }
    }
    SetDrawMode(p, 0, 1, getTPage(0, 1, 0x2C0, 0x100), 0);
    addPrim(ot, p);
    p = (SPRT *) ((DR_MODE *) p + 1);
    gPrimPtr = (u8 *) p;
}

s32 jprint2();

void DrawMenuHelp(void) {
    if (gOptionMenu != 1) {
        jprint2("%h%v%cENTER%c: PUSH START", 4, 0x19, 5, 0);
    }
    jprint2("%h%v%cEXIT %c: PUSH c,d,e OR f", 4, 0x1B, 6, 0);
}

INCLUDE_RODATA("asm/nonmatchings/code_80070314", D_8001C3B8);

void DrawMenuCursor(x, y, n) u16 x; u16 y; u32 n; {
    TILE *p;
    u32 *ot;
    u16 w;

    x = x * 16 - 8;
    y = gScreenY + (y * 8 - 1);
    n++;
    w = n * 16;
    p = (TILE *) gPrimPtr;
    ot = gOverlayOt;
    setlen(p, 3);
    p->code = 0x60;
    p->r0 = 0x20;
    p->g0 = 0x40;
    p->b0 = 0xFF;
    p->x0 = x;
    p->y0 = y;
    p->w = w;
    p->h = 9;
    addPrim((u32 *) ((u8 *) ot + 0x10), p);
    p++;
    gPrimPtr = (u8 *) p;

}

extern s32 gBootValue4;
extern u32 gBootValue3;
extern s32 gBootValue2;

void CheckDevilUnlock(s32 mode) {
    s32 unlock = 0;

    if ((u32) gBootValue3 < 2 && gBootValue4 == 0 && gBootValue2 != 0) {
        unlock = 1;
    }
    gDevilUnlocked |= unlock;
}

typedef struct { s32 used, unk4; } Slot8;
extern Slot8 gVoiceSlots[8];

Slot8 *FindFreeVoiceSlot(void) {
    Slot8 *slot = gVoiceSlots;
    s32 i;

    for (i = 0; i < 8; i++, slot++) {
        if (slot->used == 0) {
            return slot;
        }
    }
    return (Slot8 *) -1;
}

typedef struct { u8 *p; u8 a, pad, b, c; } Seq72;

s32 ReadVoiceStep(Seq72 *s) {
    u8 *p = s->p;

    if (*p == 0xFF) {
        s->p = 0;
        return 1;
    }
    s->a = p[0];
    s->b = p[1];
    s->c = p[2];
    p += 3;
    s->p = p;
    return 0;
}

Slot8 *FindFreeVoiceSlot();
s32 ReadVoiceStep();
extern s32 gVoiceSequences[];

s32 PlayVoiceSequence(s32 id, s32 player, s32 flag) {
    Seq72 *slot = FindFreeVoiceSlot();

    if (slot == (Seq72 *) -1) {
        return 1;
    }
    slot->p = gVoiceSequences[id];
    slot->pad = (player & 0xF) | ((flag & 1) << 4);
    ReadVoiceStep(slot);
    return 0;
}

extern Slot8 gVoiceSlots[8];

void ClearVoiceSequences(void) {
    s32 *slot = &gVoiceSlots;
    s32 i;

    for (i = 0; i < 8; i++) {
        *slot = 0;
        slot += 2;
    }
}

typedef struct { u8 *p; u8 delay; u8 flags; u8 b, c; } Seq;

void UpdateVoiceSequences(void) {
    Seq *s = (Seq *) &gVoiceSlots;
    s32 i;

    for (i = 0; i < 8; i++, s++) {
        if (s->p != 0) {
            if (s->delay != 0) {
                s->delay += 255;
            } else {
                u8 on = s->flags >> 4 & 1;
                s32 ch = s->flags & 0xF;
                s32 b = s->b;
                s32 c = s->c;

                if (on) {
                    if (b != 6) {
                        PlaySystemSe(b, c, ch);
                    } else {
                        StartSe(6, c, ch);
                    }
                } else {
                    if (b != 6) {
                        PlayRecordedSe(b, c, ch);
                    } else {
                        PlayFighterSe(6, c, ch);
                    }
                }
                ReadVoiceStep(s);
            }
        }
    }
}

void func_80072F00(void) {
}

void CopyKeyConfig(u8 *toType, u8 *fromType, u8 *toKeys, u8 *fromKeys) {
    s32 i, j;

    for (i = 0; i < 2; i++) {
        *toType = *fromType;
        for (j = 0; j < 8; j++) {
            toKeys[j] = fromKeys[j];
        }
        fromKeys += 8;
        toKeys += 8;
        toType++;
        fromType++;
    }
}

typedef struct { s32 time; u16 character, rounds; u8 name0, name1, name2, pB; } RankEntry;

void CopyRanking(RankEntry *to, RankEntry *from) {
    s32 i;

    for (i = 0; i < 16; to++, from++, i++) {
        to->time = from->time;
        to->character = from->character;
        to->rounds = from->rounds;
        to->name0 = from->name0;
        to->name1 = from->name1;
        to->name2 = from->name2;
        to->pB = from->pB;
    }
}

void CopyCharacterUse(s32 *to, s32 *from) {
    s32 i;

    for (i = 0; i < 17; i++) {
        *to++ = *from++;
    }
}

extern s32 gSaveIcon;

s32 *GetSaveIcon(void) {
    return &gSaveIcon;
}

extern u8 gHiddenCharacterBits[8];

s32 CountHiddenCharacters(void) {
    s32 count = 0;
    s32 flags = gUnlockedCharacters;
    u8 *bit = gHiddenCharacterBits;
    s32 one = 1;
    s32 i;

    for (i = 7; i >= 0; i--, bit++) {
        if (flags & (one << *bit)) {
            count++;
        }
    }
    return count;
}

s32 CountHiddenCharacters();
s32 strcat();
s32 strcpy();
extern s32 sSaveTitleNew;
extern s32 sSaveTitleTekken;
extern s32 sSaveTitleSelect;
extern s32 *gSaveTitleCounts;
extern s32 sSaveTitleBosses;
extern s32 sSaveTitleBoss;
extern s32 sSaveTitleHeihachi;
extern s32 sSaveTitleAnd;
extern s32 sSaveTitleDot;

void MakeSaveTitle(s8 *title) {
    s32 hidden = CountHiddenCharacters();
    s32 devil = gDevilUnlocked;
    u32 heihachi = gUnlockedCharacters >> 9;

    heihachi &= 1;
    if (hidden == 0 && heihachi == 0) {
        strcpy(title, &sSaveTitleNew);
        return;
    }
    *title = 0;
    if (heihachi == 0 || (hidden == 8 && devil != 0)) {
        strcat(title, &sSaveTitleTekken);
    }
    strcat(title, &sSaveTitleSelect);
    if (hidden == 8 && heihachi != 0 && devil != 0) {
        strcat(title, gSaveTitleCounts);
        strcat(title, &sSaveTitleBosses);
    } else {
        if (hidden != 0) {
            strcat(title, (&gSaveTitleCounts)[hidden]);
            if (hidden < 2) {
                strcat(title, &sSaveTitleBoss);
            } else {
                strcat(title, &sSaveTitleBosses);
            }
            if (heihachi != 0) {
                strcat(title, &sSaveTitleAnd);
            }
        }
        if (heihachi != 0) {
            strcat(title, &sSaveTitleHeihachi);
        }
    }
    strcat(title, &sSaveTitleDot);
}

void MakeSaveHeader(u8 *h, char *name, u8 *icon) {
    s32 unused[2];
    s32 *s, *d;
    s32 i, j, k;

    h[0] = 'S';
    h[1] = 'C';
    h[2] = 0x13;
    h[3] = 1;
    strcpy(h + 4, name);
    s = (s32 *) (icon + 0x14);
    d = (s32 *) (h + 0x60);
    for (i = 0; i < 8; i++) {
        *d++ = *s++;
    }
    d = (s32 *) (h + 0x80);
    for (k = 0; k < 3; k++) {
        s = (s32 *) (icon + (k * 8 + 0x40));
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 2; j++) {
                *d++ = *s++;
            }
            s += 4;
        }
    }
}

typedef struct { s8 text[6]; } Device;
extern Device gCardDevice;
extern s8 gSaveFileName[];

void GetSavePath(Device *path) {
    *path = gCardDevice;
    strcat(path, gSaveFileName);
}

extern u8 gKeyConfigType[], *gKeyConfigs[][3];
extern s32 gCharacterUse;
extern s32 gTimeRanking;
extern s32 gStreakRanking;

void PackSave(void *save) {
    ((u8 *) save)[0] = D_80126348;
    ((u8 *) save)[1] = gStereoOption;
    ((u8 *) save)[2] = gBgmOption;
    ((u8 *) save)[3] = gDifficulty;
    ((u8 *) save)[4] = gRoundsOption;
    ((u8 *) save)[5] = gTimeOption;
    ((u8 *) save)[6] = gStreakStyle;
    ((u8 *) save)[7] = gCharacterChange;
    ((u8 *) save)[8] = gEffectTintOn;
    ((s32 *) save)[3] = gUnlockedCharacters;
    ((s32 *) save)[4] = gClearedCharacters;
    ((u8 *) save)[0x14] = gDevilUnlocked;
    ((s32 (*)()) CopyKeyConfig)((s8 *) save + 0x15, &gKeyConfigType, (s8 *) save + 0x17, &gCustomKeys);
    ((s32 (*)()) CopyRanking)((s8 *) save + 0x28, &gTimeRanking);
    ((s32 (*)()) CopyRanking)((s8 *) save + 0xE8, &gStreakRanking);
    ((s32 (*)()) CopyCharacterUse)((s8 *) save + 0x1A8, &gCharacterUse);
}

typedef struct { u8 opt[9]; s32 c, d; u8 e; u8 snd[2], key[17]; u8 rank[2][0xC0]; u8 last[4]; } Save;

void UnpackSave(Save *s) {
    u8 mode;

    D_80126348 = s->opt[0];
    gStereoOption = s->opt[1];
    gBgmOption = s->opt[2];
    gDifficulty = s->opt[3];
    gRoundsOption = s->opt[4];
    gTimeOption = s->opt[5];
    gStreakStyle = s->opt[6];
    gCharacterChange = s->opt[7];
    mode = s->opt[8];
    gEffectTintOn = mode;
    gUnlockedCharacters = s->c;
    gClearedCharacters = s->d;
    gDevilUnlocked = s->e;
    CheckDevilUnlock(mode);
    CopyKeyConfig((s32 *) &gKeyConfigType, s->snd, (s32 *) &gCustomKeys, s->key);
    BuildKeyMap(0);
    BuildKeyMap(1);
    CopyRanking((s32 *) &gTimeRanking, s->rank[0]);
    CopyRanking((s32 *) &gStreakRanking, s->rank[1]);
    CopyCharacterUse((s32 *) &gCharacterUse, s->last);
}

INCLUDE_RODATA("asm/nonmatchings/code_80070314", gSaveIcon);

void DrawCardMessage(char *a, s32 b) {
    char buf[0x100] = "%c%h%v";

    strcat(buf, a);
    jprint2(buf, b, 7, 0x16);
}

s32 close();
void MakeSaveHeader();
void PackSave();
s32 open();
s32 write();

s32 WriteSaveFile(s32 path, s32 header, s32 headerSize, s32 save, s32 saveSize) {
    s32 title[32];
    s32 icon, fd;

    icon = ((s32 (*)()) GetSaveIcon)();
    ((s32 (*)()) MakeSaveTitle)(title);
    MakeSaveHeader(header, title, icon);
    PackSave(save);
    if ((fd = open(path, 2)) < 0 && (fd = open(path, 0x10202)) < 0) {
        return 4;
    }
    if (write(fd, header, headerSize) == headerSize && write(fd, save, saveSize) == saveSize) {
        close(fd);
        return 0;
    }
    close(fd);
    return 1;
}

s32 firstfile();
void GetSavePath();
s32 WriteSaveFile();
s32 CheckCard();
extern s32 sAllSaveFiles;

void SaveGame(void) {
    s32 path[10];
    s32 header[128];
    s32 save[128];
    s32 sp440[10];

    if ((firstfile(&sAllSaveFiles, sp440) != 0) || (CheckCard(0) == 0)) {
        GetSavePath(path);
        WriteSaveFile(path, header, 0x200, save, 0x200);
    }
}

s32 format();

s32 FormatCardIfNeeded(s32 card) {
    s32 formatted = 0;
    s32 status, again;

    for (;;) {
        status = CheckCard(0);
        if (status == 0) {
            return 0;
        }
        if (status != 3) {
            return status;
        }
        again = formatted != 0;
        if (again) {
            return 3;
        }
        format(&gCardDevice);
        formatted++;
    }
}

void UnpackSave();
s32 read();

s32 LoadGame(s32 unused) {
    s32 path[10];
    s32 header[128];
    s32 save[128];
    s32 fd, status;

    GetSavePath(path);
    fd = open(path, 1);
    if (fd < 0) {
        status = CheckCard(0);
        if (status != 0) {
            return status;
        }
    }
    if (read(fd, header, 0x200) == 0x200 && read(fd, save, 0x200) == 0x200) {
        close(fd);
        UnpackSave(save);
        return 0;
    }
    close(fd);
    return 1;
}

extern u8 gCardScreenState;

void InitLoadScreen(void) {
    gCardScreenState = 0;
}

void DrawCardMessage();
s32 LoadGame();
extern u8 gCardLoaded;
extern u16 gPadPressed[];
extern u16 gPadPressed2;

/* memory card: load screen. Returns 1 when the player leaves it. */
s32 UpdateLoadScreen(void) {
    if (gCardScreenState == 0) {
        if ((gPadPressed[0] | gPadPressed2) & 0xF0) {
            PlaySystemSe(2, 0x17);
            return 1;
        }
        if ((gPadPressed[0] | gPadPressed2) & 0x800) {
            s32 r = LoadGame(0);
            gCardLoaded = r == 0;
            gCardScreenState = r + 1;
            PlaySystemSe(2, 0x17);
        }
        jprint2("%h%v%cLOAD  %c: PUSH START", 4, 0x19, 1, 0);
        jprint2("%h%v%cCANCEL%c: PUSH c,d,e OR f", 4, 0x1B, 6, 0);
        return 0;
    }
    if (((gPadPressed[0] | gPadPressed2) & 0xF0) || ((gPadPressed[0] | gPadPressed2) & 0x800)) {
        PlaySystemSe(2, 0x17);
        return 1;
    }
    switch (gCardScreenState) {
    case 1: DrawCardMessage("     LOAD OK!     ", 5); break;
    case 2: DrawCardMessage("    LOAD ERROR!   ", 1); break;
    case 3: DrawCardMessage("  NO MEMORY CARD! ", 1); break;
    case 4: DrawCardMessage("    LOAD ERROR!   ", 1); break;
    case 5: DrawCardMessage("   CARD IS FULL!  ", 6); break;
    default: DrawCardMessage("SOMETHING MESSAGE ", 4); break;
    }
    return 0;
}

void InitSaveScreen(void) {
    gCardScreenState = 0;
}

s32 FormatCardIfNeeded();

/* memory card: save screen. Returns 1 when the player leaves it. */
s32 UpdateSaveScreen(void) {
    s32 r;
    if (gCardScreenState == 0) {
        if ((gPadPressed[0] | gPadPressed2) & 0xF0) {
            PlaySystemSe(2, 0x17);
            return 1;
        }
        if ((gPadPressed[0] | gPadPressed2) & 0x800) {
            r = ((s32 (*)()) SaveGame)(0);
            gCardLoaded = r == 0;
            gCardScreenState = r + 1;
            PlaySystemSe(2, 0x17);
        }
        jprint2("%h%v%cSAVE  %c: PUSH START", 4, 0x19, 1, 0);
        jprint2("%h%v%cCANCEL%c: PUSH c,d,e OR f", 4, 0x1B, 6, 0);
    } else if (gCardScreenState == 4) {
        if ((gPadPressed[0] | gPadPressed2) & 0xF0) {
            PlaySystemSe(2, 0x17);
            return 1;
        }
        if ((gPadPressed[0] | gPadPressed2) & 0x800) {
            r = FormatCardIfNeeded(0);
            if (r == 0) r = ((s32 (*)()) SaveGame)(0);
            gCardLoaded = r == 0;
            gCardScreenState = r + 1;
            PlaySystemSe(2, 0x17);
        }
        jprint2("%h%v%cINITIALIZE MEMORY CARD?", 4, 0x14, 3);
        jprint2("%h%v%c  YES %c: PUSH START", 4, 0x19, 1, 0);
        jprint2("%h%v%c   NO %c: PUSH c,d,e OR f", 4, 0x1B, 6, 0);
    } else {
        if (((gPadPressed[0] | gPadPressed2) & 0xF0) || ((gPadPressed[0] | gPadPressed2) & 0x800)) {
            PlaySystemSe(2, 0x17);
            return 1;
        }
        switch (gCardScreenState) {
        case 1: DrawCardMessage("     SAVE OK!     ", 5); break;
        case 2: DrawCardMessage("    SAVE ERROR!   ", 1); break;
        case 3: DrawCardMessage("  NO MEMORY CARD! ", 1); break;
        case 4: DrawCardMessage("    SAVE ERROR!   ", 1); break;
        case 5: DrawCardMessage("   CARD IS FULL!  ", 6); break;
        default: DrawCardMessage("SOMETHING MESSAGE ", 4); break;
        }
    }
    return 0;
}

s32 ChangeClearPAD();
s32 InitCARD();
s32 StartCARD();
s32 VSync();
s32 _bu_init();
s32 LoadGame();
extern u8 gCardLoaded;

void InitMemoryCard(void) {
    VSync(0);
    InitCARD(1);
    StartCARD();
    ChangeClearPAD(0);
    _bu_init();
    gCardLoaded = LoadGame(0) == 0;
}

void AutoSave(void) {
    if (gCardLoaded != 0) {
        VSync(0);
        gCardLoaded = ((s32 (*)()) SaveGame)(0) == 0;
    }
}

s32 _card_clear();
s32 _card_load();
void OpenCardEvents();
void CloseCardEvents();
void ClearCardSwEvents();
void ClearCardHwEvents();
s32 WaitCardSwEvent();
s32 WaitCardHwEvent();

s32 CheckCard(s32 card) {
    s32 result;

    OpenCardEvents();
    ClearCardHwEvents();
    do {

    } while (_card_clear(card & 0xFF) == 0);
    WaitCardHwEvent();
    ClearCardSwEvents();
    _card_load(card & 0xFF);
    result = WaitCardSwEvent();
    CloseCardEvents();
    return result;
}

s32 EnableEvent();
s32 EnterCriticalSection();
s32 ExitCriticalSection();
s32 OpenEvent();
extern s32 gCardSwIoeEvent;
extern s32 gCardSwErrorEvent;
extern s32 gCardSwTimeoutEvent;
extern s32 gCardSwNewEvent;
extern s32 gCardHwIoeEvent;
extern s32 gCardHwErrorEvent;
extern s32 gCardHwTimeoutEvent;
extern s32 gCardHwNewEvent;

void OpenCardEvents(void) {
    EnterCriticalSection();
    gCardSwIoeEvent = OpenEvent(0xF4000001, 4, 0x2000, 0);
    gCardSwErrorEvent = OpenEvent(0xF4000001, 0x8000, 0x2000, 0);
    gCardSwTimeoutEvent = OpenEvent(0xF4000001, 0x100, 0x2000, 0);
    gCardSwNewEvent = OpenEvent(0xF4000001, 0x2000, 0x2000, 0);
    gCardHwIoeEvent = OpenEvent(0xF0000011, 4, 0x2000, 0);
    gCardHwErrorEvent = OpenEvent(0xF0000011, 0x8000, 0x2000, 0);
    gCardHwTimeoutEvent = OpenEvent(0xF0000011, 0x100, 0x2000, 0);
    gCardHwNewEvent = OpenEvent(0xF0000011, 0x2000, 0x2000, 0);
    EnableEvent(gCardSwIoeEvent);
    EnableEvent(gCardSwErrorEvent);
    EnableEvent(gCardSwTimeoutEvent);
    EnableEvent(gCardSwNewEvent);
    EnableEvent(gCardHwIoeEvent);
    EnableEvent(gCardHwErrorEvent);
    EnableEvent(gCardHwTimeoutEvent);
    EnableEvent(gCardHwNewEvent);
    ExitCriticalSection();
}

s32 CloseEvent();

void CloseCardEvents(void) {
    CloseEvent(gCardSwIoeEvent);
    CloseEvent(gCardSwErrorEvent);
    CloseEvent(gCardSwTimeoutEvent);
    CloseEvent(gCardSwNewEvent);
    CloseEvent(gCardHwIoeEvent);
    CloseEvent(gCardHwErrorEvent);
    CloseEvent(gCardHwTimeoutEvent);
    CloseEvent(gCardHwNewEvent);
}

s32 TestEvent();

void ClearCardSwEvents(void) {
    TestEvent(gCardSwIoeEvent);
    TestEvent(gCardSwErrorEvent);
    TestEvent(gCardSwTimeoutEvent);
    TestEvent(gCardSwNewEvent);
}

void ClearCardHwEvents(void) {
    TestEvent(gCardHwIoeEvent);
    TestEvent(gCardHwErrorEvent);
    TestEvent(gCardHwTimeoutEvent);
    TestEvent(gCardHwNewEvent);
}

extern s32 gCardSwIoeEvent, gCardSwErrorEvent, gCardSwTimeoutEvent, gCardSwNewEvent;

s32 WaitCardSwEvent(void) {
    for (;;) {
        if (TestEvent(gCardSwIoeEvent) == 1) {
            return 0;
        }
        if (TestEvent(gCardSwErrorEvent) == 1) {
            return 1;
        }
        if (TestEvent(gCardSwTimeoutEvent) == 1) {
            return 2;
        }
        if (TestEvent(gCardSwNewEvent) == 1) {
            return 3;
        }
    }
}

extern s32 gCardHwIoeEvent, gCardHwErrorEvent, gCardHwTimeoutEvent, gCardHwNewEvent;

s32 WaitCardHwEvent(void) {
    for (;;) {
        if (TestEvent(gCardHwIoeEvent) == 1) {
            return 0;
        }
        if (TestEvent(gCardHwErrorEvent) == 1) {
            return 1;
        }
        if (TestEvent(gCardHwTimeoutEvent) == 1) {
            return 2;
        }
        if (TestEvent(gCardHwNewEvent) == 1) {
            return 3;
        }
    }
}

s32 GPU_cw();

void SendGpuCommand(s32 value) {
    GPU_cw(value & 0xFFFFFF);
}

typedef s32 (*Func)();
/* PsyQ libgpu: the driver functions for this GPU version */
typedef struct {
    char *version;
    Func addque, addque2, clr, ctl, cwb, cwc, drs, dws, exeque, getctl, otc, param, reset, status, sync;
} Gpu;
extern Gpu *gGpuDriver;
extern s32 gGraphType;
extern s32 gGraphReverse;

s32 ResetGraph(s32 mode) {
    switch (mode & 3) {
    case 0:
        func_8008AD38();
        func_8008AD98(2, gGpuDriver->exeque);
        SendGpuCommand(gGpuDriver);
        gGraphType = gGpuDriver->reset(0);
        break;
    case 1:
    case 2:
        gGraphType = gGpuDriver->reset(1);
        break;
    case 3:
        gGraphType = gGpuDriver->reset(1);
        func_8008AD98(2, gGpuDriver->exeque);
        break;
    default:
        return -1;
    }
    gGpuDriver->ctl(gGpuDriver->getctl(8) | (gGraphReverse ? 0x08000080 : 0x08000000));
    if (mode & 8) {
        gGraphType = 2;
        gGpuDriver->ctl(gGraphReverse ? 0x20000501 : 0x20000504);
    }
}

s32 SetGraphReverse(s32 mode) {
    s32 old = gGraphReverse;

    gGraphReverse = mode;
    gGpuDriver->ctl(gGpuDriver->getctl(8) | (gGraphReverse ? 0x08000080 : 0x08000000));
    if (gGraphType == 2) {
        gGpuDriver->ctl(gGraphReverse ? 0x20000501 : 0x20000504);
    }
    return old;
}

extern s32 (*GPU_printf)();
extern s32 gGraphDebug;
extern s32 gGraphType;
extern s32 gGraphReverse;

s32 SetGraphDebug(s32 level) {
    s32 graphDebug;

    graphDebug = gGraphDebug;
    gGraphDebug = level;
    if (level != 0) {
        GPU_printf("SetGraphDebug:level:%d,type:%d reverse:%d\n", level, gGraphType, gGraphReverse);
    }
    return graphDebug;
}

s32 GetGraphType(void) {
    return gGraphType;
}

s32 GetGraphDebug(void) {
    return gGraphDebug;
}

extern s32 (*gDrawSyncCallback)();

s32 DrawSyncCallback(s32 callback) {
    s32 drawSyncCallback;

    drawSyncCallback = gDrawSyncCallback;
    gDrawSyncCallback = callback;
    return drawSyncCallback;
}

extern Gpu *gGpuDriver;

void SetDispMask(s32 on) {
    gGpuDriver->ctl(on ? 0x03000000 : 0x03000001);
}

void DrawSync(void) {
    gGpuDriver->sync();
}

void ClearImage(s32 rect, u8 r, u8 g, u8 b) {
    gGpuDriver->addque2(gGpuDriver->clr, rect, 8, b << 16 | g << 8 | r);
}

void LoadImage(s32 rect, s32 data) {
    gGpuDriver->addque2(gGpuDriver->dws, rect, 8, data);
}

void StoreImage(s32 rect, s32 data) {
    gGpuDriver->addque2(gGpuDriver->drs, rect, 8, data);
}

void MoveImage(s32 *rect, s32 x, s32 y) {
    s32 packet[6];
    packet[0] = 0x04FFFFFF;
    packet[1] = 0x80000000;
    packet[2] = rect[0];
    packet[3] = (y << 0x10) | (x & 0xFFFF);
    packet[4] = rect[1];
    gGpuDriver->addque2(gGpuDriver->cwc, packet, 0x14, 0);
}

s32 *ClearOTag(s32 *ot, s32 n) {
    while (--n) {
        ((P_TAG *) ot)->len = 0;
        ((P_TAG *) ot)->addr = (u32) (ot + 1);
        ot++;
    }
    *ot = 0xFFFFFF;
    return ot;
}

s32 ClearOTagR(s32 ot, s32 n) {
    gGpuDriver->otc(ot, n);
    return ot;
}

s32 CheckPrim();

void DrawPrim(P_TAG *prim) {
    u8 len = prim->len;

    if (gGraphDebug != 0) {
        CheckPrim("DrawPrim", prim);
    }
    gGpuDriver->sync(0);
    gGpuDriver->cwb(prim + 1, len);
}

s32 DrawOTagIO();

void DrawOTag(s32 ot) {
    if (gGraphDebug != 0) {
        DrawOTagIO(ot);
        return;
    }
    gGpuDriver->addque(gGpuDriver->cwc, ot, 0);
}

typedef struct { s32 a[0x17]; } DRAWENV;
extern DRAWENV gCurrentDrawEnv;

DRAWENV *PutDrawEnv(DRAWENV *env) {
    SetDrawEnv(&env->a[7], env);
    env->a[7] |= 0xFFFFFF;
    gGpuDriver->addque(gGpuDriver->cwc, &env->a[7], 0);
    gCurrentDrawEnv = *env;
    return env;
}


DRAWENV *GetDrawEnv(DRAWENV *env) {
    *env = gCurrentDrawEnv;
    return env;
}

typedef struct { RECT disp, screen; u8 isinter, isrgb24, pad0, pad1; } DISPENV;
extern DISPENV gCurrentDispEnv;

DISPENV *PutDispEnv(DISPENV *env) {
    s32 mode = 0x08000000;
    u32 cmd;
    s32 t, v;
    s16 w;
    s32 h0, h1, v0, v1;

    if (gGraphType) {
        cmd = ((env->disp.y & 0xFFF) << 12 | (get_dx(env) & 0xFFF)) | 0x05000000;
    } else {
        cmd = ((env->disp.y & 0x1FF) << 10 | (env->disp.x & 0x3FF)) | 0x05000000;
    }
    gGpuDriver->ctl(cmd);
    h0 = env->screen.x * 10 + 0x260;
    v0 = env->screen.y + 0x10;
    h1 = h0 + (env->screen.w ? env->screen.w * 10 : 0xA00);
    v1 = v0 + (env->screen.h ? env->screen.h : 0xF0);
    h0 = limitRange(h0, 500, 3290);
    h1 = limitRange(h1, h0 + 0x50, 3290);
    v0 = limitRange(v0, 0, env->pad0 ? 0x137 : 0xFF);
    v1 = limitRange(v1, v0, env->pad0 ? 0x137 : 0xFF);
    gGpuDriver->ctl(0x06000000 | (h1 & 0xFFF) << 12 | (h0 & 0xFFF));
    gGpuDriver->ctl(0x07000000 | (v1 & 0x3FF) << 10 | (v0 & 0x3FF));
    if (env->pad0 == 1) {
        mode |= 8;
    }
    if (env->isrgb24) {
        mode |= 0x10;
    }
    if (env->isinter) {
        mode |= 0x20;
    }
    if (gGraphReverse) {
        mode |= 0x80;
    }
    if (env->disp.w <= 280) {
    } else if (env->disp.w <= 352) {
        mode |= 1;
    } else if (env->disp.w <= 400) {
        mode |= 0x40;
    } else if (env->disp.w <= 560) {
        mode |= 2;
    } else {
        mode |= 3;
    }
    t = env->pad0;
    v = env->disp.h;
    t = t ? v < 0x121 : v < 0x101;
    if (!t) {
        mode |= 0x24;
    }
    gGpuDriver->ctl(mode);
    gCurrentDispEnv = *env;
    return env;
}

DISPENV *GetDispEnv(DISPENV *env) {
    *env = gCurrentDispEnv;
    return env;
}

s32 get_tw();

void SetTexWindow(DR_MODE *prim, s32 window) {
    setlen(prim, 2);
    prim->code[0] = get_tw(window);
    prim->code[1] = 0;
}

s32 get_cs();
s32 get_ce();

void SetDrawArea(DR_MODE *prim, RECT *area) {
    setlen(prim, 2);
    prim->code[0] = get_cs(area->x, area->y);
    prim->code[1] = get_ce((area->x + area->w) - 1, (area->y + area->h) - 1);
}

u32 get_ofs();

void SetDrawOffset(DR_MODE *prim, u16 *offset) {
    setlen(prim, 2);
    prim->code[0] = get_ofs(offset[0], offset[1]);
    prim->code[1] = 0;
}

void SetDrawStp(void *prim, s32 check, s32 stp) {
    ((P_TAG *) prim)->len = 2;
    ((u32 *) prim)[1] = (check ? 0xE6000002 : 0xE6000000) | (stp != 0);
    ((u32 *) prim)[2] = 0;
}

u32 get_mode();

void SetDrawMode(DR_MODE *prim, s32 allowDisplay, s32 dither, s32 tpage, s32 window) {
    setlen(prim, 2);
    prim->code[0] = get_mode(allowDisplay, dither, tpage);
    prim->code[1] = get_tw(window);
}

typedef struct { RECT clip; s16 ofs[2]; RECT tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } DRAWENV_4E38;
typedef struct { u32 tag, code[15]; } DR_ENV;

void SetDrawEnv(DR_ENV *d, DRAWENV_4E38 *env) {
    DR_ENV *dr = d;

    s32 len;
    RECT r;

    dr->code[0] = get_cs(env->clip.x, env->clip.y);
    dr->code[1] = get_ce(env->clip.w + env->clip.x - 1, env->clip.y + env->clip.h - 1);
    dr->code[2] = get_ofs(env->ofs[0], env->ofs[1]);
    dr->code[3] = get_mode(env->dfe, env->dtd, env->tpage);
    dr->code[4] = get_tw(&env->tw);
    dr->code[5] = 0xE6000000;
    len = 7;
    if (env->isbg) {
        r.x = env->clip.x;
        r.y = env->clip.y;
        r.w = env->clip.w;
        r.h = env->clip.h;
        r.w = limitRange(r.w, 0, 0x3FF);
        r.h = limitRange(r.h, 0, gGraphType ? 0x3FF : 0x1FF);
        if ((r.x & 0x3F) || (r.w & 0x3F)) {
            r.x -= env->ofs[0];
            r.y -= env->ofs[1];
            ((u32 *) dr)[len++] = 0x60000000 | env->b0 << 16 | env->g0 << 8 | env->r0;
            ((u32 *) dr)[len++] = *(u32 *) &r.x;
            ((u32 *) dr)[len++] = *(u32 *) &r.w;
            r.x += env->ofs[0];
            r.y += env->ofs[1];
        } else {
            ((u32 *) dr)[len++] = 0x02000000 | env->b0 << 16 | env->g0 << 8 | env->r0;
            ((u32 *) dr)[len++] = *(u32 *) &r.x;
            ((u32 *) dr)[len++] = *(u32 *) &r.w;
        }
    }
    setlen(dr, len - 1);
}

u32 get_mode(s32 a, s32 b, s32 c) {
    if (gGraphType) {
        return (b ? 0xE1000800 : 0xE1000000) | (a ? 0x1000 : 0) | (c & 0x27FF);
    }
    return (b ? 0xE1000200 : 0xE1000000) | (a ? 0x400 : 0) | (c & 0x1FF);

}

s32 get_cs(x, y) s16 x; s16 y; {
    x = limitRange(x, 0, 0x3FF);
    y = limitRange(y, 0, gGraphType ? 0x3FF : 0x1FF);
    if (gGraphType != 0) {
        return 0xE3000000 | (y & 0xFFF) << 12 | (x & 0xFFF);
    }
    return 0xE3000000 | (y & 0x3FF) << 10 | (x & 0x3FF);
}

s32 get_ce(x, y) s16 x; s16 y; {
    x = limitRange(x, 0, 0x3FF);
    y = limitRange(y, 0, gGraphType ? 0x3FF : 0x1FF);
    if (gGraphType != 0) {
        return 0xE4000000 | (y & 0xFFF) << 12 | (x & 0xFFF);
    }
    return 0xE4000000 | (y & 0x1FF) << 10 | (x & 0x3FF);
}

u32 get_ofs(u32 a, s32 b) {
    if (gGraphType) {
        return ((b & 0xFFF) << 12) | 0xE5000000 | (a & 0xFFF);
    }
    return ((b & 0x7FF) << 11) | 0xE5000000 | (a & 0x7FF);

}

s32 get_tw(RECT *w) {
    s32 v[4];

    if (w) {
        v[0] = (w->x & 0xFF) >> 3;
        v[2] = (-w->w & 0xFF) >> 3;
        v[1] = (w->y & 0xFF) >> 3;
        v[3] = (-w->h & 0xFF) >> 3;
        return 0xE2000000 | (v[1] << 15) | (v[0] << 10) | (v[3] << 5) | v[2];
    }
    return 0;
}

extern s32 gGraphReverse, gGraphType;

s32 get_dx(RECT *r) {
    switch (gGraphType) {
    case 0:
        return r->x;
    case 1:
        return gGraphReverse ? 0x400 - r->x - r->w : r->x;
    case 2:
        return gGraphReverse ? 0x400 - r->x - r->w / 2 : r->x / 2;
    }
}

extern volatile u32 *gGpuStatusReg;

s32 _status(void) {
    return *gGpuStatusReg;
}

extern volatile u32 *gOtcDmaAddrReg;
extern volatile u32 *gOtcDmaCountReg;
extern volatile u32 *gOtcDmaControlReg;
extern volatile u32 * gDmaEnableReg;

s32 _otc(u32 *ot, s32 n) {
    *gDmaEnableReg |= 0x08000000;
    *gOtcDmaControlReg = 0;
    *gOtcDmaAddrReg = ot + (n - 1);
    *gOtcDmaCountReg = n;
    *gOtcDmaControlReg = 0x11000002;
    set_alarm();
    while (*gOtcDmaControlReg & 0x01000000) {
        if (get_alarm()) {
            return -1;
        }
    }
    return n;
}

typedef struct { s16 x, y, w, h; } Rect;
extern u32 gClearPacket;
extern u32 gClearPacket1;
extern u32 gClearPacket2;
extern u32 gClearPacket3;
extern u32 gClearPacket4;
extern u32 gClearPacket5;
extern u32 gClearPacket6;
extern u32 gClearPacket7;
extern u32 gRestorePacket;
extern u32 gRestorePacket1;
extern u32 gRestorePacket2;
extern u32 gRestorePacket3;

s32 _clr(Rect *rect, u32 color) {
    Rect r;
    u32 *area;

    r.x = rect->x;
    r.y = rect->y;
    r.w = rect->w;
    r.h = rect->h;
    r.w = r.w < 0 ? 0 : r.w > 0x3FF ? 0x3FF : r.w;
    r.h = r.h < 0 ? 0 : r.h > (gGraphType ? 0x3FF : 0x1FF) ? (gGraphType ? 0x3FF : 0x1FF) : r.h;
    if ((r.x & 0x3F) || (r.w & 0x3F)) {
        area = &gRestorePacket;
        gClearPacket = ((u32) area & 0xFFFFFF) | 0x07000000;
        gClearPacket1 = 0xE3000000;
        gClearPacket2 = 0xE4FFFFFF;
        gClearPacket3 = 0xE5000000;
        gClearPacket4 = 0xE6000000;
        gClearPacket5 = (color & 0xFFFFFF) | 0x60000000;
        gClearPacket6 = *(u32 *) &r.x;
        gClearPacket7 = *(u32 *) &r.w;
        *area = 0x03FFFFFF;
        gRestorePacket1 = _param(3) | 0xE3000000;
        gRestorePacket2 = _param(4) | 0xE4000000;
        gRestorePacket3 = _param(5) | 0xE5000000;
    } else {
        gClearPacket = 0x04FFFFFF;
        gClearPacket1 = 0xE6000000;
        gClearPacket2 = (color & 0xFFFFFF) | 0x02000000;
        gClearPacket3 = *(u32 *) &r.x;
        gClearPacket4 = *(u32 *) &r.w;
    }
    _cwc(&gClearPacket);
    return 0;
}

extern volatile u32 * gGpuDataReg;
extern volatile u32 * gGpuDmaAddrReg;
extern volatile u32 * gGpuDmaCountReg;
extern volatile u32 * gGpuDmaControlReg;

s32 _dws(RECT *rect, u32 *p) {
    RECT r;
    u32 over;
    s32 size, i, n;

    set_alarm();
    r.x = rect->x;
    r.y = rect->y;
    r.w = rect->w;
    r.h = rect->h;
    over = 0;
    r.w = limitRange(r.w, 0, 0x3FF);
    r.h = limitRange(r.h, 0, gGraphType ? 0x3FF : 0x1FF);
    if (r.x >= 0x400) {
        over = 1;
        r.x = (r.x - 0x400) / 2;
    }
    size = (r.w * r.h + 1) / 2;
    if (size <= 0) {
        return -1;
    }
    i = size & 0xF;
    n = size >> 4;
    while (!(*gGpuStatusReg & 0x04000000)) {
        if (get_alarm()) {
            return -1;
        }
    }
    *gGpuStatusReg = 0x04000000;
    *gGpuDataReg = 0x01000000;
    *gGpuDataReg = over != 0 ? 0xB0000000 : 0xA0000000;
    *gGpuDataReg = *(u32 *) &r.x;
    *gGpuDataReg = *(u32 *) &r.w;
    while (--i != -1) {
        *gGpuDataReg = *p++;
    }
    if (n) {
        *gGpuStatusReg = 0x04000002;
        *gGpuDmaAddrReg = p;
        *gGpuDmaCountReg = n << 16 | 0x10;
        *gGpuDmaControlReg = 0x01000201;
    }
    return 0;
}

s32 _drs(RECT *rect, u32 *p) {
    RECT r;
    s32 size, i, n;

    set_alarm();
    r.x = rect->x;
    r.y = rect->y;
    r.w = rect->w;
    r.h = rect->h;
    r.w = limitRange(r.w, 0, 0x3FF);
    r.h = limitRange(r.h, 0, gGraphType ? 0x3FF : 0x1FF);
    size = (r.w * r.h + 1) / 2;
    if (size <= 0) {
        return -1;
    }
    i = size & 0xF;
    n = size >> 4;
    while (!(*gGpuStatusReg & 0x04000000)) {
        if (get_alarm()) {
            return -1;
        }
    }
    *gGpuStatusReg = 0x04000000;
    *gGpuDataReg = 0x01000000;
    *gGpuDataReg = 0xC0000000;
    *gGpuDataReg = *(u32 *) &r.x;
    *gGpuDataReg = *(u32 *) &r.w;
    while (!(*gGpuStatusReg & 0x08000000)) {
        if (get_alarm()) {
            return -1;
        }
    }
    while (--i != -1) {
        *p++ = *gGpuDataReg;
    }
    if (n) {
        *gGpuStatusReg = 0x04000003;
        *gGpuDmaAddrReg = p;
        *gGpuDmaCountReg = n << 16 | 0x10;
        *gGpuDmaControlReg = 0x01000200;
    }
    return 0;
}

extern s32 gGpuControlValues;

void _ctl(u32 cmd) {
    *(u32 *) gGpuStatusReg = cmd;
    ((s32 *) &gGpuControlValues)[cmd >> 24] = cmd & 0xFFFFFF;
}

s32 _getctl(s32 reg) {
    return (reg << 0x18) | ((s32 *) &gGpuControlValues)[reg];
}

extern volatile u32 *gGpuDataReg;

s32 _cwb(u32 *data, s32 n) {
    *gGpuStatusReg = 0x04000000;
    while (--n != -1) {
        *gGpuDataReg = *data++;
    }
    return 0;
}

extern volatile u32 *gGpuDmaAddrReg;
extern volatile u32 *gGpuDmaCountReg;
extern volatile u32 *gGpuDmaControlReg;

void _cwc(u32 addr) {
    *gGpuStatusReg = 0x04000002;
    *gGpuDmaAddrReg = addr;
    *gGpuDmaCountReg = 0;
    *gGpuDmaControlReg = 0x01000401;
}

extern volatile u32 *gGpuDataReg;

s32 _param(s32 cmd) {
    *gGpuStatusReg = cmd | 0x10000000;
    return *gGpuDataReg & 0xFFFFFF;
}

s32 _addque2();

void _addque(s32 func, s32 arg, s32 data) {
    _addque2(func, arg, 0, data);
}

typedef struct { volatile s32 func; s32 data, arg, buf[16]; } Queue;
extern volatile Queue gGpuQueue[];
extern volatile s32 gGpuQueueHead;
extern volatile s32 gGpuQueueTail;
extern volatile s32 gGpuQueueBusy;

s32 _addque2(s32 func, s32 data, s32 size, s32 arg) {
    s32 next, i;

    set_alarm();
    next = (gGpuQueueHead + 1) & 0x3F;
    while (next == gGpuQueueTail && gGpuQueue[gGpuQueueTail].func != 0) {
        if (gGpuQueueBusy != 0 && func_8008AE28() != 0) {
            return -1;
        }
        if (get_alarm() != 0) {
            return -1;
        }
        _exeque();
    }
    i = gGpuQueueHead;
    gGpuQueue[i].func = 0;
    gGpuQueueHead = next;
    if (size != 0) {
        _memcpy(gGpuQueue[i].buf, data, size);
        gGpuQueue[i].data = gGpuQueue[i].buf;
    } else {
        gGpuQueue[i].data = data;
    }
    gGpuQueue[i].arg = arg;
    gGpuQueue[i].func = func;
    _exeque();
    return (gGpuQueueHead - gGpuQueueTail) & 0x3F;
}

s32 _exeque();
extern volatile s32 gGpuQueueHead;
extern volatile s32 gGpuQueueTail;

void GpuDmaDone(void) {
    _exeque();
    if ((gGpuQueueHead == gGpuQueueTail) && (gDrawSyncCallback != NULL)) {
        gDrawSyncCallback();
    }
}

s32 _exeque(void) {
    set_alarm();
    for (;;) {
        if (gGpuQueueHead == gGpuQueueTail) {
            return 0;
        }
        if (gGpuQueueBusy != 0) {
            return 1;
        }
        ++gGpuQueueBusy;
        if (*gGpuDmaControlReg & 0x01000000) {
            if (gGpuQueueBusy > 0) {
                --gGpuQueueBusy;
            }
            return 2;
        }
        while (!(*gGpuStatusReg & 0x10000000)) {
            if (get_alarm() != 0) {
                return -1;
            }
        }
        if (gGpuQueue[gGpuQueueTail].func != 0) {
            ((s32 (*)()) gGpuQueue[gGpuQueueTail].func)(gGpuQueue[gGpuQueueTail].data, gGpuQueue[gGpuQueueTail].arg);
            gGpuQueue[gGpuQueueTail].func = 0;
            gGpuQueueTail = (gGpuQueueTail + 1) & 0x3F;
            if (gGpuQueueBusy > 0) {
                --gGpuQueueBusy;
            }
        } else {
            if (gGpuQueueBusy > 0) {
                --gGpuQueueBusy;
            }
            return 3;
        }
    }
}

extern volatile s32 gGpuQueueBusy;
extern volatile u32 *gDmaEnableReg;
extern volatile Queue gGpuQueue[];

s32 _reset(s32 mode) {
    gGpuQueueBusy++;
    gGpuQueueTail = 0;
    gGpuQueueHead = gGpuQueueTail;
    _memset(gGpuQueue, 0, 0x1300);
    switch (mode) {
    case 0:
        *gGpuDmaControlReg = 0x401;
        *gDmaEnableReg |= 0x800;
        *gGpuStatusReg = 0;
        break;
    case 1:
        *gGpuDmaControlReg = 0x401;
        *gDmaEnableReg |= 0x800;
        *gGpuStatusReg = 0x02000000;
        *gGpuStatusReg = 0x01000000;
        break;
    }
    *gGpuDataReg = (*gGpuStatusReg & 0x3FFF) | 0xE1001000;
    gGpuQueueBusy = 0;
    return (*gGpuStatusReg >> 12) & 1;
}

s32 _sync(s32 mode) {
    if (mode == 0) {
        set_alarm();
        while (gGpuQueueHead != gGpuQueueTail) {
            _exeque();
            if (get_alarm() != 0) {
                return -1;
            }
        }
        while (*gGpuDmaControlReg & 0x1000000) {
            if (get_alarm() != 0) {
                return -1;
            }
        }
        while (!(*gGpuStatusReg & 0x4000000)) {
            if (get_alarm() != 0) {
                return -1;
            }
        }
    } else {
        if (gGpuQueueHead != gGpuQueueTail) {
            return (gGpuQueueHead - gGpuQueueTail) & 0x3F;
        }
        if (!(*gGpuStatusReg & 0x10000000) || (*gGpuStatusReg & 0x4000000)) {
            return 1;
        }
        return 0;
    }
}

extern s32 gVBlankCount;
extern s32 gGpuTimeout;

void set_alarm(void) {
    gGpuTimeout = gVBlankCount + 0xF0;
}
