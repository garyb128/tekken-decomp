#include "common.h"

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
