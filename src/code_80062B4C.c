#include "common.h"

typedef struct { u8 a[0x18]; } CdFile;
typedef struct { CdFile *f; s32 n; } TexSet;
typedef struct { s32 off, size; } ArcEntry;
typedef struct { s32 n; ArcEntry e[1]; } Arc;
extern u8 gWorkBuffer[], gLoadBuffer[], sDone[];
extern TexSet gTextureSets[];
extern u8 gLoadedTextureSet;

void LoadTextureSet(s32 no) {
    CdFile *f;
    s32 n, i, j;

    if (no == 0) {
        gLoadedTextureSet = 0;
    }
    if (no != gLoadedTextureSet) {
        printf("Read Tex #%d\n", no);
        f = gTextureSets[no].f;
        n = gTextureSets[no].n;
        gLoadedTextureSet = no;
        for (i = 0; i < n; i++) {
            Arc *arc = (Arc *) gWorkBuffer;
            s32 m;

            ReadCdFile(&f[i], arc);
            m = arc->n;
            for (j = 0; j < m; j++) {
                LoadTizInPlace((u8 *) arc + arc->e[j].off);
            }
        }
    }
}

typedef struct { u8 file[0x10220]; TIM_IMAGE tim; } TimBuffer;
s32 OpenTIM();
s32 ReadTIM();
s32 exit();
s32 DecompressNlz();
s32 DrawSync();
s32 LoadImage();
s32 printf();

void LoadTiz(name, cx, cy, px, py) s8 *name; u16 cx; u16 cy; u16 px; u16 py; {
    TimBuffer buf;

    if (DecompressNlz(name, &buf) > 0x10220) {
        printf("ERROR! Tim file size is too large! in LoadTiz():adrs=[0x%x]\n", name);
        exit(1);
    }
    if (OpenTIM(&buf) == -1) {
        printf("TIM OPEN ERROR! in LoadTiz()\n");
        exit(1);
    }
    ReadTIM(&buf.tim);
    if (px | py) {
        buf.tim.prect->x = px;
        buf.tim.prect->y = py;
        DrawSync(0);
        LoadImage(buf.tim.prect, buf.tim.paddr);
    }
    if (buf.tim.mode & 8) {
        if (cx | cy) {
            buf.tim.crect->x = cx;
            buf.tim.crect->y = cy;
            DrawSync(0);
            LoadImage(buf.tim.crect, buf.tim.caddr);
        }
    }
    DrawSync(0);
}

void LoadTizInPlace(s8 *name) {
    TimBuffer buf;

    if (DecompressNlz(name, &buf) > 0x10220) {
        printf("ERROR! Tim file size is too large! in LoadTiz():adrs=[0x%x]\n", name);
        exit(1);
    }
    if (OpenTIM(&buf) == -1) {
        printf("TIM OPEN ERROR! in LoadTiz()\n");
        exit(1);
    }
    ReadTIM(&buf.tim);
    if (buf.tim.prect->x | buf.tim.prect->y) {
        DrawSync(0);
        LoadImage(buf.tim.prect, buf.tim.paddr);
    }
    if (buf.tim.mode & 8) {
        if (buf.tim.crect->x | buf.tim.crect->y) {
            DrawSync(0);
            LoadImage(buf.tim.crect, buf.tim.caddr);
        }
    }
    DrawSync(0);
}

extern s32 sTimOpenError;

void LoadTim(tim, cx, cy, px, py) s32 tim; u16 cx; u16 cy; u16 px; u16 py; {
    TIM_IMAGE im;

    if (OpenTIM(tim) == -1) {
        printf(&sTimOpenError);
        exit(1);
    }
    ReadTIM(&im);
    if (px | py) {
        im.prect->x = px;
        im.prect->y = py;
        DrawSync(0);
        LoadImage(im.prect, im.paddr);
    }
    if (im.mode & 8) {
        if (cx | cy) {
            im.crect->x = cx;
            im.crect->y = cy;
            DrawSync(0);
            LoadImage(im.crect, im.caddr);
        }
    }
    DrawSync(0);
}

s32 OpenTIM();
s32 ReadTIM();
s32 exit();
s32 DrawSync();
s32 LoadImage();
s32 printf();
extern s32 sTimOpenError;

void LoadTimInPlace(void) {
    TIM_IMAGE tim;
    s32 pad;

    if (OpenTIM() == -1) {
        printf(&sTimOpenError);
        exit(1);
    }
    ReadTIM(&tim);
    if ((tim.prect->x | tim.prect->y) != 0) {
        DrawSync(0);
        LoadImage(tim.prect, tim.paddr);
    }
    if ((tim.mode & 8) && ((tim.crect->x | tim.crect->y) != 0)) {
        DrawSync(0);
        LoadImage(tim.crect, tim.caddr);
    }
    DrawSync(0);
}

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", sTimOpenError);

typedef struct { u32 mode; u16 *crect; s32 caddr; u16 *prect; s32 paddr; } Tim;

void reqLoadTiz(a, b, cx, cy, px, py) s32 a; s32 b; u16 cx; u16 cy; u16 px; u16 py; {
    Tim tim;

    if (DecompressNlz(a, b) > 0x10220) {
        printf("ERROR! Tim file size is too large! in reqLoadTiz():adrs=[0x%x]\n", a);
        exit(1);
    }
    if (OpenTIM(b) == -1) {
        printf("TIM OPEN ERROR! in reqLoadTiz()\n");
        exit(1);
    }
    ReadTIM(&tim);
    if (px | py) {
        tim.prect[0] = px;
        tim.prect[1] = py;
        QueueLoadImage(tim.prect, tim.paddr);
    }
    if ((tim.mode & 8) && (cx | cy)) {
        tim.crect[0] = cx;
        tim.crect[1] = cy;
        QueueLoadImage(tim.crect, tim.caddr);
    }
}

extern u32 gPowersOfTen[];

u32 ToBcd(u32 n) {
    u32 r;

    if (n > 100000000) {
        r = 0x99999999;
    } else {
        u32 *p = gPowersOfTen;
        s32 shift;

        r = 0;
        shift = 28;
        while (*p != 0) {
            u32 q = n / *p;

            n %= *p;
            p++;
            r |= q << shift;
            shift -= 4;
        }
        r += n;
    }
    return r;
}

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gPowersOfTen);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gSmallGlyphs);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gBigGlyphs);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gBigGlyphWidths);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gMediumGlyphWidths);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gSmallGlyphWidths);

typedef struct { s32 f0; void *f4; u8 p8[0x1C]; } Pa;
extern s8 gSmallGlyphs[];
extern s8 gBigGlyphs[];
extern s8 gBigGlyphWidths[];
extern s8 gMediumGlyphWidths[];
extern s8 gSmallGlyphWidths[];
extern s8 *gFontGlyphs;
extern s8 *gFontWidths;
extern u8 gFontType;
extern s16 gFontSpaceWidth;
extern s16 gFontColumnWidth;
extern s16 gFontHeight;
extern s16 gFontCellWidth;
extern s16 gFontCellHeight;
extern u16 gFontTPage;

void SetFont(u32 mode) {
    switch (mode) {
    case 0:
        gFontType = 0;
        gFontGlyphs = gSmallGlyphs;
        gFontSpaceWidth = 10;
        gFontColumnWidth = 16;
        gFontHeight = 10;
        gFontCellWidth = 16;
        gFontCellHeight = 10;
        gFontTPage = getTPage(0, 1, 576, 0);
        break;
    case 2:
        gFontType = 0;
        gFontGlyphs = gBigGlyphs;
        gFontSpaceWidth = 32;
        gFontColumnWidth = 48;
        gFontHeight = 32;
        gFontCellWidth = 48;
        gFontCellHeight = 32;
        gFontTPage = getTPage(0, 1, 512, 0);
        break;
    case 1:
        gFontType = 1;
        gFontGlyphs = gBigGlyphs;
        gFontWidths = gMediumGlyphWidths;
        gFontSpaceWidth = 20;
        gFontColumnWidth = 32;
        gFontHeight = 20;
        gFontCellWidth = 48;
        gFontCellHeight = 31;
        gFontTPage = getTPage(0, 1, 512, 0);
        break;
    case 3:
        gFontType = 1;
        gFontGlyphs = gBigGlyphs;
        gFontWidths = gBigGlyphWidths;
        gFontSpaceWidth = 28;
        gFontColumnWidth = 32;
        gFontHeight = 32;
        gFontCellWidth = 48;
        gFontCellHeight = 31;
        gFontTPage = getTPage(0, 1, 512, 0);
        break;
    case 4:
        gFontType = 2;
        gFontGlyphs = gSmallGlyphs;
        gFontWidths = gSmallGlyphWidths;
        gFontSpaceWidth = 15;
        gFontColumnWidth = 16;
        gFontHeight = 10;
        gFontCellWidth = 16;
        gFontCellHeight = 10;
        gFontTPage = getTPage(0, 1, 576, 0);
        break;
    }
}

extern u8 *gPrimPtr;
extern u32 *gOverlayOt;
extern u16 gScreenY;
typedef struct { u8 tag[3]; u8 len; u8 rgb[3]; u8 code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } JSpr;
typedef struct { u32 addr : 24; u32 len : 8; } JTag;
typedef struct {
    u8 tag[3]; u8 len; u8 rgb[3]; u8 code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} JFt4;
typedef struct { u8 w, u, v; } JGlyph;
#define GLYPH(c) (((JGlyph *) gFontGlyphs)[(c) - 0x20])
#define WIDTH(c) (((u8 *) gFontWidths)[(c) - 0x20])
#define SPRITE(c, wide)                                                                          \
    ((JTag *) p)->len = 4;                                                                       \
    p->code = 0x64; p->code |= 1;                                                                \
    p->x0 = x;                                                                                   \
    p->y0 = y;                                                                                   \
    p->w = GLYPH(c).w;                                                                           \
    p->h = gFontHeight;                                                                           \
    p->u0 = GLYPH(c).u;                                                                          \
    p->v0 = GLYPH(c).v;                                                                          \
    p->clut = color;                                                                             \
    ((JTag *) p)->addr = ((JTag *) ot)->addr;                                                    \
    ((JTag *) ot)->addr = (u32) p;                                                               \
    x += wide;                                                                                   \
    p++;
#define FT ((JFt4 *) p)
#define DRAW(c)                                                                                  \
    switch (gFontType) {                                                                        \
    case 0:                                                                                      \
        SPRITE(c, GLYPH(c).w)                                                                    \
        break;                                                                                   \
    case 1:                                                                                      \
        ((JTag *) p)->len = 9;                                                                   \
        p->code = 0x2C; p->code |= 1;                                                            \
        FT->x0 = x;                                                                              \
        FT->y0 = y;                                                                              \
        FT->x1 = x + WIDTH(c);                                                                   \
        FT->y1 = y;                                                                              \
        FT->x2 = x;                                                                              \
        FT->y2 = y + gFontHeight;                                                                 \
        FT->x3 = x + WIDTH(c);                                                                   \
        FT->y3 = y + gFontHeight;                                                                 \
        FT->u0 = GLYPH(c).u;                                                                     \
        FT->v0 = GLYPH(c).v;                                                                     \
        FT->u1 = GLYPH(c).u + GLYPH(c).w;                                                        \
        FT->v1 = GLYPH(c).v;                                                                     \
        FT->u2 = GLYPH(c).u;                                                                     \
        FT->v2 = GLYPH(c).v + gFontCellHeight;                                                        \
        FT->u3 = GLYPH(c).u + GLYPH(c).w;                                                        \
        FT->v3 = GLYPH(c).v + gFontCellHeight;                                                        \
        FT->clut = color;                                                                        \
        FT->tpage = gFontTPage;                                                                  \
        ((JTag *) p)->addr = ((JTag *) ot)->addr;                                                \
        ((JTag *) ot)->addr = (u32) p;                                                           \
        x += WIDTH(c);                                                                           \
        p = (JSpr *) ((JFt4 *) p + 1);                                                           \
        break;                                                                                   \
    case 2:                                                                                      \
        SPRITE(c, WIDTH(c))                                                                      \
        break;                                                                                   \
    }
#define FLUSH                                                                                    \
    if (gFontType == 0 || gFontType == 2) {                                                    \
        SetDrawMode(p, 0, 1, gFontTPage, 0);                                                   \
        AddPrim(ot, p);                                                                    \
        p = (JSpr *) ((u8 *) p + 0xC);                                                           \
    }

void jprint(u8 *fmt, ...) {
    s32 *ap;
    JSpr *p = (JSpr *) gPrimPtr;
    u32 *ot = gOverlayOt + 7;
    s16 y = *(s16 *) &gScreenY;
    s16 lx, x;
    s32 color, mode, width, i, v;
    u8 c;

    mode = 0;
    SetFont(0);
    x = lx = 0;
    color = 0x7F80;
    ap = (s32 *) &fmt + 1;
    while ((c = *fmt++) != 0) {
        switch ((u8) c) {
        case ' ':
            x += gFontSpaceWidth;
            continue;
        case '\n':
            y += gFontHeight;
            x = lx;
            continue;
        case '%':
            if (mode != 1) {
                mode = 1;
                width = 8;
                continue;
            }
            mode = 0;
            break;
        }
        switch (mode) {
        case 1:
            if ((u8) (c - '1') < 8) {
                width = (c & 0xFFu) - '0';
            } else {
                switch ((s32) c) {
                case 'd':
                    v = ToBcd((ap += 1)[-1]);
                    for (i = 0; i < width; i++) {
                        s32 n = i + 1;
                        u32 e;
                        s32 f;

                        e = (v >> ((width - n) * 4)) & 0xF;
                        f = e < 10 ? e | 0x30 : e + 0x37;
                        c = f;
                        DRAW(c)
                    }
                    break;
                case 'x':
                    v = (ap += 1)[-1];
                    for (i = 0; i < width; i++) {
                        s32 n = i + 1;
                        u32 e;
                        s32 f;

                        e = (v >> ((width - n) * 4)) & 0xF;
                        f = e < 10 ? e | 0x30 : e + 0x37;
                        c = f;
                        DRAW(c)
                    }
                    break;
                case 'b':
                    v = (ap += 1)[-1];
                    width *= 4;
                    for (i = 0; i < width; i++) {
                        s32 n = i + 1;
                        c = ((v >> (width - n)) & 1) | 0x30;
                        DRAW(c)
                    }
                    break;
                case 'H':
                    x = (ap += 1)[-1];
                    lx = x;
                    break;
                case 'V':
                    v = *(s16 *) &gScreenY + (ap += 1)[-1];
                    y = v;
                    break;
                case 'h':
                    x = gFontColumnWidth * (ap += 1)[-1];
                    lx = x;
                    break;
                case 'v':
                    v = gFontHeight * (ap += 1)[-1] + *(s16 *) &gScreenY;
                    y = v;
                    break;
                case 'c':
                    v = (ap += 1)[-1];
                    color = ((v >> 4) + 0x1FE) << 6 | (v & 0xF);
                    break;
                case 'p':
                    FLUSH
                    ot = gOverlayOt + (ap += 1)[-1];
                    break;
                case 'f':
                    FLUSH
                    SetFont((ap += 1)[-1]);
                    break;
                case 'C':
                    c = (ap += 1)[-1];
                    DRAW(c)
                    break;
                default:
                    printf("jprint '%c' command error !\n", c & 0xFFu);
                    exit(0);
                    break;
                }
                mode = 0;
            }
            break;
        case 0:
            DRAW((u8) c)
            break;
        }
    }
    FLUSH
    gPrimPtr = (u8 *) p;
}
#undef FT
#undef FLUSH

extern s32 gTinyGlyphs16;
extern s32 gTinyGlyphs12;
extern s16 gFontColumnWidth;
extern s16 gFontHeight;
extern s32 *gSmallFontGlyphs;

void SetSmallFont(s32 font) {
    switch (font) {
    case 0:
        gSmallFontGlyphs = &gTinyGlyphs16;
        gFontColumnWidth = 16;
        gFontHeight = 8;
        break;
    case 1:
        gSmallFontGlyphs = &gTinyGlyphs12;
        gFontColumnWidth = 12;
        gFontHeight = 8;
        break;
    }
}

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gTinyGlyphs16);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gTinyGlyphs12);

typedef struct { u8 u, v; } JUv;
extern u8 *gPrimPtr;
extern u32 *gOverlayOt;
extern u16 gScreenY;

void jprint2(u8 *fmt, ...) {
    s32 *ap;
    JSpr *p = (JSpr *) gPrimPtr;
    u32 *ot = gOverlayOt + 7;
    s16 y = *(s16 *) &gScreenY;
    s16 lx, x;
    s32 color, mode, width, i, d, v;
    u32 c;
    u32 dd;

    mode = 0;
    SetSmallFont(0);
    x = lx = 0;
    color = 0x7FD8;
    ap = (s32 *) &fmt + 1;
    while ((c = *fmt++) != 0) {
        switch ((u8) c) {
        case ' ':
            x += gFontColumnWidth;
            continue;
        case '\n':
            y += gFontHeight;
            x = lx;
            continue;
        case '%':
            if (mode != 1) {
                mode = 1;
                width = 8;
                continue;
            }
            mode = 0;
            break;
        }
        switch (mode) {
        case 1:
            if ((u8) (c - '1') < 8) {
                width = (c & 0xFFu) - '0';
            } else {
                switch (c & 0xFFu) {
                case 'd':
                    v = ToBcd((ap += 1)[-1]);
                    for (i = 0; i < width; i++) {
                        s32 n = i + 1;
                        dd = (v >> ((width - n) * 4)) & 0xF;
                        d = dd < 10 ? dd | 0x30 : dd + 0x37;
                        ((JTag *) p)->len = 4;
                        p->code = 0x64; p->code |= 1;
                        p->x0 = x;
                        p->y0 = y;
                        p->w = gFontColumnWidth;
                        p->h = gFontHeight;
                        p->u0 = ((JUv *) gSmallFontGlyphs)[d - 0x20].u;
                        p->v0 = ((JUv *) gSmallFontGlyphs)[d - 0x20].v;
                        p->clut = color;
                        ((JTag *) p)->addr = ((JTag *) ot)->addr;
                        x += gFontColumnWidth;
                        ((JTag *) ot)->addr = p;
                        p++;
                    }
                    break;
                case 'x':
                    v = (ap += 1)[-1];
                    for (i = 0; i < width; i++) {
                        s32 n = i + 1;
                        dd = (v >> ((width - n) * 4)) & 0xF;
                        d = dd < 10 ? dd | 0x30 : dd + 0x37;
                        ((JTag *) p)->len = 4;
                        p->code = 0x64; p->code |= 1;
                        p->x0 = x;
                        p->y0 = y;
                        p->w = gFontColumnWidth;
                        p->h = gFontHeight;
                        p->u0 = ((JUv *) gSmallFontGlyphs)[d - 0x20].u;
                        p->v0 = ((JUv *) gSmallFontGlyphs)[d - 0x20].v;
                        p->clut = color;
                        ((JTag *) p)->addr = ((JTag *) ot)->addr;
                        x += gFontColumnWidth;
                        ((JTag *) ot)->addr = p;
                        p++;
                    }
                    break;
                case 'b':
                    v = (ap += 1)[-1];
                    width *= 4;
                    for (i = 0; i < width; i++) { s32 n;
                        ((JTag *) p)->len = 4;
                        p->code = 0x64; p->code |= 1;
                        p->x0 = x;
                        p->y0 = y;
                        p->w = gFontColumnWidth;
                        p->h = gFontHeight;
                        n = i + 1;
                        p->u0 = ((JUv *) gSmallFontGlyphs)[(((v >> (width - n)) & 1) | 0x30) - 0x20].u;
                        p->v0 = ((JUv *) gSmallFontGlyphs)[(((v >> (width - n)) & 1) | 0x30) - 0x20].v;
                        p->clut = color;
                        ((JTag *) p)->addr = ((JTag *) ot)->addr;
                        x += gFontColumnWidth;
                        ((JTag *) ot)->addr = p;
                        p++;
                    }
                    break;
                case 'H':
                    x = (ap += 1)[-1];
                    lx = x;
                    break;
                case 'V':
                    { s32 n = *(s16 *) &gScreenY + (ap += 1)[-1]; y = n; }
                    break;
                case 'h':
                    x = gFontColumnWidth * (ap += 1)[-1];
                    lx = x;
                    break;
                case 'v':
                    { s32 n = gFontHeight * (ap += 1)[-1] + *(s16 *) &gScreenY; y = n; }
                    break;
                case 'c':
                    v = (ap += 1)[-1]; color = (v & 7) | 0x7FD8;
                    break;
                case 'p':
                    SetDrawMode(p, 0, 1, getTPage(0, 1, 576, 0), 0);
                    AddPrim(ot, p);
                    p = (JSpr *) ((u8 *) p + 0xC);
                    ot = gOverlayOt + (ap += 1)[-1];
                    break;
                case 'f':
                    SetSmallFont((ap += 1)[-1]);
                    break;
                case 'C':
                    c = (ap += 1)[-1]; c &= 0xFF;
                    ((JTag *) p)->len = 4;
                    p->code = 0x64; p->code |= 1;
                    p->x0 = x;
                    p->y0 = y;
                    p->w = gFontColumnWidth;
                    p->h = gFontHeight;
                    p->u0 = ((JUv *) gSmallFontGlyphs)[c - 0x20].u;
                    p->v0 = ((JUv *) gSmallFontGlyphs)[c - 0x20].v;
                    p->clut = color;
                    ((JTag *) p)->addr = ((JTag *) ot)->addr;
                    x += gFontColumnWidth;
                    ((JTag *) ot)->addr = p;
                    p++;
                    break;
                default:
                    printf("jprint2 '%c' command error !\n", c & 0xFFu);
                    exit(0);
                    break;
                }
                mode = 0;
            }
            break;
        case 0:
            ((JTag *) p)->len = 4;
            p->code = 0x64; p->code |= 1;
            p->x0 = x;
            p->y0 = y;
            p->w = gFontColumnWidth;
            p->h = gFontHeight;
            p->u0 = ((JUv *) gSmallFontGlyphs)[(c & 0xFFu) - 0x20].u;
            p->v0 = ((JUv *) gSmallFontGlyphs)[(c & 0xFFu) - 0x20].v;
            p->clut = color;
            ((JTag *) p)->addr = ((JTag *) ot)->addr;
            x += gFontColumnWidth;
            ((JTag *) ot)->addr = p;
            p++;
            break;
        }
    }
    SetDrawMode(p, 0, 1, getTPage(0, 1, 576, 0), 0);
    AddPrim(ot, p);
    p = (JSpr *) ((u8 *) p + 0xC);
    gPrimPtr = (u8 *) p;
}

P_TAG *FindLastPrim(P_TAG *prim) {
    while (prim->addr != 0xFFFFFF) {
        prim = (P_TAG *) (prim->addr | 0x80000000);
    }
    return prim;
}

void SetQuadUv(POLY_FT4 *p, s32 u, s32 v, s32 w, s32 h) {
    s32 dx = p->x3 - p->x0;
    s32 dy = p->y3 - p->y0;

    if (dx < 0) {
        u--;
        if (u < 0) {
            u = 0;
            w--;
        }
    }
    if (dy < 0) {
        v--;
        if (v < 0) {
            v = 0;
            h--;
        }
    }
    if (u + w >= 0x100) {
        w--;
    }
    if (u + h >= 0x100) {
        h--;
    }
    p->u0 = u;
    p->v0 = v;
    p->u1 = u + w;
    p->v1 = v;
    p->u2 = u;
    p->v2 = v + h;
    p->u3 = u + w;
    p->v3 = v + h;
}

s32 StopAllSe();
s32 PlaySystemSe();
s32 StopBgm();
extern u16 gPadPressed[];
extern u16 gPadPressed2;
extern s16 gGameMode;
extern s16 gModeStep;

s32 CheckStartButton(void) {
    if ((gPadPressed[0] | gPadPressed2) & 0x800) {
        gGameMode = 4;
        gModeStep = 0;
        StopBgm();
        StopAllSe();
        PlaySystemSe(2, 0x16);
        return 1;
    }
    return 0;
}

s32 CheckListSelectCode();
extern s32 gCreditsUsed;
extern u8 gCharacterChosen[];
extern u16 gPlayerJoined[];
extern u16 gJoinLocked;

s32 CheckChallenger(side) s32 side; {
    u16 *joined;

    if ((gPadPressed[side] & 0x800) && gJoinLocked == 0) {
        joined = &gPlayerJoined[side];
        if (*joined == 0) {
            CheckListSelectCode();
            *joined = 1;
            do {
                ((s16 *) &gCreditsUsed)[side] = 1;
                gCharacterChosen[side] = 0;
                return 1;
            } while (0);
        }
    }
    return 0;
}

extern u8 gTitleEntry;

void SetTitleEntry(entry) s8 entry; {
    gTitleEntry = entry;
}

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gGradientBands);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gTitleEntrySteps);

s32 func_800624D4();
s32 func_800628D4();
s32 DrawPushStart();
void DrawFade();
void DrawTitleBackground();
s32 InitMemoryCard();
s32 GetMovieResult();
s32 StopMovieAudio();
s32 OpenTitleMovie();
extern u8 gTitleEntrySteps[];
extern s32 gModeTimer;

s32 UpdateTitleMode(void) {
    s32 r = 0;
    s32 k = 0;

    switch (gModeStep) {
    case 0:
        ((s32 (*)()) LoadTextureSet)(1);
        OpenTitleMovie(gTitleEntry);
        gModeStep = gTitleEntrySteps[gTitleEntry];
        gTitleEntry++;
        gModeTimer = 0;
        if (gTitleEntry >= 4) {
            gTitleEntry = 1;
        }
        break;
    case 1:
        k = GetMovieResult();
        InitMemoryCard();
        gTitleEntry = 3;
        gModeStep = 0;
        break;
    case 6:
        k = GetMovieResult();
        func_800624D4(0xC3, 0);
        gModeTimer = 0x100;
        gModeStep = 3;
        break;
    case 2:
        k = GetMovieResult();
        gModeTimer = 0x100;
        gModeStep = 3;
    case 3:
        r = 1;
        if (gModeTimer > 0) {
            gModeTimer -= 4;
            ((s32 (*)()) DrawFade)(gModeTimer + 0x100, 3);
        } else {
            gModeTimer = 0;
            gModeStep = 4;
        }
        break;
    case 4:
        r = 2;
        if (++gModeTimer > 0xF0) {
            gModeTimer = 0x100;
            gModeStep = 5;
        }
        break;
    case 5:
        r = 2;
        if (gModeTimer > 0) {
            gModeTimer -= 8;
            ((s32 (*)()) DrawFade)(gModeTimer, 7);
        } else {
            gModeStep = 7;
            r = -1;
        }
        break;
    case 7:
        k = GetMovieResult();
    default:
        r = -1;
        gGameMode = 2;
        gModeStep = 0;
        break;
    }
    if (CheckStartButton() != 0) {
        StopMovieAudio();
        return 1;
    }
    if (k == -1) {
        gGameMode = 4;
        gModeStep = 0;
        PlaySystemSe(2, 0x16);
        return 1;
    }
    if (r != 0) {
        if (r > 0) {
            switch (r) {
            case 1:
                ((s32 (*)()) DrawTitleBackground)();
                break;
            case 2:
                ((s32 (*)()) DrawTitleBackground)(0);
                func_800628D4(0);
                DrawPushStart();
                jprint("%h%v%chijklmpq", 0xC, 0x13, 6);
                jprint("%H%VTM&@1994 1995 NAMCO LTD%V.", 0x64, 0xCC, 0xCE);
                jprint("%H%V ALL RIGHTS RESERVED", 0x80, 0xD7);
                break;
            default:
                ((s32 (*)()) DrawFade)(0, 7);
                break;
            }
            
        } else {
            ((s32 (*)()) DrawFade)(0, 7);
        }
    }
}

extern u8 gMenuCursor;
extern u8 gPadsConnected;
extern u8 gVersusMode;
extern s8 sCopyright[];
extern s8 sRightsReserved[];

void UpdateMenuMode(void) {
    s32 t;
    TILE *p;
    s32 d;
    s32 sel;
    s32 lim;
    s32 btn;
    u32 *ot;

    switch (gModeStep) {
    case 0:
        LoadTextureSet(1);
        gModeTimer = 0;
        gModeStep++;
        break;
    case 1:
        if (++gModeTimer > 420) {
            gModeStep++;
            break;
        }
        btn = gPadPressed[0] | gPadPressed[1];
        d = ((btn & 0x4000) != 0) - ((btn & 0x1000) != 0);
        sel = gMenuCursor;
        lim = gPadsConnected < 3;
        do {
            t = sel + d;
            sel = (u32) t < 3 ? t : 2 - sel;
            if (sel != 1 || !lim) {
                break;
            }
            if (d == 0) {
                d = 1;
            }
        } while (1);
        gMenuCursor = sel;
        if (d != 0) {
            gModeTimer = 0;
            PlaySystemSe(2, 0x17);
        }
        if ((gPadPressed[0] | gPadPressed[1]) & 0x800) {
            PlaySystemSe(2, 0x16);
            switch (gMenuCursor) {
            case 0:
                gVersusMode = 0;
                StartArcadeMode();
                break;
            case 1:
                gVersusMode = 1;
                ((u16 *) &gCreditsUsed)[0] = 1;
                gPlayerJoined[0] = 1;
                ((u16 *) &gCreditsUsed)[1] = 1;
                gPlayerJoined[1] = 1;
                gGameMode = 5;
                gModeStep = 0;
                break;
            case 2:
                gGameMode = 8;
                gModeStep = 0;
                break;
            }
        }
        break;
    default:
        gGameMode = 1;
        gModeStep = 0;
        break;
    }
    jprint("%h%v%cARCADE MODE", 11, 17, gMenuCursor != 0);
    jprint("%h%v%c2P PLAY MODE", 11, 18, gMenuCursor != 1);
    jprint("%h%v%c  TEST MODE", 11, 19, gMenuCursor != 2);
    p = (TILE *) gPrimPtr;
    ot = gOverlayOt;
    setlen(p, 3);
    p->code = 0x62;
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    p->x0 = 0xA2;
    p->y0 = gScreenY + 0xA8;
    p->w = 0xC0;
    p->h = 0x22;
    addPrim(ot + 2, p);
    p++;
    gPrimPtr = (u8 *) p;
    jprint(sCopyright, 0x64, 0xCC, 0xCE);
    jprint(sRightsReserved, 0x80, 0xD7);
    DrawTitleBackground();
}

s32 func_80062504();
extern u16 gCreditUsed2;
extern u16 gPlayer2Joined;

void StartArcadeMode(void) {
    s32 i;
    u32 players = 0;

    for (i = 0; i < 2; i++) {
        if (gPadPressed[i] & 0x800) {
            CheckListSelectCode(i);
            players |= 1 << i;
        }
    }
    if (players != 0) {
        gPlayerJoined[0] = *(u16 *) &gCreditsUsed = players & 1;
        gPlayer2Joined = gCreditUsed2 = players >> 1 & 1;
        func_80062504();
        gGameMode = 5;
        gModeStep = 0;
    }
}

typedef struct { u32 addr : 24, len : 8; } Tag;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 r1, g1, b1, p1; s16 x1, y1; u8 r2, g2, b2, p2; s16 x2, y2; u8 r3, g3, b3, p3; s16 x3, y3; } PolyG4;
typedef struct { u16 w; u8 a, b; } Band;
extern Band gGradientBands[];

void DrawGradientBand(s32 x, s32 y) {
    Band *t;
    PolyG4 *p;
    Tag *ot;
    u32 i;
    s32 w;
    if (x < 0x200)
    {
        t = gGradientBands;
        ot = gOverlayOt + 1;
        y += *(s16 *) &gScreenY;
        p = (PolyG4 *) gPrimPtr;
        for (i = 0; i < 2; i++, t++, p++)
        {
            u16 w = t->w;
            u8 a = t->a, b = t->b;

            ((Tag *) p)->len = 8;
            p->code = 0x38;
            p->r0 = a;
            p->g0 = a;
            p->b0 = a;
            p->r1 = b;
            p->g1 = b;
            p->b1 = b;
            p->r2 = a;
            p->g2 = a;
            p->b2 = a;
            p->r3 = b;
            p->g3 = b;
            p->b3 = b;
            p->code |= 2;
            p->x0 = x;
            p->y0 = y;
            p->x1 = w + x;
            p->y1 = y;
            p->x2 = x - 0x3C;
            p->y2 = y + 0x28;
            p->x3 = w + x - 0x3C;
            p->y3 = y + 0x28;
            x += w;
            ((Tag *) p)->addr = ot->addr;
            ot->addr = p;
        }

        if ((GetGraphType() == 1) || (GetGraphType() == 2))
        {
            w = 0x80;
        }
        else
        {
            w = 0x20;
        }
        SetDrawMode(p, 0, 1, w, 0);
        ((Tag *) p)->addr = ot->addr;
        ot->addr = p;
        p = (PolyG4 *) ((u8 *) p + 0xC);
        gPrimPtr = (u8 *) p;
    }
}

extern u8 * gPrimPtr;
extern u32 * gOverlayOt;
extern u16 gScreenY;

void DrawFade(s32 v, s32 z) {
    TILE *p;
    u32 *ot;
    s32 c, abr;

    if (v > 0x1FF) {
        v = 0x1FF;
    }
    if (v != 0x100) {
        if (v < 0x100) {
            c = 0xFF - v;
            abr = 2;
        }
        if (v > 0x100) {
            c = v - 0x100;
            abr = 1;
        }
        p = (TILE *) gPrimPtr;
        ot = gOverlayOt + z;
        p->code = 0x60;
        setlen(p, 3);
        p->w = 0x200;
        p->h = 0xF0;
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
        p->code |= 2;
        p->x0 = 0;
        p->y0 = gScreenY;
        addPrim(ot, p);
        p++;
        SetDrawMode(p, 0, 1, getTPage(0, abr, 0, 0), 0);
        addPrim(ot, p);
        p = (TILE *) ((DR_MODE *) p + 1);
        gPrimPtr = (u8 *) p;
    }
}

void DrawImage();

void DrawTitleBackground(void) {
    DrawImage(1, 0, 0, 0x200, 0xF0, 0x300, 0, 0, 0x7E10);
}

typedef struct { u16 sh, cw, ch, mu, mv; } Tex;
extern const Tex gImages[];
#define ADDP(o, q) addPrim(o, q)

void DrawImage(type, x, y, w, h, u, v, pri, clut) u16 type; u16 x; u16 y; u16 w; u16 h; u16 u; u16 v; u16 pri; u16 clut; {
    u16 xx, y1, h1, c1, v1, ww, uu, dw, dh, vv, hh, yy, ch, u2, w2, x2, cw;
    const Tex *t;
    SPRT *p;
    u32 *ot;

    c1 = clut;
    ot = gOverlayOt + pri;
    p = (SPRT *) gPrimPtr;
    t = &gImages[type];
    y1 = y + gScreenY;
    v1 = v;
    h1 = h;
    dh = 0x100;
    if (v1 & 0xFF) {
        dh -= v & 0xFF;
    }
    while (h1 != 0) {
        if (h1 < dh) {
            dh = h1;
        }
        xx = x;
        ww = w;
        uu = u << t->sh;
        dw = 0x100;
        if (uu & 0xFF) {
            dw -= uu & 0xFF;
        }
        while (ww != 0) {
            if (ww < dw) {
                dw = ww;
            }
            yy = y1;
            vv = v1;
            hh = dh;
            ch = t->ch;
            if (v1 & t->mv) {
                ch -= v1 & t->mv;
            }
            while (hh != 0) {
                if (hh < ch) {
                    ch = hh;
                }
                x2 = xx;
                u2 = uu;
                w2 = dw;
                cw = t->cw;
                if (uu & t->mu) {
                    cw -= uu & t->mu;
                }
                while (w2 != 0) {
                    if (w2 < cw) {
                        cw = w2;
                    }
                    setlen(p, 4);
                    p->code = 0x64;
                    p->code |= 1;
                    p->x0 = x2;
                    p->y0 = yy;
                    p->u0 = u2;
                    p->v0 = vv;
                    p->w = cw;
                    p->h = ch;
                    p->clut = c1;
                    ADDP(ot, p);
                    u2 += cw;
                    x2 += cw;
                    w2 -= cw;
                    cw = t->cw;
                    p++;
                }
                vv += ch;
                yy += ch;
                hh -= ch;
                ch = t->ch;
            }
            SetDrawMode(p, 0, 1, getTPage(2 - t->sh, 0, (uu & 0xFF00) >> t->sh, v1), 0);
            uu += dw;
            xx += dw;
            ww -= dw;
            ADDP(ot, p);
            p = (SPRT *) ((DR_MODE *) p + 1);
            dw = 0x100;
        }
        v1 += dh;
        y1 += dh;
        h1 -= dh;
        dh = 0x100;
    }
    gPrimPtr = (u8 *) p;
}

extern s16 gRoundTimerLayout[][3];
#define SETUV(p, u, v) do { (p)->u0 = u; (p)->v0 = v; } while (0)

/* Draw the round timer: two 24x20 digits (t in frames; -1 draws cells 11 and 10). */
void DrawRoundTimer(s32 side, s32 t) {
    u32 d;
    s32 i;
    s32 x;
    s32 y;
    s32 clut;
    u32 n;
    s32 uu;
    SPRT *p;
    u32 *ot;
    s32 vv;
    s16 *q = gRoundTimerLayout[side];
    s32 w = 0x18, h = 0x14;
    s32 ub = 0x240;
    u32 vb = 0x46;
    if (t == -1) {
        n = 0xAB;
    } else {
        n = ToBcd((t + 59) / 60);
    }
    x = *q++;
    y = q[0] + (s16) gScreenY;
    clut = q[1];
    p = (SPRT *) gPrimPtr;
    ot = gOverlayOt;
    for (i = 0; i < 2; i++) {
        d = n % 16;
        p->x0 = x;
        p->y0 = y;
        p->w = w;
        p->h = h;
        uu = ub + d % 10 * 6;
        vv = vb + d / 10 * 20;
        SETUV(p, uu * 4, vv);
        SetSprt(p);
        n >>= 4;
        x -= 0x18;
        SetShadeTex(p, 1);
        p->clut = clut;
        AddPrim(ot, p);
        p++;
    }
    SetDrawMode(p, 0, 1, getTPage(0, 0, uu, vv), 0);
    AddPrim(ot, p);
    p = (SPRT *) ((DR_MODE *) p + 1);
    gPrimPtr = (u8 *) p;
}

extern s16 gLifeBarShown[];
extern s16 D_800B7DE6;

void ResetLifeBars(void) {
    D_800B7DE6 = 0;
    gLifeBarShown[0] = 0;
}

extern s16 gLifeBarLayout[2][2];
extern u16 gLifeBarCluts[];

void DrawLifeBars(s32 hp0, s32 max0, s32 hp1, s32 max1) {
    s32 w[3];
    s32 i;
    s32 j;
    s32 full;
    s32 cur;
    s32 old;
    s32 x;
    s32 px;
    s32 n;
    s32 y;
    POLY_FT4 *p = *(POLY_FT4 * *) &gPrimPtr;
    u32 *ot = gOverlayOt;

    y = (s16) gScreenY + 0x19;
    for (i = 0, full = 200; i < 2; i++) {
        if (i == 0) {
            old = hp0 / (max0 / full);
            cur = old;
        } else {
            old = hp1 / (max1 / full);
            cur = old;
        }
        if (cur != gLifeBarShown[i]) {
            if (gLifeBarShown[i] < cur) {
                gLifeBarShown[i] += 3;
                if (gLifeBarShown[i] > 200) {
                    gLifeBarShown[i] = full;
                }
                old = gLifeBarShown[i];
                cur = old;
            } else {
                gLifeBarShown[i] -= (gLifeBarShown[i] - cur + 15) >> 4;
                old = gLifeBarShown[i];
            }
        }
        w[0] = cur;
        w[1] = old - cur;
        w[2] = full - old;
        px = gLifeBarLayout[i][0];
        for (j = 0; j < 3; j++) {
            if (w[j] != 0) {
                if (gLifeBarLayout[i][1] == 1) {
                    x = px;
                    px = x + w[j];
                } else {
                    x = px - w[j];
                    px = x;
                }
                n = x + w[j];
                setlen(p, 9);
                p->code = 0x2D;
                p->x0 = x;
                p->y0 = y;
                p->y1 = y;
                p->x2 = x;
                p->y2 = y + 10;
                p->y3 = y + 10;
                p->u0 = 0;
                p->v0 = 0xB8;
                p->u1 = 0x10;
                p->v1 = 0xB8;
                p->u2 = 0;
                p->v2 = 0xC2;
                p->u3 = 0x10;
                p->v3 = 0xC2;
                p->x1 = n;
                p->x3 = n;
                p->clut = gLifeBarCluts[j];
                p->tpage = getTPage(0, 0, 0x240, 0);
                addPrim(ot, p);
                p++;
            }
        }
    }
    (*(POLY_FT4 * *) &gPrimPtr) = p;
}

extern s8 gPrevWins;
extern s8 gPrevWins2;

void SetPrevWins(wins1, wins2) s8 wins1; s8 wins2; {
    gPrevWins = wins1;
    gPrevWins2 = wins2;
}

extern u16 gFrameCount;
extern u8 gRoundsToWin;

void DrawWinMarks(s32 a, s32 b) {
    s32 y = (s16) gScreenY + 0x24;
    SPRT *p = (SPRT *) gPrimPtr;
    u32 *ot = gOverlayOt;
    s32 i, j, x, dx, wins;
    s32 w = 0x14, h = 0xC, v = 0xB8;
    s32 u = 0x248;
    SPRT *q, *r;

    for (i = 0; i < 2; i++) {
        if (i == 0) {
            wins = a;
            x = 0xCC;
            dx = -0x14;
        } else {
            wins = b;
            x = 0x120;
            dx = 0x14;
        }
        for (j = 0, q = p; j < gRoundsToWin; j++) {
            SetSprt(p);
            SetShadeTex(p, 1);
            q->x0 = x;
            q->y0 = y;
            q->w = w;
            q->h = h;
            if (j < wins) {
                q->clut = 0x7FC4;
                u = 0x248;
                if (j == wins - 1 && ((u8 *) &gPrevWins)[i] != wins && (gFrameCount & 0x10)) {
                    q->clut = 0x7FC5;
                    u = 0x24D;
                }
            } else {
                q->clut = 0x7FC5;
                u = 0x24D;
            }
            q->u0 = u * 4;
            q->v0 = v;
            r = q++;
            p++;
            AddPrim(ot, r);
            x += dx;
        }
    }
    SetDrawMode(p, 0, 1, getTPage(0, 0, u, v), 0);
    AddPrim(ot, p);
    p = (SPRT *) ((DR_MODE *) p + 1);
    gPrimPtr = (u8 *) p;
}

extern s32 gStageNameWidths;
extern u8 gStageNameSide;
extern u8 gStageNameWidth;

void SetStageName(side, stage) s8 side; s32 stage; {
    gStageNameSide = side;
    gStageNameWidth = ((u8 *) &gStageNameWidths)[stage % 11];
}

void DrawStageName(void) {
    s16 x = gStageNameSide == 0 ? 0x1F8 - gStageNameWidth : 8;

    DrawImage(0, x, 0xD8, gStageNameWidth, 0x10, 0x24C, 0x5A, 0, 0x7F8C);
}

extern s32 gFighterNameWidthTable;
extern s32 gFighterNameClutTable;
extern u16 gFighterNameCluts[];
extern u16 gFighterNameClut2;
extern u8 gFighterNameWidths[];
extern u8 gFighterNameWidth2;

void SetFighterNames(s32 character1, s32 costume1, s32 character2, s32 costume2) {
    gFighterNameWidths[0] = *(u8 *) ((s8 *) &gFighterNameWidthTable + character1);
    gFighterNameWidth2 = *(u8 *) ((s8 *) &gFighterNameWidthTable + character2);
    gFighterNameCluts[0] = *(u16 *) ((s8 *) &gFighterNameClutTable + (costume1 * 2));
    gFighterNameClut2 = ((u16 *) &gFighterNameClutTable)[costume2];
}

typedef struct { s16 x, y, u, v, right; } Mark;
extern Mark gNameMarks[];

void DrawFighterNames(void) {
    s32 i;
    Mark *t = gNameMarks;
    SPRT *p = (SPRT *) gPrimPtr;
    u32 *ot = gOverlayOt;
    s32 h;

    for (i = 0; i < 2; i++, t++) {
        s32 x = t->x;
        s32 y = t->y + (s16) gScreenY;
        s32 w = gFighterNameWidths[i];
        s32 u = t->u;
        u16 clut = gFighterNameCluts[i];
        s32 v = t->v;

        h = 12;
        if (t->right != 0) {
            x -= w;
        }
        p->x0 = x;
        p->y0 = y;
        p->u0 = u * 4;
        p->v0 = v;
        p->w = w;
        p->h = h;
        SetSprt(p);
        SetShadeTex(p, 1);
        p->clut = clut;
        AddPrim(ot, p);
        p++;
    }
    SetDrawMode(p, 0, 1, getTPage(0, 0, 0x3C0, 0x100), 0);
    AddPrim(ot, p);
    p = (SPRT *) ((DR_MODE *) p + 1);
    gPrimPtr = (u8 *) p;
}

extern u8 gStreakShownSide;
extern u8 gStreakShown;

void SetStreakDisplay(s32 side, s32 streak) {
    gStreakShownSide = side;
    if (streak > 0xFF) {
        gStreakShown = 0xFF;
    } else {
        gStreakShown = streak;
    }
}

typedef struct { s32 str; u16 x[2]; u16 w; } Lab;
typedef struct { s16 x, dx; } Sd;
extern u8 gStreakStyle;
extern Sd gStreakLayout[];
extern const u8 gStreakStyles[];
extern Lab gStreakLabels[];

void DrawWinStreak(void) {
    s32 y;
    s32 dx;
    s32 h;
    s32 k;
    s32 v_;
    s32 j;
    s32 x;
    s32 tmp;
    s32 n;
    s32 w;
    SPRT *p;
    u32 *ot;
    u16 row;
    Lab *l;
    const u8 *tbl;
    s32 x_;
    if (gStreakShown != 0) {
        if (gStreakStyle == 0) {
            j = k = gStreakShown - 1;
            if (k > 3) {
                k = 3;
            }
            w = 0x20;
            n = gStreakShownSide;
            p = (SPRT *) gPrimPtr;
            tmp = (s16) gScreenY;
            y = tmp + 0xD4;
            h = 0x14;
            ot = gOverlayOt;
            x = gStreakLayout[n].x;
            dx = gStreakLayout[n].dx;
            tbl = gStreakStyles;
            for (; k >= 0; k--, j--) {
                if (j < 47u) {
                    n = tbl[j];
                } else {
                    n = tbl[46];
                }
                row = (n >> 3) * 20;
                setlen(p, 4);
                p->code = 0x64;
                p->code |= 1;
                p->x0 = x;
                p->y0 = y;
                p->u0 = (n & 7) << 5;
                p->v0 = row + 0xC4;
                p->w = w;
                p->h = h;
                p->clut = getClut((n & 0xF) * 16 + 0x100, (n >> 4) + 0x1FE);
                addPrim(ot, p);
                p++;
                x += dx;
            }
            SetDrawMode(p, 0, 1, getTPage(0, 0, 0x240, 0), 0);
            AddPrim(ot, p);
            p = (SPRT *) ((DR_MODE *) p + 1);
            gPrimPtr = (u8 *) p;
        } else {
            n = gStreakShown;
            tmp = gStreakShownSide != 0;
            if (n < 2) {
                l = &gStreakLabels[0];
            } else if (n < 10) {
                l = &gStreakLabels[1];
            } else {
                l = n < 100 ? &gStreakLabels[2] : &gStreakLabels[3];
            }
            x_ = l->x[tmp];
            v_ = x_ + l->w;
            jprint(l->str, 1, 1, x_, 0xD4, v_, n);
        }
    }
}

extern u8 gStreakStylesFrom1[];

s32 IsLongMatchStreak(u32 streak) {
    if (streak == 0) {
        return 0;
    }
    if (streak >= 0x2F) {
        streak = 0x2F;
    }
    return gStreakStylesFrom1[streak] == 8;
}

extern u8 gSelectHintSide;

void SetSelectHintSide(side) s8 side; {
    gSelectHintSide = side;
}

extern u16 gFrameCount;

void DrawSelectHint(void) {
    s32 x, y, v, w, h, u;
    SPRT *p;
    u32 *ot;

    x = 0x190;
    if (gSelectHintSide == 0) {
        x = 0x10;
    }
    y = gScreenY + 0x30;
    v = 0xB0;
    w = 0x60;
    h = 8;
    if (gFrameCount & 0x20) {
        v = 0xB8;
    }
    p = (SPRT *) gPrimPtr;
    ot = gOverlayOt;
    setlen(p, 4);
    p->code = 0x65;
    p->x0 = x;
    p->y0 = y;
    u = 0x1A0;
    p->u0 = u;
    p->v0 = v;
    p->w = w;
    p->h = h;
    p->clut = 0x7FC3;
    addPrim(ot, p);
    p++;
    setlen(p, 3);
    ((TILE *) p)->code = 0x62;
    ((TILE *) p)->r0 = 0xC0;
    ((TILE *) p)->g0 = 0;
    ((TILE *) p)->b0 = 0xC0;
    ((TILE *) p)->x0 = x;
    ((TILE *) p)->y0 = y;
    ((TILE *) p)->w = w;
    ((TILE *) p)->h = 9;
    addPrim(ot, p);
    p = (SPRT *) ((TILE *) p + 1);
    SetDrawMode(p, 0, 1, getTPage(0, 0, 0x240, v), 0);
    AddPrim(ot, p);
    p = (SPRT *) ((DR_MODE *) p + 1);
    gPrimPtr = (u8 *) p;
}

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gImages);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gHandicapLife);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gRoundTimerLayout);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gLifeBarLayout);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gLifeBarCluts);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gStageNameWidths);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gFighterNameWidthTable);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gNameMarks);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gFighterNameClutTable);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gStreakStyles);

extern u16 gFrameCount;

void DrawStageAndTime(s32 side, s32 stage, u32 time) {
    u32 sec, cs, s, m;
    s32 x;
    s16 y;

    if (time > 0x57E3F) {
        time = 0x57E3F;
    }
    sec = time / 60;
    cs = time % 60 * 100 / 60;
    s = sec % 60;
    time = sec / 60;
    m = time % 60;
    x = 0x122;
    if (side == 0) {
        x = 0x1A;
    }
    y = 14;
    if (stage < 9 || (gFrameCount & 0x20)) {
        jprint("%c%H%VSTAGE%1x", 3, x, y, stage);
    } else {
        jprint("%c%H%V FINAL", 3, x, y);
    }
    jprint("%c%H%V%2d'%2d\"%2d", 0, x + 0x60, y, m, s, cs);
}

void DrawPlayerHeader();

void DrawPlayerHeaders(void) {
    s32 i;

    i = 0;
    do {
        DrawPlayerHeader(i);
        i += 1;
    } while (i < 2);
}

extern u16 gPlayerMask;
extern u8 gArcadeStage;
extern u8 gContinueActive;
extern u8 gMatchOver;
extern u8 gLoserSide;
extern u8 gVersusMode;
extern s32 gMatchTime;
extern s32 gTotalTime;
extern s16 gHeaderX[];
extern s16 gJoinPromptX[];
extern s8 sGameOverHeader[];

void DrawPlayerHeader(s32 side) {
    s32 p, q;

    switch (gPlayerMask) {
    case 1:
    case 2:
        if (gPlayerMask == 1) {
            p = 0;
            q = 1;
        } else {
            p = 1;
            q = 0;
        }
        if (side == p) {
            if (gPlayerJoined[side] != 0) {
                DrawStageAndTime(side, gArcadeStage + 1, gMatchTime + gTotalTime);
            } else {
                DrawJoinPromptBlink(side, gJoinPromptX[side], 14);
            }
        } else if (gContinueActive == 0) {
            DrawJoinPromptBlink(q, gJoinPromptX[q], 14);
        } else {
            jprint(sGameOverHeader, 2, gHeaderX[q] + 0x20, 14);
        }
        break;
    case 3:
        if (gMatchOver != 0 && gLoserSide == side && gVersusMode == 0 && (gFrameCount & 0x18)) {
            jprint(sGameOverHeader, 2, gHeaderX[side] + 0x20, 14);
        }
        break;
    case 0:
    default:
        if (gPlayerJoined[side] == 0) {
            DrawJoinPrompt(side, gJoinPromptX[side], 14);
        }
        break;
    }
}

extern u8 gVersusMode;
extern s32 gHandicapLife[];

void SetMaxLife(s32 handicap, s32 *p) {
    if (gVersusMode == 0) {
        handicap = 3;
    }
    p[0x72] = gHandicapLife[handicap];
}

extern void *gSelectPanels;
extern u8 gSelectStep;
extern u8 gUseListSelect;
typedef struct { u8 mode, sel, idx, who, a, b, c, d; } Cursor;
extern Cursor gSelectCursors[];
extern u8 gListSelectCode;
extern u8 gSelectDone;

void InitCharSelect(void) {
    Cursor *c;
    s32 i;

    gSelectStep = 0;
    gUseListSelect = gListSelectCode;
    gListSelectCode = 0;
    if (gSelectDone == 0) {
        c = gSelectCursors;
        for (i = 0; i < 2; i++, c++) {
            c->sel = ((u8 **) &gSelectPanels)[i][0x17];
            c->idx = 0;
        }
    }
}

s32 UpdateCharSelectScreen();
s32 UpdateListSelect();
extern u8 gUseListSelect;

void UpdateCharSelect(void) {
    if (gUseListSelect != 0) {
        UpdateListSelect();
        return;
    }
    UpdateCharSelectScreen();
}

s32 LoadBigFaces();
s32 ForgetLoadedStage();
s32 DrawJoinPromptBlink();
void LoadTextureSet();
void DrawRoundTimer();
void InitSelectCursor();
s32 UpdateSelectPlayer();
void DrawSelectPortraits();
void DrawSelectLabels();
void DrawSelectFace();
void DrawSelectCursor();
void BuildCharList();
s32 ResetGraph();
s32 PlaySelectBgm();
extern s32 gSelectTimer;
extern u8 gSelectFrames;
extern s32 gBigFaceBuffer;

s32 UpdateCharSelectScreen(void) {
    gSelectFrames++;
    switch (gSelectStep) {
    case 0:
        gSelectTimer = 1200;
        BuildCharList(0);
        InitSelectCursor(0);
        InitSelectCursor(1);
        ForgetLoadedStage();
        ResetGraph(1);
        LoadTextureSet(2);
        LoadBigFaces(&gBigFaceBuffer);
        PlaySelectBgm();
        *(s16 *) &gJoinLocked = 0;
        gSelectStep++;
        break;
    case 1:
        if (gSelectTimer > 0) {
            gSelectTimer--;
        }
        if ((UpdateSelectPlayer(0) != 0) & (UpdateSelectPlayer(1) != 0)) {
            *(s16 *) &gJoinLocked = 1;
            return 1;
        }
        break;
    }
    DrawSelectFace(0);
    DrawSelectFace(1);
    DrawSelectCursor(0);
    DrawSelectCursor(1);
    DrawRoundTimer(1, gSelectTimer);
    DrawSelectPortraits();
    DrawSelectLabels();
    if (gPlayerJoined[0] == 0) {
        DrawJoinPromptBlink(0, 0xC, 0x20);
    }
    if (gPlayer2Joined == 0) {
        DrawJoinPromptBlink(1, 0x120, 0x20);
    }
    return 0;
}

extern u8 gCharacters[];
extern Cursor gSelectCursors[];
extern u8 *gFaceInfo[];
extern u8 gCharList[];

void InitSelectCursor(s32 n) {
    Cursor *c = &gSelectCursors[n];
    s32 i;

    if (gPlayerJoined[n] == 0) {
        if (gCharacterChosen[n] == 0) {
            c->mode = 0;
            c->who = 17;
            c->b = 0;
        } else {
            for (i = 0; i < 17; i++) {
                if (gCharacters[n] == *gFaceInfo[i]) {
                    break;
                }
            }
            c->mode = 2;
            c->who = i;
            c->b = 0;
        }
    } else {
        if (gCharacterChosen[n] == 0) {
            c->mode = 1;
            c->who = gCharList[c->sel];
            c->b = 1;
        } else {
            c->mode = 5;
            c->who = gCharList[c->sel];
            c->b = 2;
        }
    }
    c->a = 0xFF;
}

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gHeaderX);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gJoinPromptX);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", sGameOverHeader);

INCLUDE_RODATA("asm/nonmatchings/code_80062B4C", gSelectLabels);

typedef struct { u8 st, idx, f2, ch, f4, effect; u16 effectFrames; } Sel;
extern u16 gPadRepeat[];
extern u8 gCostumes[];
extern u8 gIsCpu[];
extern u8 gDevilUnlocked;
extern u8 gCharListCount;

s32 UpdateSelectPlayer(s32 side) {
    Sel *e = &((Sel *) &gSelectCursors)[side];
    s32 r, d, n, m, mask;
    u16 k;
    u8 *p;

    if (CheckChallenger(side)) {
        InitSelectCursor(side);
        gSelectTimer = 1200;
        PlaySystemSe(2, 0x18);
        return 0;
    }
    r = 1;
    switch (e->st) {
    case 0:
        break;
    case 1:
        PlaySelectBgm();
        e->effect = 1;
        d = (gPadRepeat[side] >> 13 & 1) - (gPadRepeat[side] >> 15);
        n = e->idx;
        m = n + d;
        if ((u32) m < gCharListCount) {
            n = m;
        } else {
            s32 k2 = n + 1;

            n = gCharListCount - k2;
        }
        e->idx = n;
        if (d != 0) {
            PlaySystemSe(2, 0x17);
        }
        e->ch = gCharList[e->idx];
        p = gFaceInfo[e->ch];
        mask = 0xF0;
        if (gDevilUnlocked && *p == 0) {
            mask = 0x8F0;
        }
        k = gPadPressed[side];
        if ((k & mask) || gSelectTimer == 0) {
            if (k == 0x800 && gDevilUnlocked && *p == 0) {
                gCharacters[side] = 0;
                gCostumes[side] = 2;
                gIsCpu[side] = 0;
            } else {
                gCostumes[side] = (gPadPressed[side] & 0x60) != 0;
                gCharacters[side] = *p;
                gIsCpu[side] = 0;
            }
            AssignCostume(side);
            CountCharacterUse(gCharacters[side]);
            e->effect = 2;
            PlaySystemSe(2, 0x16);
            FadeOutBgm(0x2D);
            e->st++;
            ListPosFromCursor(side);
        }
        r = 0;
        break;
    case 2:
        e->effectFrames = 0x1C;
        e->st++;
    case 3:
        if (e->effectFrames != 0) {
            e->effectFrames--;
        }
        FlashSelectFace(side, e->effectFrames * 8 + 0x100);
        if (e->effectFrames == 0) {
            e->effectFrames = 0x32;
            e->st++;
        }
        r = 0;
        break;
    case 4:
        if (e->effectFrames != 0) {
            e->effectFrames--;
        }
        if (e->effectFrames == 0) {
            e->st++;
        }
        r = 0;
        break;
    case 5:
        r = 1;
        break;
    }
    return r;
}

void DrawSelectPortraits(void) {
    s32 i, x, y;
    SPRT *p;
    u32 *ot;
    u8 *c;
    u16 clut;
    u8 u, v;

    y = gScreenY + 0xBE;
    p = (SPRT *) gPrimPtr;
    ot = gOverlayOt;
    for (x = 0x18, i = 0; i < 8; i++, p++, x += 0x3A) {
        c = gFaceInfo[gCharList[i]];
        u = (*c & 3) << 6;
        v = (*c >> 2) * 40;
        clut = GetClut((*c & 0xF) * 16 | 0x100, (*c >> 4) + 0x1FC);
        SetSprt(p);
        SetShadeTex(p, 1);
        p->x0 = x;
        p->y0 = y;
        p->u0 = u;
        p->v0 = v;
        p->w = 0x3A;
        p->h = 0x28;
        p->clut = clut;
        AddPrim(ot, p);
    }
    SetDrawMode(p, 0, 1, getTPage(0, 0, 0x280, 0), 0);
    AddPrim(ot, p);
    p = (SPRT *) ((DR_MODE *) p + 1);
    gPrimPtr = (u8 *) p;
}

typedef struct { u16 id, pal; s16 x, y; u16 w, h, u, v; } Spr;
extern Spr gSelectLabels[];

void DrawSelectLabels(void) {
    Spr *p;

    for (p = gSelectLabels; p->id != 0xFFFF; p++) {
        u16 id = p->id;
        s16 x = p->x, y = p->y;
        u16 w = p->w, h = p->h, u = p->u, v = p->v, pal = p->pal;

        DrawImage(id, x, y, w, h, u, v, 0, pal);
    }
}

typedef struct { u8 st, p1, idx, ch, cur, p5[3]; } Sel_803C;
typedef struct { u16 x, y; s16 faceX, faceY; u16 px, py, cx, cy; u8 p10[6]; u8 flip; } Pos;
typedef struct { u8 id, file, flip, u, v, dx, w; } Face;
typedef struct { s32 f0, f4; } Ent;
typedef struct { u8 b[0x3240]; } Buf;
typedef struct { Buf buf[2]; Ent ent[1]; } Work;

void DrawSelectFace(s32 side) {
    Sel_803C *e = &((Sel_803C *) &gSelectCursors)[side];
    Pos *r = ((Pos * *) &gSelectPanels)[side];
    Face *f;
    POLY_FT4 *p;
    u32 *ot;
    s32 b = gSelectFrames & 1;
    u16 y1;
    u16 x, y, x1, x0, px, py;
    u16 clut;
    u16 tp;

    if (b == side && e->cur != e->ch) {
        e->cur = e->ch;
        f = ((Face * *) &gFaceInfo)[e->ch];
        {
            u8 *dst = gWorkBuffer + b * 0x3240;
            s32 o = ((Work *) gWorkBuffer)->ent[f->file].f4;
            u16 px = r->px, py = r->py, cx = r->cx, cy = r->cy;
            reqLoadTiz(o + (gWorkBuffer + 0x6480), dst, cx, cy, px, py);
        }
    }
    f = ((Face * *) &gFaceInfo)[e->cur];
    if (e->cur != 0xFF) {
        x = r->x;
        y = r->y + gScreenY;
        px = r->px;
        py = r->py;
        tp = getTPage(1, 0, px & 0x380, py);
        p = (POLY_FT4 *) gPrimPtr;
        clut = getClut(r->cx, r->cy);
        ot = gOverlayOt;
        if ((r->flip ^ f->flip) == 1 && f->id < 0x11) {
            x0 = x + 0xC0;
            x1 = x;
        } else {
            x0 = x;
            x1 = x0 + 0xC0;
        }
        y1 = y + 0x80;
        ((u8 *) p)[3] = 9;
        p->code = 0x2D;
        p->x0 = x0;
        p->y0 = y;
        p->x1 = x1;
        p->y1 = y;
        p->x2 = x0;
        p->y2 = y1;
        p->x3 = x1;
        p->y3 = y1;
        SetQuadUv(p, (px * 2) & 0xFE, py & 0xFF, 0x5F, 0x80);
        p->tpage = tp;
        p->clut = clut;
        addPrim(ot, p);
        p++;
        gPrimPtr = (u8 *) p;
        if (f->w != 0) {
            s16 xx = f->dx + r->faceX;
            u8 w = f->w;
            u16 u = f->u >> 2 | 0x2C0;
            u8 v = f->v;
            DrawImage(0, xx, r->faceY, w, 0x10, u, v, 0, 0x7F58);
        }
    }
}

extern u8 *gPrimPtr;
extern u32 *gOverlayOt;
extern u16 gScreenY;

void FlashSelectFace(s32 n, s32 v) {
    TILE *p;
    u32 *ot;
    u16 *t;
    s32 c, abr, x, y;

    if (v > 0x1FF) {
        v = 0x1FF;
    }
    if (v != 0x100) {
        if (v < 0x100) {
            c = 0xFF - v;
            abr = 2;
        }
        if (v > 0x100) {
            c = v - 0x100;
            abr = 1;
        }
        t = ((u16 * *) &gSelectPanels)[n];
        p = (TILE *) gPrimPtr;
        ot = gOverlayOt;
        x = t[0];
        y = t[1] + gScreenY;
        p->code = 0x60;
        setlen(p, 3);
        p->w = 0xC0;
        p->h = 0x80;
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
        p->code |= 2;
        p->x0 = x;
        p->y0 = y;
        addPrim(ot, p);
        p++;
        SetDrawMode(p, 0, 1, getTPage(0, abr, 0, 0), 0);
        AddPrim(ot, p);
        p = (TILE *) ((DR_MODE *) p + 1);
        gPrimPtr = (u8 *) p;
    }
}

typedef struct { u8 p0[0x10]; u16 u, v, clut; } Tm;

void DrawSelectCursor(s32 side) {
    Sel *e = &((Sel *) &gSelectCursors)[side];
    Tm *t = ((Tm * *) &gSelectPanels)[side];
    s32 pri, i, k;
    s16 x, u, v, clut, y, w, h;
    u16 col;
    SPRT *p;
    u32 *ot;

    switch (e->effect) {
    case 0:
        return;
    case 1:
        k = (gSelectFrames << 4) & 0x1FF;
        if ((col = k) >= 0x100) {
            col = 0x1FF - k;
        }
        pri = 2;
        break;
    case 2:
        col = 0x80;
        pri = 0;
        break;
    }
    if (e->idx < 8) {
        p = (SPRT *) gPrimPtr;
        y = 0xBD;
        u = t->u;
        h = 0x2A;
        clut = t->clut;
        v = t->v;
        x = e->idx * 58 + 0x16;
        w = 0x20;
        for (i = 0; i < 2; i++) {
            ot = gOverlayOt + pri;
            if (i == side) {
                ot++;
            }
            setlen(p, 4);
            p->code = 0x64;
            p->r0 = col;
            p->g0 = col;
            p->b0 = col;
            p->x0 = x;
            p->y0 = y + gScreenY;
            p->w = w;
            p->h = h;
            p->u0 = u << 2;
            p->v0 = v;
            p->clut = clut;
            addPrim(ot, p);
            p++;
            SetDrawMode(p, 0, 1, getTPage(0, 0, u, v), 0);
            AddPrim(ot, p);
            p = (SPRT *) ((DR_MODE *) p + 1);
            x += w;
            u += w >> 2;
        }
        gPrimPtr = (u8 *) p;
    }
}

extern u8 gCharList[], *gFaceInfo[], gCharListOrder[], gCharListCount;
extern s32 gUnlockedCharacters, gCharListUnlocked;

void BuildCharList(s32 mode) {
    u8 *out = gCharList;
    s32 n = 0;
    s32 i;

    gCharListUnlocked = gUnlockedCharacters;
    for (i = 0; i < 17; i++) {
        u8 id = i;
        u8 bit;

        if (mode == 0) {
            bit = *gFaceInfo[i];
        } else {
            id = gCharListOrder[i];
            bit = id;
        }
        if ((1 << bit) & gCharListUnlocked) {
            *out++ = id;
            n++;
        }
    }
    gCharListCount = n;
}

void DrawRoundTimer();
void BuildCharList();
void InitListCursor();
s32 UpdateListPlayer();
s32 DrawMenuBackground();
extern s32 gSelectTimer;

s32 UpdateListSelect(void) {
    switch (gSelectStep) {
    case 0:
        gSelectTimer = 1200;
        BuildCharList(1);
        InitListCursor(0);
        InitListCursor(1);
        StopBgm();
        gJoinLocked = 0;
        gSelectStep++;
        break;
    case 1:
        if (gSelectTimer > 0) {
            gSelectTimer--;
        }
        if ((UpdateListPlayer(0) != 0) & (UpdateListPlayer(1) != 0)) {
            gJoinLocked = 1;
            return 1;
        }
        break;
    }
    jprint2("%c%h%vPLAYER SELECT", 5, 0xA, 2);
    DrawRoundTimer(1, gSelectTimer);
    DrawMenuBackground();
    return 0;
}

typedef struct { u8 state, unk1[7]; } Lamp;
extern Cursor gSelectCursors[];

void InitListCursor(s32 side) {
    Lamp *p = &gSelectCursors[side];

    if (gPlayerJoined[side] == 0) {
        if (gCharacterChosen[side] == 0) {
            p->state = 0;
        } else {
            p->state = 2;
        }
    } else {
        if (gCharacterChosen[side] == 0) {
            p->state = 1;
        } else {
            p->state = 2;
        }
    }
}

typedef struct { u8 st, p1, idx, p3[5]; } Sel_89C4;

s32 UpdateListPlayer(s32 side) {
    Sel_89C4 *e = &((Sel_89C4 *) &gSelectCursors)[side];
    s32 r;
    s32 d, n, m, mask;
    u16 k;
    u8 *p;

    if (CheckChallenger()) {
        InitListCursor(side);
        gSelectTimer = 1200;
        PlaySystemSe(2, 0x16);
        return 0;
    }
    r = 1;
    switch (e->st) {
    case 0:
        DrawCharListName(side, 0x11);
        break;
    case 1:
        d = (gPadRepeat[side] >> 14 & 1) - (gPadRepeat[side] >> 12 & 1);
        n = e->idx;
        do { m = n + d; } while (0);
        n = (u32) m < gCharListCount ? m : gCharListCount - 1 - n;
        e->idx = n;
        if (d != 0) {
            PlaySystemSe(2, 0x17);
        }
        mask = 0xF0;
        p = &gCharList[e->idx];
        if (gDevilUnlocked && *p == 0) {
            mask = 0x8F0;
        }
        k = gPadPressed[side];
        if ((k & mask) || gSelectTimer == 0) {
            if (k == 0x800 && gDevilUnlocked && *p == 0) {
                gCharacters[side] = 0;
                gCostumes[side] = 2;
                gIsCpu[side] = 0;
            } else {
                gCharacters[side] = *p;
                gIsCpu[side] = 0;
                gCostumes[side] = (gPadPressed[side] & 0x60) != 0;
            }
            AssignCostume(side);
            CountCharacterUse(gCharacters[side]);
            PlaySystemSe(2, 0x16);
            e->st++;
            CursorFromListPos(side);
        }
        DrawCharList(side);
        r = 0;
        break;
    case 2:
        DrawCharListName(side, gCharacters[side]);
        r = 1;
        break;
    }
    return r;
}
