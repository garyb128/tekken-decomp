/* Restarts the console into the disc's menu. Sony object file, built with MIPS C 2.11 (see MIPS_CC in build.py).
   C first published in NotExactlySiev/aloha, src/main/boot.c. */
typedef unsigned int u32;
typedef void (*BootFn)(char *, char *);
void WarmBootDisc(char *exec, char *conf);
void WarmBoot(char *conf, char *exec); /* BIOS call A(A0h), WarmBoot */

char sSystemCnf[] = "SYSTEM.CNF";

void ReturnToDemoDisc(void) {
    strcpy((char *) 0xA000DF00, "PSDEMO");
    WarmBootDisc("PSX.EXE", "SYSTEM.CNF");
}

void RebootDisc(void) {
    WarmBootDisc("PSX.EXE", "SYSTEM.CNF");
}

void WarmBootDisc(char *exec, char *conf) {
    char execPath[20];
    char confPath[20];
    char unused[16];

    if (conf[0] == 0) {
        conf = sSystemCnf;
    }
    strcpy(execPath, "cdrom:");
    strcat(execPath, exec);
    strcat(execPath, ";1");
    strcpy(confPath, "cdrom:");
    strcat(confPath, conf);
    strcat(confPath, ";1");
    printf("def = %s conf = %s serial = %08x %08x\n", execPath, confPath, *(u32 *) 0xBFC00100, *(u32 *) 0xBFC00104);
    EnterCriticalSection();
    if (*(u32 *) 0xBFC00104 == 0x2000 && *(u32 *) 0xBFC00100 == 0x19940728) {
        (*(BootFn) 0xBFC0E228)(confPath, execPath);
    } else {
        WarmBoot(confPath, execPath);
    }
}
