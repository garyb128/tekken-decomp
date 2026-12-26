#ifndef COMMON_H
#define COMMON_H
#include "include_asm.h"
#define NULL 0
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
/* First word of every GPU packet (PsyQ libgpu.h): address of the next packet, and this one's length. */
typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

/* PsyQ libgpu.h */
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { u32 mode; RECT *crect; u32 *caddr; RECT *prect; u32 *paddr; } TIM_IMAGE;
typedef struct { u32 tag; u32 code[2]; } DR_MODE;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, w, h; } TILE;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } SPRT;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } POLY_F4;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } POLY_FT4;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 r1, g1, b1, pad1; s16 x1, y1; u8 r2, g2, b2, pad2; s16 x2, y2; u8 r3, g3, b3, pad3; s16 x3, y3; } POLY_G4;

#define setlen(p, n) (((P_TAG *) (p))->len = (n))
#define addPrim(ot, p) (((P_TAG *) (p))->addr = ((P_TAG *) (ot))->addr, ((P_TAG *) (ot))->addr = (u32) (p))
#define getClut(x, y) ((y) << 6 | (((x) >> 4) & 0x3F))
/* GetGraphType is GetGraphType() */
#define getTPage(tp, abr, x, y) \
    (GetGraphType() == 1 || GetGraphType() == 2 \
        ? ((tp) & 3) << 9 | ((abr) & 3) << 7 | ((y) & 0x300) >> 3 | ((x) & 0x3FF) >> 6 \
        : ((tp) & 3) << 7 | ((abr) & 3) << 5 | ((y) & 0x100) >> 4 | ((x) & 0x3FF) >> 6 | ((y) & 0x200) << 2)
#define limitRange(v, lo, hi) ((v) < (lo) ? (lo) : (v) > (hi) ? (hi) : (v))
#include "m2c_macros.h"
/* The game's random number, 0-65535. Declare `extern u32 gRandSeed;` where it is used. */
#define RND() ((gRandSeed = (gRandSeed + 1) * 0x10DCD) >> 16)

#endif
