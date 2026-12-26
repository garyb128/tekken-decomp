#include "common.h"
#include "fighter.h"

typedef struct { u16 type, unk2; s32 data; RECT rect; } Req;
extern Req gImageQueue[], *gImageQueueTail;
extern s32 gImageQueueCount;

void FlushImageQueue(void) {
    Req *q = gImageQueue;

    gImageQueueTail->type = 0;
    while (1) {
        switch (q->type) {
        case 1:
            LoadImage(&q->rect, q->data);
            q++;
            break;
        case 2:
            MoveImage(&q->data, M2C_FIELD(q, u16 *, 12), M2C_FIELD(q, u16 *, 14));
            q++;
            break;
        case 3:
            StoreImage(&q->rect, q->data);
            q++;
            break;
        case 4:
            ClearImage(&q->data, 0, 0, 0);
            q = (Req *) ((u8 *) q + 12);
            break;
        case 5:
            LoadImage(&q->rect, q->data);
            q++;
            func_8007C6E8(0);
            break;
        case 0:
            gImageQueueTail = gImageQueue;
            gImageQueueCount = 0;
            return;
        }
    }
}

void func_800628D4(void) {
}

void DrawFreePlay(s32 unused, s32 x, s32 y) {
    jprint("%H%V%c FREE PLAY", x, y, 3);
}

s32 jprint();
extern u8 gPadsConnected;
extern u16 gFrameCount;

void DrawPushStart(void) {
    if (gFrameCount & 0x30) {
        switch (gPadsConnected & 3) {
        case 0:
            jprint("%H%V%cPUSH P1 AND/OR P2 BUTTON", 0x60, 0xAA, 3);
            break;
        case 1:
            jprint("%H%V%cPUSH P1 START BUTTON", 0x78, 0xAA, 3);
            break;
        case 2:
            jprint("%H%V%cPUSH P2 START BUTTON", 0x78, 0xAA, 3);
            break;
        case 3:
            jprint("%H%V%cPUSH P1 AND/OR P2 BUTTON", 0x60, 0xAA, 3);
            break;
        }
    }
}

void DrawJoinPrompt();

void DrawJoinPromptBlink(player, x, y) s32 player; s16 x; s16 y; {
    if (gFrameCount & 0x30) {
        ((s32 (*)()) DrawJoinPrompt)(player, x, y);
    }
}

s32 jprint();
extern u16 gFrameCount;

void DrawJoinPrompt(player, x, y) s32 player; s16 x; s16 y; {
    s32 pad;

    if (gFrameCount & 0x30) {
        pad = 3;
        if (player == 0) {
            pad = 2;
        }
        switch (pad) {
        case 2:
            jprint("%H%V%cPUSH P1 START", x + 0x14, y, 3);
            break;
        case 3:
            jprint("%H%V%cPUSH P2 START", x + 0x14, y, 3);
            break;
        }
    }
}

s32 ClearOTag();
extern s32 gOverlayOts;
extern s32 gPrimBuffers;
extern void *gOverlayOt;
extern void *gPrimPtr;

void SetPrimBuffer(s32 buffer) {
    gPrimPtr = (u8 *) &gPrimBuffers + buffer * 0x3C00;
    gOverlayOt = (u32 *) &gOverlayOts + buffer * 9;
    ClearOTag(gOverlayOt, 9);
}

s32 ClearImage();

void ClearScreenTop(void) {
    s32 rect[2];

    ((RECT *) rect)->x = 0;
    ((RECT *) rect)->y = 0;
    ((RECT *) rect)->w = 0x200;
    ((RECT *) rect)->h = 0xA;
    ClearImage(rect, 0, 0, 0);
    ((RECT *) rect)->x = 0;
    ((RECT *) rect)->y = 0xF0;
    ((RECT *) rect)->w = 0x200;
    ((RECT *) rect)->h = 0xA;
    ClearImage(rect, 0, 0, 0);
}
