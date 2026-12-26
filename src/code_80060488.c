#include "common.h"
#include "fighter.h"

extern s16 D_800B7CCC;
extern s16 D_800B7CD4;
extern s16 D_800B7CDC;
extern s16 gSinTable[];
s16 Atan2();
void CalcDemoCamera(Fighter *p, Fighter *q, s32 *out) {
    s16 h, dist;
    s16 sn, cs;
    u32 a; s32 b;

    switch (D_800B7CCC) {
    case 0:
        h = -0x1388;
        dist = 0;
        break;
    case 1:
        h = gSinTable[(D_800B7CD4 << 11) / 600 & 0xFFF] * 1500 / 4096 - 4500;
        dist = D_800B7CD4 * 8000 / 600 - 4000;
        break;
    case 2:
        h = -2000 - gSinTable[(D_800B7CD4 << 11) / 600 & 0xFFF] * 1000 / 4096;
        dist = D_800B7CD4 * 8000 / 600 - 4000;
        break;
    }
    a = p->isThrown == 0 ? (D_800B7CDC = 0x400 - p->rotY / 16) : D_800B7CDC; a &= 0xFFF;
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
extern s32 D_800DE028[];

void StartDemoCamera(s32 mode, u16 *p, s32 q) {
    D_800B7CCC = mode;
    D_800B7CD4 = 0;
    D_800B7CDC = p[2];
    CalcDemoCamera((Fighter *) p, (Fighter *) q, D_800DE028);
    SetCamera(D_800DE028);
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
    if (++D_800B7CD4 >= 600) {
        D_800B7CD4 = 600;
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
extern Vc D_800DE078;
extern s16 D_80019F78[];
extern u16 D_800B7528;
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
    gDemoCamera.x = D_800DE078.x = (p->rootX + q->rootX) / 2 + ({ a = cs * r; if (a < 0) a += 4095; a >> 12; });
    gDemoCamera.z = D_800DE078.z = (p->rootZ + q->rootZ) / 2 + sn * r / 4096;
    c = D_800B7528 & 3; D_800B7528 = c;
    gDemoCamera.y = D_80019F78[D_800B7528];
    D_800B7528 = c + 1;
    v.x = gDemoCamera.x; v.y = gDemoCamera.y; v.z = gDemoCamera.z;
    CalcFramingCamera(p, q, (CamPos *) &v, (s32 *) &gDemoCamera, (CamPos *) &D_800DE078);
    SetCameraFixed(&gDemoCamera);
}

void UpdateRandomCamera(Fighter *a, Fighter *b) {
    Cam c;
    Vc v;

    v.x = gDemoCamera.x;
    v.y = gDemoCamera.y;
    v.z = gDemoCamera.z;
    CalcFramingCamera(a, b, &v, &c, &D_800DE078);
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

INCLUDE_RODATA("asm/nonmatchings/code_80060488", D_80019F78);

INCLUDE_RODATA("asm/nonmatchings/code_80060488", D_80019F80);

typedef struct { s32 x, y, z, w; } Vec4;
typedef struct { s16 player, rotX, rotY, rotZ; u8 p8[0x18]; s16 roundResult; u8 p22[0x2B6]; Vc rootPos; } Fj;
#define RND() ((gRandSeed = (gRandSeed + 1) * 0x10DCD) >> 16)
extern s32 D_800B7CE4;
extern char D_800B752C[];
extern char D_800B7534[];
extern u16 D_800B752A;
extern s16 D_80019F80[];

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
    if (D_800B7CE4 != 0x12345678) {
        D_800B7CE4 = 0x12345678;
        if (a->roundResult == 1) {
            printf(D_800B752C);
            c = a;
        } else if (b->roundResult == 1) {
            printf(D_800B7534);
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
        gDemoCamera.x = D_800DE078.x = (a->rootPos.x + b->rootPos.x) / 2 + co * d / 4096;
        gDemoCamera.z = D_800DE078.z = (a->rootPos.z + b->rootPos.z) / 2 + si * d / 4096;
        D_800B752A &= 3;
        gDemoCamera.y = D_80019F80[D_800B752A];
        D_800B752A++;
        v.x = gDemoCamera.x;
        v.y = gDemoCamera.y;
        v.z = gDemoCamera.z;
        CalcFramingCamera(a, b, &v, &gDemoCamera, &D_800DE078);
        SetCameraFixed(&gDemoCamera);
    }
}

extern s32 D_800B7CE4;

void UpdateReplayCamera(Fighter *a, Fighter *b) {
    Cam c;
    Vc v;

    D_800B7CE4 = 0;
    v.x = gDemoCamera.x;
    v.y = gDemoCamera.y;
    v.z = gDemoCamera.z;
    CalcFramingCamera(a, b, &v, &c, &D_800DE078);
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
extern s16 D_800B7D1C;
extern s32 D_800B7D04;
extern s32 D_800B7D0C;
extern s32 D_800B7D14;
extern s32 D_800B7D24;
extern s32 D_800B7D2C;
extern s32 D_800B7D34;
extern s32 D_800B7D3C;
extern s32 D_800B7D44;
extern s32 D_800B7D4C;
extern s32 D_800B7D54;
extern s32 D_800B7D5C;
extern s32 D_800B7D64;
extern s32 D_800B7D6C;
extern s32 D_800B7D74;
extern s32 D_800B7D7C;

void StartSwoopCamera(Fighter *p) {
    s32 a;
    s16 s, c;

    D_800B7D1C = 0;
    D_800B7D24 = p->rootX;
    D_800B7D2C = -1100;
    D_800B7D34 = p->rootZ;
    GetFightCamera(&gReplayCamera);
    D_800B7D04 = gReplayCamera.v[0] << 16;
    D_800B7D0C = gReplayCamera.v[1] << 16;
    D_800B7D14 = gReplayCamera.v[2] << 16;
    s = gSinTable[(0x400 - p->rotY / 16) & 0xFFF];
    c = gSinTable[((0x400 - p->rotY / 16) & 0xFFF) + 0x400];
    D_800B7D3C = gReplayCamera.t[0];
    D_800B7D44 = gReplayCamera.t[1];
    D_800B7D4C = gReplayCamera.t[2];
    D_800B7D54 = c * 18000 / 4096 + D_800B7D24;
    D_800B7D5C = (D_800B7D44 + D_800B7D2C) / 2;
    D_800B7D64 = s * 18000 / 4096 + D_800B7D34;
    D_800B7D6C = c * 6000 / 4096 + D_800B7D24;
    D_800B7D74 = D_800B7D2C;
    D_800B7D7C = s * 6000 / 4096 + D_800B7D34;
    D_800B7D3C += D_800B7D3C - D_800B7D54;
    D_800B7D44 += D_800B7D44 - D_800B7D5C;
    D_800B7D4C += D_800B7D4C - D_800B7D64;
    D_800B7D6C += D_800B7D6C - D_800B7D54;
    D_800B7D74 += D_800B7D74 - D_800B7D5C;
    D_800B7D7C += D_800B7D7C - D_800B7D64;
    D_800B7D54 -= D_800B7D3C;
    D_800B7D5C -= D_800B7D44;
    D_800B7D64 -= D_800B7D4C;
    D_800B7D6C -= D_800B7D3C;
    D_800B7D74 -= D_800B7D44;
    D_800B7D7C -= D_800B7D4C;
}

extern s32 D_800B7CEC;
extern s32 D_800B7CF4;
extern s32 D_800B7CFC;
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

    if (D_800B7D1C < 0xAF) {
        D_800B7D1C++;
    }
    k = (D_800B7D1C << 15) / 175;
    if (k > 0x8000) {
        k = 0x8000;
    }
    k = (((s16 *) &gCosTable)[(k / 16 + 0x800) & 0xFFF] + 0x1000) * 4;
    u = (0x8000 - k) * k / 0x8000 + 0x4000;
    v = k * k / 0x8000 / 2;
    x = (u * D_800B7D54 + v * D_800B7D6C) / 0x8000 + D_800B7D3C;
    y = (u * D_800B7D5C + v * D_800B7D74) / 0x8000 + D_800B7D44;
    z = (u * D_800B7D64 + v * D_800B7D7C) / 0x8000 + D_800B7D4C;
    if (D_800B7D1C < 0xB1) {
        D_800B7CEC = (x - gReplayCamera.t[0]) / 8;
        D_800B7CF4 = (y - gReplayCamera.t[1]) / 8;
        D_800B7CFC = (z - gReplayCamera.t[2]) / 8;
    }
    gReplayCamera.t[0] += D_800B7CEC;
    gReplayCamera.t[1] += D_800B7CF4;
    gReplayCamera.t[2] += D_800B7CFC;
    dx = D_800B7D24 - gReplayCamera.t[0];
    dz = D_800B7D34 - gReplayCamera.t[2];
    ax = Atan2(SquareRoot0(dx * dx + dz * dz), D_800B7D2C - gReplayCamera.t[1]);
    ay = Atan2(dx, dz) - 0x400;
    az = 0;
    if (k <= 0x8000) {
        TURN(ax, ax, gReplayCamera.v[0])
        TURN(ay, ay, gReplayCamera.v[1])
        TURN(az, 0, gReplayCamera.v[2])
    }
    D_800B7D04 += ((ax << 16) - D_800B7D04) * 48 / 128;
    D_800B7D0C += ((ay << 16) - D_800B7D0C) * 48 / 128;
    D_800B7D14 += ((az << 16) - D_800B7D14) * 48 / 128;
    gReplayCamera.v[0] = D_800B7D04 / 0x10000;
    gReplayCamera.v[1] = D_800B7D0C / 0x10000;
    gReplayCamera.v[2] = D_800B7D14 / 0x10000;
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
