#include "common.h"

/* Named registers have to be declared before any function */
register s32 zero __asm__("$0");
register s32 returnAddress __asm__("$31");

/* Where it was called from. Nothing calls it. The original copies with `or`, which GCC only writes for a real OR. */
s32 GetReturnAddress(void) {
    return zero | returnAddress;
}

void printf(void) {
}

void __main(void) {
}
