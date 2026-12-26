#include "common.h"
#include "fighter.h"

s32 InitFightCamera();
s32 SetOrbitCamera();
s32 FollowFightersAtPitch();
s32 printf();
extern s16 gAttractViewStep;
extern s16 gAttractViewTimer;
extern s16 gAttractViewYaw;
extern s16 gAttractViewPitch;
extern s16 gAttractViewYawSpeed;
extern u32 gRandSeed;

void UpdateAttractViewA(s32 a, s32 b) {
    switch (gAttractViewStep) {
    case 0:
        InitFightCamera(a, b);
        gAttractViewPitch = 0x177;
        FollowFightersAtPitch(a, b, 0x177, 1);
        gAttractViewTimer = 600;
        gAttractViewStep++;
        break;
    case 1:
        FollowFightersAtPitch(a, b, gAttractViewPitch, 0);
        if (--gAttractViewTimer <= 0) {
            gAttractViewStep++;
        }
        break;
    case 2:
        gAttractViewPitch = -0x38;
        gRandSeed = (gRandSeed + 1) * 0x10DCD;
        gAttractViewYaw = gRandSeed >> 20;
        gRandSeed = (gRandSeed + 1) * 0x10DCD;
        gAttractViewYawSpeed = gRandSeed >> 16 < 0x8000 ? -1 : 1;
        SetOrbitCamera(a, b, gAttractViewYaw, -0x38, 1);
        gAttractViewTimer = 600;
        gAttractViewStep++;
        break;
    case 3:
        gAttractViewYaw += gAttractViewYawSpeed;
        SetOrbitCamera(a, b, gAttractViewYaw, gAttractViewPitch, 0);
        break;
    default:
        printf("Error! in hratrvw.c line:%d\nattract view A mode error(%d)\n", 0x4C, gAttractViewStep);
        break;
    }
}

void UpdateAttractViewB(void *a, void *b) {
    switch (gAttractViewStep) {
    case 0:
        InitFightCamera(a, b);
        gAttractViewTimer = 600;
        gAttractViewStep++;
        break;
    case 1:
        FollowFighters(a, b);
        gAttractViewTimer--;
        if (gAttractViewTimer <= 0) {
            gAttractViewStep++;
        }
        break;
    case 2:
        StartDemoCamera(1, a, b);
        gAttractViewTimer = 600;
        gAttractViewStep++;
        break;
    case 3:
        UpdateDemoCamera(a, b);
        break;
    default:
        printf("Error! in hratrvw.c line:%d\nattract view B mode error(%d)\n", 0x76, gAttractViewStep);
        break;
    }
}

void UpdateAttractViewC(void *a, void *b) {
    s32 step;

    switch (gAttractViewStep) {
    case 0:
        gAttractViewPitch = 0x238;
        gAttractViewYaw = (gRandSeed = (gRandSeed + 1) * 69069) >> 16 >> 4;
        step = 2;
        if ((gRandSeed = (gRandSeed + 1) * 69069) >> 16 <= 0x7FFF) {
            step = -2;
        }
        gAttractViewYawSpeed = step;
        SetOrbitCamera(a, b, gAttractViewYaw, gAttractViewPitch, 1);
        gAttractViewTimer = 600;
        gAttractViewStep++;
        break;
    case 1:
        gAttractViewYaw += gAttractViewYawSpeed;
        SetOrbitCamera(a, b, gAttractViewYaw, gAttractViewPitch, 0);
        gAttractViewTimer--;
        if (gAttractViewTimer <= 0) {
            gAttractViewStep++;
        }
        break;
    case 2:
        gAttractViewPitch = 0;
        FollowFightersAtPitch(a, b, gAttractViewPitch, 1);
        gAttractViewTimer = 600;
        gAttractViewStep++;
        break;
    case 3:
        FollowFightersAtPitch(a, b, gAttractViewPitch, 0);
        break;
    default:
        printf("Error! in hratrvw.c line:%d\nattract view C mode error(%d)\n", 0xC8, gAttractViewStep);
        break;
    }
}

extern s16 gSinTable[];

void UpdateAttractViewD(void *a, void *b) {
    switch (gAttractViewStep) {
    case 0:
        InitFightCamera(a, b);
        gAttractViewPitch = 0x200;
        FollowFightersAtPitch(a, b, gAttractViewPitch, 1);
        gAttractViewTimer = 600;
        gAttractViewStep++;
        break;
    case 1:
        gAttractViewPitch = 0x200 - gSinTable[(gAttractViewTimer * 2048 / 600) & 0xFFF] * 0x88 / 4096;
        FollowFightersAtPitch(a, b, gAttractViewPitch, 0);
        gAttractViewTimer--;
        if (gAttractViewTimer <= 0) {
            gAttractViewStep++;
        }
        break;
    case 2:
        StartDemoCamera(0, a, b);
        gAttractViewTimer = 600;
        gAttractViewStep++;
        break;
    case 3:
        UpdateDemoCamera(a, b);
        break;
    default:
        printf("Error! in hratrvw.c line:%d\nattract view D mode error(%d)\n", 0xF5, gAttractViewStep);
        break;
    }
}

void UpdateAttractView();
extern s16 gAttractView;
extern s16 gAttractViewStep;

void StartAttractView(view, p, q) s16 view; s32 p; s32 q; {
    gAttractView = view < 0 ? -view : view;
    gAttractView %= 4;
    gAttractViewStep = 0;
    ((s32 (*)()) UpdateAttractView)(p, q);
}

s32 HoldCameraAngle();
s32 ReleaseCameraAngle();
void UpdateAttractViewA();
void UpdateAttractViewB();
void UpdateAttractViewC();
void UpdateAttractViewD();
s32 printf();
extern s16 gAttractView;

void UpdateAttractView(Fighter *p, Fighter *q) {
    if ((p->isThrown == 0) && (q->isThrown == 0)) {
        ReleaseCameraAngle();
    } else {
        HoldCameraAngle();
    }
    switch (gAttractView) {
    case 0:
        UpdateAttractViewA(p, q);
        return;
    case 1:
        UpdateAttractViewB(p, q);
        return;
    case 2:
        UpdateAttractViewC(p, q);
        return;
    case 3:
        UpdateAttractViewD(p, q);
        return;
    default:
        printf("Error! in hratrvw.c line:%d\nattract demo view no error(%d)\n", 0x121, gAttractView);
        return;
    }
}
