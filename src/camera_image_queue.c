#include "common.h"
#include "fighter.h"

extern s16 gDemoCameraMode;
extern s16 gDemoCameraFrame;
extern s16 gDemoCameraAngle;
extern s16 gSinTable[];
s16 Atan2();
void CalcDemoCamera(Fighter *p, Fighter *q, s32 *out) {
    s16 h, dist;
    s16 sn, cs;
    u32 a; s32 b;

    switch (gDemoCameraMode) {
    case 0:
        h = -0x1388;
        dist = 0;
        break;
    case 1:
        h = gSinTable[(gDemoCameraFrame << 11) / 600 & 0xFFF] * 1500 / 4096 - 4500;
        dist = gDemoCameraFrame * 8000 / 600 - 4000;
        break;
    case 2:
        h = -2000 - gSinTable[(gDemoCameraFrame << 11) / 600 & 0xFFF] * 1000 / 4096;
        dist = gDemoCameraFrame * 8000 / 600 - 4000;
        break;
    }
    a = p->isThrown == 0 ? (gDemoCameraAngle = 0x400 - p->rotY / 16) : gDemoCameraAngle; a &= 0xFFF;
    sn = gSinTable[a];
    cs = gSinTable[a + 0x400];
    out[5] = p->rootX - cs * 5000 / 4096;
    out[6] = h;
    out[7] = p->rootZ - sn * 5000 / 4096;
    out[5] += dist * sn / 4096;
    out[7] -= dist * cs / 4096;
    out[1] = Atan2((q->rootX + p->rootX) / 2 - out[5], (q->rootZ + p->rootZ) / 2 - out[7]) - 0x400;
    b = -out[1] & 0xFFF;
    out[0] = Atan2((gSinTable[b] * (p->rootX - out[5]) + gSinTable[b + 0x400] * (p->rootZ - out[7])) / 4096, -out[6]) - 0x6C;
    out[2] = 0;
}

s32 SetCamera();
extern s32 gDemoCameraView[];

void StartDemoCamera(s32 mode, u16 *p, s32 q) {
    gDemoCameraMode = mode;
    gDemoCameraFrame = 0;
    gDemoCameraAngle = p[2];
    CalcDemoCamera((Fighter *) p, (Fighter *) q, gDemoCameraView);
    SetCamera(gDemoCameraView);
}

typedef struct { s32 a[9]; } Nine;
extern Nine gCamera;
extern u16 gCosTable[], gCameraPitchSin, gCameraPitchCos;

void UpdateDemoCamera(s32 a, s32 b) {
    Nine v;
    s32 unused[2];
    s32 i;

    CalcDemoCamera((Fighter *) a, (Fighter *) b, v.a);
    gCamera = v;
    i = v.a[0] & 0xFFF;
    gCameraPitchSin = gSinTable[i];
    gCameraPitchCos = gCosTable[i];
    if (++gDemoCameraFrame >= 600) {
        gDemoCameraFrame = 600;
    }
}

typedef struct { s32 x, y, z, w; } CamPos;

void CalcFramingCamera(Fighter *p, Fighter *q, CamPos *cam, s32 *out, CamPos *at) {
    CamPos v[2];
    CamPos w = { 0, 0, 0, 0 };
    CamPos *a, *b, *o;
    Fighter *r;
    s16 cs, sn, l, m, i, c2, s2;
    s32 ang, y, d, k, t, u, dx, dz, idx;

    out[2] = 0;
    out[1] = (Atan2((p->rootX + q->rootX) / 2 - at->x, (p->rootZ + q->rootZ) / 2 - at->z) - 0x400) << 16;
    ang = -out[1];
    s2 = gSinTable[ang / 65536 & 0xFFF];
    c2 = gSinTable[(ang / 65536 & 0xFFF) + 0x400];
    i = 0; r = p; o = v; do {
        s32 ax = r->rootX - cam->x; s32 az = r->rootZ - cam->z;
        o->x = (c2 * ax - s2 * az) / 4096;
        o->z = (s2 * ax + c2 * az) / 4096;
        r = q; i++; o++;
    } while (i < 2);
    if (v[0].x < v[1].x) {
        v[0].x -= 300;
        v[1].x += 300;
    } else {
        v[0].x += 300;
        v[1].x -= 300;
    }
    y = (p->rootY + q->rootY) / 2;
    if (y > -1000) {
        y = -1000;
    }
    out[0] = Atan2((v[0].z + v[1].z) / 2, y - cam->y) << 16;
    d = 5800 - (v[0].z > v[1].z ? v[1].z : v[0].z);
    w.z -= d; v[1].z += d; v[0].z += d; l = v[0].x * 955 / v[0].z; m = v[1].x * 955 / v[1].z;
    if (l < m) {
        a = &v[0];
        b = &v[1];
    } else {
        a = &v[1];
        b = &v[0];
    }
    if ((l - m < 0 ? m - l : l - m) > 300) {
        k = a->x;
        t = ((b->x - k) * 955 - (b->z - a->z) * 150) / 300;
        k -= -(t * 150) / 955;
        w.x = k;
        t = a->z - t;
        w.z += t;
        v[0].z -= t;
        v[1].z -= t;
    } else {
        w.x = v[0].x - (v[0].x - v[1].x) * v[0].z / (v[0].z + v[1].z);
    }
    idx = out[1] / 65536 + 0x400 & 0xFFF;
    cs = gSinTable[idx + 0x400];
    sn = gSinTable[idx];
    { s32 A, B, C, D; dz = cs * w.z; k = sn * w.z; C = sn * w.x; D = -cs * w.x; C += dz; D += k;
    out[5] = C / 4096 + cam->x;
    out[7] = D / 4096 + cam->z; }
    out[6] = cam->y;
}

typedef struct { s32 a[5]; s32 x, y, z, f20, f24; } Cam;
typedef struct { s32 x, y, z; } Vc;
extern Cam gDemoCamera;
extern Vc gDemoCameraTarget;
extern s16 gRandomCameraHeights[];
extern u16 gRandomCameraIndex;
extern u32 gRandSeed;

void StartRandomCamera(Fighter *p, Fighter *q) {
    Vc v;
    s32 a, b, r, i, c, x, y, z, r2;
    s16 sn, cs;

    gRandSeed = (gRandSeed + 1) * 69069;
    a = (gRandSeed >> 24) + 0x100;
    gRandSeed = (gRandSeed + 1) * 69069;
    b = (gRandSeed >> 16) > 0x7FFF ? -a : a;
    b -= p->rotY / 16 - 0x400;
    gRandSeed = (gRandSeed + 1) * 69069;
    if ((gRandSeed >> 16) > 0x7FFF) a = b; else a = b + 0x800;
    i = a & 0xFFF;
    cs = gSinTable[i + 0x400];
    sn = gSinTable[i];
    r = 5800;
    gDemoCamera.x = gDemoCameraTarget.x = (p->rootX + q->rootX) / 2 + ({ a = cs * r; if (a < 0) a += 4095; a >> 12; });
    gDemoCamera.z = gDemoCameraTarget.z = (p->rootZ + q->rootZ) / 2 + sn * r / 4096;
    c = gRandomCameraIndex & 3; gRandomCameraIndex = c;
    gDemoCamera.y = gRandomCameraHeights[gRandomCameraIndex];
    gRandomCameraIndex = c + 1;
    v.x = gDemoCamera.x; v.y = gDemoCamera.y; v.z = gDemoCamera.z;
    CalcFramingCamera(p, q, (CamPos *) &v, (s32 *) &gDemoCamera, (CamPos *) &gDemoCameraTarget);
    SetCameraFixed(&gDemoCamera);
}

void UpdateRandomCamera(Fighter *a, Fighter *b) {
    Cam c;
    Vc v;

    v.x = gDemoCamera.x;
    v.y = gDemoCamera.y;
    v.z = gDemoCamera.z;
    CalcFramingCamera(a, b, &v, &c, &gDemoCameraTarget);
    gDemoCamera.x += (c.x - gDemoCamera.x) * 20 / 128;
    gDemoCamera.y += (c.y - gDemoCamera.y) * 20 / 128;
    gDemoCamera.z += (c.z - gDemoCamera.z) * 20 / 128;
    {
        s32 *p = &gDemoCamera.a[0];
        s32 t = *p;

        *p = !((c.a[0] / 65536 - t / 65536) & 0x800) ? t + ((c.a[0] / 65536 - t / 65536) & 0xFFF) * 10240 : t + ((c.a[0] / 65536 - t / 65536) | -0x1000) * 10240;
    }
    {
        s32 *p = &gDemoCamera.a[1];
        s32 t = *p;

        *p = !((c.a[1] / 65536 - t / 65536) & 0x800) ? t + ((c.a[1] / 65536 - t / 65536) & 0xFFF) * 10240 : t + ((c.a[1] / 65536 - t / 65536) | -0x1000) * 10240;
    }
    {
        s32 *p = &gDemoCamera.a[2];
        s32 t = *p;

        *p = !((c.a[2] / 65536 - t / 65536) & 0x800) ? t + ((c.a[2] / 65536 - t / 65536) & 0xFFF) * 10240 : t + ((c.a[2] / 65536 - t / 65536) | -0x1000) * 10240;
    }
    SetCameraFixed(&gDemoCamera);
}

INCLUDE_RODATA("asm/nonmatchings/camera_image_queue", gRandomCameraHeights);

INCLUDE_RODATA("asm/nonmatchings/camera_image_queue", gReplayCameraHeights);

typedef struct { s32 x, y, z, w; } Vec4;
typedef struct { s16 player, rotX, rotY, rotZ; u8 p8[0x18]; s16 roundResult; u8 p22[0x2B6]; Vc rootPos; } Fj;
#define RND() ((gRandSeed = (gRandSeed + 1) * 0x10DCD) >> 16)
extern s32 gReplayCameraMagic;
extern char sP1Won[];
extern char sP2Won[];
extern u16 gReplayCameraIndex;
extern s16 gReplayCameraHeights[];

void StartReplayCamera(Fj *a, Fj *b) {
    Vc v;
    Fj *c;
    s32 ang;
    s32 t;
    s32 d;
    s16 r2;
    s32 n;
    s16 co;
    s16 si;
    s32 unused[2];
    if (gReplayCameraMagic != 0x12345678) {
        gReplayCameraMagic = 0x12345678;
        if (a->roundResult == 1) {
            printf(sP1Won);
            c = a;
        } else if (b->roundResult == 1) {
            printf(sP2Won);
            c = b;
        } else {
            printf("maybe double K.O.?");
            c = b;
            if (RND() < 0x8000) {
                c = a;
            }
        }
        d = (RND() >> 7) + 398;
        t = d;
        t = RND() > 0x7FFF ? -d : t;
        d = t - (c->rotY / 16 - 0x400);
        r2 = d;
        r2 = RND() < 0x8000 ? r2 + 0x800 : d;
        n = r2 & 0xFFF;
        co = ((s16 *) &gCosTable)[n];
        si = gSinTable[n];
        d = 0x16A8;
        gDemoCamera.x = gDemoCameraTarget.x = (a->rootPos.x + b->rootPos.x) / 2 + co * d / 4096;
        gDemoCamera.z = gDemoCameraTarget.z = (a->rootPos.z + b->rootPos.z) / 2 + si * d / 4096;
        gReplayCameraIndex &= 3;
        gDemoCamera.y = gReplayCameraHeights[gReplayCameraIndex];
        gReplayCameraIndex++;
        v.x = gDemoCamera.x;
        v.y = gDemoCamera.y;
        v.z = gDemoCamera.z;
        CalcFramingCamera(a, b, &v, &gDemoCamera, &gDemoCameraTarget);
        SetCameraFixed(&gDemoCamera);
    }
}

extern s32 gReplayCameraMagic;

void UpdateReplayCamera(Fighter *a, Fighter *b) {
    Cam c;
    Vc v;

    gReplayCameraMagic = 0;
    v.x = gDemoCamera.x;
    v.y = gDemoCamera.y;
    v.z = gDemoCamera.z;
    CalcFramingCamera(a, b, &v, &c, &gDemoCameraTarget);
    gDemoCamera.x += (c.x - gDemoCamera.x) * 5 / 128;
    gDemoCamera.y += (c.y - gDemoCamera.y) * 5 / 128;
    gDemoCamera.z += (c.z - gDemoCamera.z) * 5 / 128;
    {
        s32 *p = &gDemoCamera.a[0];
        s32 t = *p;

        *p = !((c.a[0] / 65536 - t / 65536) & 0x800) ? t + ((c.a[0] / 65536 - t / 65536) & 0xFFF) * 2560 : t + ((c.a[0] / 65536 - t / 65536) | -0x1000) * 2560;
    }
    {
        s32 *p = &gDemoCamera.a[1];
        s32 t = *p;

        *p = !((c.a[1] / 65536 - t / 65536) & 0x800) ? t + ((c.a[1] / 65536 - t / 65536) & 0xFFF) * 2560 : t + ((c.a[1] / 65536 - t / 65536) | -0x1000) * 2560;
    }
    {
        s32 *p = &gDemoCamera.a[2];
        s32 t = *p;

        *p = !((c.a[2] / 65536 - t / 65536) & 0x800) ? t + ((c.a[2] / 65536 - t / 65536) & 0xFFF) * 2560 : t + ((c.a[2] / 65536 - t / 65536) | -0x1000) * 2560;
    }
    SetCameraFixed(&gDemoCamera);
}

typedef struct { s32 v[5], t[3]; } Mw;
extern Mw gReplayCamera;
extern s16 gSwoopFrame;
extern s32 gSwoopRotX;
extern s32 gSwoopRotY;
extern s32 gSwoopRotZ;
extern s32 gSwoopTargetX;
extern s32 gSwoopTargetY;
extern s32 gSwoopTargetZ;
extern s32 gSwoopFromX;
extern s32 gSwoopFromY;
extern s32 gSwoopFromZ;
extern s32 gSwoopMidX;
extern s32 gSwoopMidY;
extern s32 gSwoopMidZ;
extern s32 gSwoopToX;
extern s32 gSwoopToY;
extern s32 gSwoopToZ;

void StartSwoopCamera(Fighter *p) {
    s32 a;
    s16 s, c;

    gSwoopFrame = 0;
    gSwoopTargetX = p->rootX;
    gSwoopTargetY = -1100;
    gSwoopTargetZ = p->rootZ;
    GetFightCamera(&gReplayCamera);
    gSwoopRotX = gReplayCamera.v[0] << 16;
    gSwoopRotY = gReplayCamera.v[1] << 16;
    gSwoopRotZ = gReplayCamera.v[2] << 16;
    s = gSinTable[(0x400 - p->rotY / 16) & 0xFFF];
    c = gSinTable[((0x400 - p->rotY / 16) & 0xFFF) + 0x400];
    gSwoopFromX = gReplayCamera.t[0];
    gSwoopFromY = gReplayCamera.t[1];
    gSwoopFromZ = gReplayCamera.t[2];
    gSwoopMidX = c * 18000 / 4096 + gSwoopTargetX;
    gSwoopMidY = (gSwoopFromY + gSwoopTargetY) / 2;
    gSwoopMidZ = s * 18000 / 4096 + gSwoopTargetZ;
    gSwoopToX = c * 6000 / 4096 + gSwoopTargetX;
    gSwoopToY = gSwoopTargetY;
    gSwoopToZ = s * 6000 / 4096 + gSwoopTargetZ;
    gSwoopFromX += gSwoopFromX - gSwoopMidX;
    gSwoopFromY += gSwoopFromY - gSwoopMidY;
    gSwoopFromZ += gSwoopFromZ - gSwoopMidZ;
    gSwoopToX += gSwoopToX - gSwoopMidX;
    gSwoopToY += gSwoopToY - gSwoopMidY;
    gSwoopToZ += gSwoopToZ - gSwoopMidZ;
    gSwoopMidX -= gSwoopFromX;
    gSwoopMidY -= gSwoopFromY;
    gSwoopMidZ -= gSwoopFromZ;
    gSwoopToX -= gSwoopFromX;
    gSwoopToY -= gSwoopFromY;
    gSwoopToZ -= gSwoopFromZ;
}

extern s32 gSwoopStepX;
extern s32 gSwoopStepY;
extern s32 gSwoopStepZ;
#define TURN(out, in, from) { \
    s32 d, w, r; \
    d = (in) - (from); \
    w = d & 0xFFF; \
    r = w; \
    if (d & 0x800) r = w | -0x1000; \
    out = (from) + r * k / 0x8000; \
    w = 0; \
}

void UpdateSwoopCamera(void) {
    s32 k, u, v;
    s32 x, y, z;
    s32 dx, dz;
    s16 ax;
    s16 az, ay;

    if (gSwoopFrame < 0xAF) {
        gSwoopFrame++;
    }
    k = (gSwoopFrame << 15) / 175;
    if (k > 0x8000) {
        k = 0x8000;
    }
    k = (((s16 *) &gCosTable)[(k / 16 + 0x800) & 0xFFF] + 0x1000) * 4;
    u = (0x8000 - k) * k / 0x8000 + 0x4000;
    v = k * k / 0x8000 / 2;
    x = (u * gSwoopMidX + v * gSwoopToX) / 0x8000 + gSwoopFromX;
    y = (u * gSwoopMidY + v * gSwoopToY) / 0x8000 + gSwoopFromY;
    z = (u * gSwoopMidZ + v * gSwoopToZ) / 0x8000 + gSwoopFromZ;
    if (gSwoopFrame < 0xB1) {
        gSwoopStepX = (x - gReplayCamera.t[0]) / 8;
        gSwoopStepY = (y - gReplayCamera.t[1]) / 8;
        gSwoopStepZ = (z - gReplayCamera.t[2]) / 8;
    }
    gReplayCamera.t[0] += gSwoopStepX;
    gReplayCamera.t[1] += gSwoopStepY;
    gReplayCamera.t[2] += gSwoopStepZ;
    dx = gSwoopTargetX - gReplayCamera.t[0];
    dz = gSwoopTargetZ - gReplayCamera.t[2];
    ax = Atan2(SquareRoot0(dx * dx + dz * dz), gSwoopTargetY - gReplayCamera.t[1]);
    ay = Atan2(dx, dz) - 0x400;
    az = 0;
    if (k <= 0x8000) {
        TURN(ax, ax, gReplayCamera.v[0])
        TURN(ay, ay, gReplayCamera.v[1])
        TURN(az, 0, gReplayCamera.v[2])
    }
    gSwoopRotX += ((ax << 16) - gSwoopRotX) * 48 / 128;
    gSwoopRotY += ((ay << 16) - gSwoopRotY) * 48 / 128;
    gSwoopRotZ += ((az << 16) - gSwoopRotZ) * 48 / 128;
    gReplayCamera.v[0] = gSwoopRotX / 0x10000;
    gReplayCamera.v[1] = gSwoopRotY / 0x10000;
    gReplayCamera.v[2] = gSwoopRotZ / 0x10000;
    SetCamera(&gReplayCamera);
}

void func_800624C4(void) {
}

void func_800624CC(void) {
}

void func_800624D4(void) {
}

void func_800624DC(void) {
}

void func_800624E4(void) {
}

void func_800624EC(void) {
}

void func_800624F4(void) {
}

void func_800624FC(void) {
}

void func_80062504(void) {
}

typedef struct { s16 type, unk2; RECT rect; } Request;
typedef struct { s16 type, unk2; s32 data; RECT rect; } DataRequest;
extern s32 gImageQueueCount;
extern s32 * gImageQueueTail;

s32 QueueLoadImage(RECT *rect, s32 data) {
    if (gImageQueueCount < 20)
    {
        DataRequest *p = (DataRequest *) gImageQueueTail;
        p->type = 1;
        p->data = data;
        p->rect.x = rect->x;
        p->rect.y = rect->y;
        p->rect.w = rect->w;
        p->rect.h = rect->h;
        gImageQueueCount++;
        gImageQueueTail = (Request *) (p + 1);
        return 0;
    }
    if (gImageQueueTail)
    {
        return 1;
    }
    else
    {
        return 1;
    }
}

typedef struct { s16 type, unk2; RECT rect; s16 x, y; } MoveRequest;

s32 QueueMoveImage(RECT *rect, s32 x, s32 y) {
    s32 full;
    if (gImageQueueCount < 20)
    {
        MoveRequest *p = (MoveRequest *) gImageQueueTail;
        p->type = 2;
        p->rect.x = rect->x;
        p->rect.y = rect->y;
        p->rect.w = rect->w;
        if (p && p)
        {
        }
        p->rect.h = rect->h;
        p->x = x;
        p->y = y;
        gImageQueueCount++;
        gImageQueueTail = (Request *) (p + 1);
        return 0;
    }
    else
    {
        return 1;
    }
    return full;
}

s32 QueueStoreImage(RECT *rect, s32 data) {
    s32 full;
    if (gImageQueueCount < 20)
    {
        DataRequest *p = (DataRequest *) gImageQueueTail;
        p->type = 3;
        p->data = data;
        p->rect.x = rect->x;
        p->rect.y = rect->y;
        p->rect.w = rect->w;
        p->rect.h = rect->h;
        gImageQueueCount++;
        gImageQueueTail = (Request *) (p + 1);
        return 0;
    }
    else
        if (rect->w)
    {
        return 1;
    }
    else
    {
        return 1;
    }
    return full;
}

s32 QueueClearImage(RECT *rect) {
    Request *p;

    if (gImageQueueCount >= 20) {
        return 1;
    }
    p = gImageQueueTail;
    p->type = 4;
    p->rect.x = rect->x;
    p->rect.y = rect->y;
    p->rect.w = rect->w;
    p->rect.h = rect->h;
    gImageQueueCount++;
    gImageQueueTail = p + 1;
    return 0;
}

s32 QueueLoadImageReset(RECT *rect, s32 data) {
    DataRequest *p;

    if (gImageQueueCount >= 20) {
        return 1;
    }
    p = (DataRequest *) gImageQueueTail;
    p->type = 5;
    p->data = data;
    p->rect.x = rect->x;
    p->rect.y = rect->y;
    p->rect.w = rect->w;
    p->rect.h = rect->h;
    gImageQueueCount++;
    gImageQueueTail = (Request *) (p + 1);
    return 0;
}

extern s32 *gImageQueueTail;
extern s32 gImageQueueCount;
extern s32 gImageQueue;

void InitImageQueue(void) {
    gImageQueueTail = &gImageQueue;
    gImageQueueCount = 0;
}
