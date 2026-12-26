/* Sony's libgpu (PsyQ), used by both programs on the disc */
#include "common.h"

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
        ResetCallback();
        DMACallback(2, gGpuDriver->exeque);
        SendGpuCommand(gGpuDriver);
        gGraphType = gGpuDriver->reset(0);
        break;
    case 1:
    case 2:
        gGraphType = gGpuDriver->reset(1);
        break;
    case 3:
        gGraphType = gGpuDriver->reset(1);
        DMACallback(2, gGpuDriver->exeque);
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
        if (gGpuQueueBusy != 0 && CheckCallback() != 0) {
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

extern volatile s32 gGpuQueueHead, gGpuQueueTail;
extern s32 gGpuTimeout, gVBlankCount;
extern volatile u32 *gGpuStatusReg, *gGpuDmaControlReg, *gGpuDmaAddrReg;

s32 get_alarm(void) {
    if (gGpuTimeout < gVBlankCount) {
        printf("GPU timeout:QUE=(%2d,%2d),CODE=(%d,%d,%08X)\n", gGpuQueueHead, gGpuQueueTail, *gGpuStatusReg >> 26 & 1, *gGpuDmaControlReg >> 24 & 1, *gGpuDmaAddrReg);
        _reset(1);
        return -1;
    }
    return 0;
}

void _memcpy(u8 *dst, u8 *src, s32 n) {
    while (--n != -1) {
        *dst++ = *src++;
    }
}

void _memset(dst, value, n) s8 *dst; s8 value; s32 n; {
    while (--n != -1) {
        *dst++ = value;
    }
}
