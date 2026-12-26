#include "common.h"

/* Named registers, for a call that C cannot express: they have to be declared before any function, so this is a file of its own */
register s32 zero __asm__("$0");
register s32 biosFunction __asm__("$9");
register void *bios __asm__("$10");

/* BIOS call A(A0h): jumps to address 0xA0 with the function's number in $9. conf and exec stay where the caller put them. */
void WarmBoot(char *conf, char *exec) {
    bios = (void *) (zero + 0xA0);
    biosFunction = zero + 0xA0;
    goto *bios;
}

__asm__(".text\n\tnop"); /* unused word before the next file */
