#include "common.h"
#include "fighter.h"

typedef struct { s32 x, y, z, tx, ty, tz, a, b; } View;
extern View gWinCameraB;
extern s16 gSinTable[];
extern s16 gWinCameraDriftX;
extern s16 gWinCameraDriftZ;

INCLUDE_RODATA("asm/nonmatchings/hrmainvw", gCameraPitches);

typedef struct { s32 rx, ry, rz, a, b, x, y, z, c; } Cam;
typedef struct { s32 x, y, z; } Vec3;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { u8 p0[0xC]; u32 bits; } MoveInfo;
typedef struct { u8 p0[0x2C]; MoveInfo *motion; u8 p30[0x664]; s32 headX, headY, headZ; } LocalFighter;
extern Cam gFightCamera, gDebugCamera, gCamera;
extern Vec3 gCameraTargets[2];
extern s16 gCameraPitchSin, gCameraPitchCos;
extern s32 gCameraYaw, gCameraPitch, gDebugViewHeight;
extern u16 gDebugView;
extern u16 gPadHeld, gPadPressed;
s16 Atan2();

#define SIN(t) gSinTable[(t) & 0xFFF]
#define COS(t) gSinTable[((t) & 0xFFF) + 0x400]
/* Add angle v, wrapped to -0x800..0x7FF, times k. */
#define TURN(out, v, k) { \
    s32 d = (v), w = d & 0xFFF; \
    out += !(d & 0x800) ? w * (k) : (w | -0x1000) * (k); \
}
#define ABS(x) ((x) >= 0 ? (x) : -(x))

void UpdateFightView(a, b, yaw, pitch, now) LocalFighter *a; LocalFighter *b; s16 yaw; s16 pitch; u16 now; {
    Vec3 mid;
    s32 mx, mz, t, dx, dz, sn, cs, w, cy, sy;
    s16 sx, cx;
    s32 near, high, k, lo, ry, edgeY, edgeZ;
    s16 scale2;
    s32 p1, p2, p3, p4, s2, ez;
    s16 i, scale;
    s32 rx, rz, z, ex, x2, z2, nearest, y, hi, back, g, h;
    s32 rr, ll, csp, vz, vy, c2, sp, d, turn, fx, fz, sz;
    s16 cs2, sn2;
    s32 ang;
    VECTOR v = {0, 0, 0, 0};

    mx = (gCameraTargets[0].x + gCameraTargets[1].x) / 2;
    mz = (gCameraTargets[0].z + gCameraTargets[1].z) / 2;
    t = yaw - gFightCamera.ry;
    dx = gFightCamera.x - mx;
    dz = gFightCamera.z - mz;
    w = t & 0xFFF;
    ang = w;
    if (t & 0x800) {
        ang = w | -0x1000;
    }
    sn = SIN(ang);
    cs = COS(ang);
    mid.x = (cs * dx - sn * dz) / 4096 + mx;
    mid.z = (sn * dx + cs * dz) / 4096 + mz;
    mid.y = gFightCamera.y;
    {
        Vec3 pos = {0, 0, 0};
        Vec3 rel[2];
        s32 depth[2];
        Vec3 *left, *right;
        LocalFighter *m;

        cy = COS(-yaw);
        sy = SIN(-yaw);
        sx = SIN(-pitch);
        cx = COS(-pitch);
        for (m = a, i = 0; i < 2; i++, m = b) {
            rx = gCameraTargets[i].x - mid.x;
            rz = gCameraTargets[i].z - mid.z;
            ry = gCameraTargets[i].y - mid.y;
            rel[i].x = (cy * rx - sy * rz) / 4096;
            z = (sy * rx + cy * rz) / 4096;
            if (rel[i].x >= 0) {
                rel[i].x += 300;
            } else {
                rel[i].x -= 300;
            }
            if (m->motion->bits & 0x1000000) {
                ex = m->headX - mid.x;
                ez = m->headZ - mid.z;
                x2 = (cy * ex - sy * ez) / 4096;
                z2 = (sy * ex + cy * ez) / 4096;
                if (abs(x2) > abs(rel[i].x)) {
                    rel[i].x = x2;
                }
                if (z2 < z) {
                    z = z2;
                }
            }
            depth[i] = z;
            rel[i].z = (cx * z - sx * ry) / 4096;
            rel[i].y = (sx * z + cx * ry) / 4096;
        }
        nearest = depth[0];
        if (depth[1] < nearest) {
            nearest = depth[1];
        }
        y = -450 - mid.y;
        near = (cx * nearest - sx * y) / 4096;
        high = (sx * nearest + cx * y) / 4096;
        y = -880 - mid.y;
        y = (cx * nearest - sx * y) / 4096;
        back = 7503 - y;
        lo = rel[0].x * 955 / (back + rel[0].z);
        hi = rel[1].x * 955 / (back + rel[1].z);
        rel[0].z += back;
        pos.z -= back;
        near += back;
        rel[1].z += back;
        if (lo < hi) {
            left = &rel[0];
            right = &rel[1];
        } else {
            left = &rel[1];
            right = &rel[0];
            lo ^= hi;
            hi ^= lo;
            lo ^= hi;
        }
        if (ABS(lo - hi) - 408 > 0) {
            g = ((right->x - left->x) * 955 - (right->z - left->z) * 204) / 408;
            pos.x = left->x - g * -204 / 955;
            h = left->z - g;
            pos.z += h;
            rel[0].z -= h;
            rel[1].z -= h;
            near -= h;
        } else {
            rr = right->z * 124 / 955;
            ll = left->z * -124 / 955;
            if (rr - (right->x - left->x) < ll) {
                pos.x = left->x - (left->x - right->x) * left->z / (left->z + right->z);
            } else if (lo < -124) {
                pos.x = left->x - ll;
            } else if (hi >= 125) {
                pos.x = right->x - rr;
            }
        }
        scale2 = COS(pitch) * 103 / 4096;
        scale = scale2;
        scale2 += 128;
        if ((s16) (rel[0].y * 955 / rel[0].z) < (s16) (rel[1].y * 955 / rel[1].z)) {
            edgeY = rel[0].y;
            edgeZ = rel[0].z;
        } else {
            edgeY = rel[1].y;
            edgeZ = rel[1].z;
        }
        k = edgeZ - near;
        k = (k * (scale - scale2) - (edgeY - high) * 955) / scale2 - near;
        if (k > 0) {
            near += k;
            pos.z -= k;
            rel[0].z += k;
            rel[1].z += k;
        }
        pos.y = high - scale * near / 955;
        w = SIN(pitch);
        csp = COS(pitch);
        vz = (csp * pos.z - w * pos.y) / 4096;
        vy = (w * pos.z + csp * pos.y) / 4096;
        c2 = COS(yaw);
        s2 = SIN(yaw);
        p1 = c2 * pos.x;
        p2 = s2 * pos.x;
        s2 = -s2;
        p3 = vz * s2;
        p4 = vz * c2;
        v.vx = (p1 + p3) / 4096;
        v.vz = (p2 + p4) / 4096;
        v.vy = vy;
    }
    v.vx = mid.x - gFightCamera.x + v.vx;
    v.vy = mid.y - gFightCamera.y + v.vy;
    v.vz = mid.z - gFightCamera.z + v.vz;
    if (now) {
        gCameraYaw = yaw << 16;
        gCameraPitch = pitch << 16;
        gFightCamera.x += v.vx;
        gFightCamera.y += v.vy;
        gFightCamera.z += v.vz;
    } else {
        turn = Atan2(v.vx, v.vz) - 0x400;
        d = (gFightCamera.ry - turn) & 0xFFF;
        if (d >= 0x800) {
            d = 0x1000 - d;
        }
        if (d >= 0x400) {
            sp = 20;
        } else {
            sp = d / 64 + 4;
        }
        TURN(gCameraYaw, yaw - gFightCamera.ry, sp << 9);
        TURN(gCameraPitch, pitch - gFightCamera.rx, sp << 9);
        gFightCamera.x += sp * v.vx / 128;
        gFightCamera.y += sp * v.vy / 128;
        gFightCamera.z += sp * v.vz / 128;
    }
    gFightCamera.ry = gCameraYaw / 65536;
    gFightCamera.rx = gCameraPitch / 65536;
    gFightCamera.rz = 0;
    switch ((s16) gDebugView) {
    case 0:
        gCamera = gFightCamera;
        gCameraPitchSin = SIN(gFightCamera.rx);
        gCameraPitchCos = COS(gFightCamera.rx);
        break;
    case 1: {
        Cam cam;

        DebugPrintf("%cdebug view\n", 1);
        if (gPadHeld & 2) {
            if (gPadHeld & 0x1000) {
                gDebugViewHeight -= 200;
            }
            if (gPadHeld & 0x4000) {
                gDebugViewHeight += 200;
            }
        }
        cam.rx = 1012;
        cam.rz = 0;
        cam.x = (gCameraTargets[0].x + gCameraTargets[1].x) / 2;
        cam.z = (gCameraTargets[0].z + gCameraTargets[1].z) / 2;
        cam.y = gDebugViewHeight;
        cam.ry = gFightCamera.ry;
        SetCamera(&cam);
        if (gPadPressed & 1) {
            gDebugView++;
            gDebugCamera = gFightCamera;
        }
        break;
    }
    case 2: {
        u16 *pad;

        DebugPrintf("%cdebug view\n", 1);
        cs2 = COS(gDebugCamera.ry);
        sn2 = SIN(gDebugCamera.ry);
        fz = cs2 * 70 / 4096;
        sz = sn2 * 70 / 4096;
        fx = -sz;
        pad = &gPadHeld;
        if (*pad & 2) {
            if (*pad & 0x10) {
                gDebugCamera.x += fx;
                gDebugCamera.z += fz;
            }
            if (*pad & 0x40) {
                gDebugCamera.x -= fx;
                gDebugCamera.z -= fz;
            }
            if (*pad & 0x20) {
                gDebugCamera.x += fz;
                gDebugCamera.z += sz;
            }
            if (*pad & 0x80) {
                gDebugCamera.x -= fz;
                gDebugCamera.z -= sz;
            }
            if (*pad & 4) {
                gDebugCamera.rx += 5;
            }
            if (*pad & 8) {
                gDebugCamera.rx -= 5;
            }
            if (*pad & 0x1000) {
                gDebugCamera.y -= 70;
            }
            if (*pad & 0x4000) {
                gDebugCamera.y += 70;
            }
            if (*pad & 0x8000) {
                gDebugCamera.ry += 5;
            }
            if (*pad & 0x2000) {
                gDebugCamera.ry -= 5;
            }
        }
        SetCamera(&gDebugCamera);
        if (gPadPressed & 1) {
            gDebugView = 0;
        }
        break;
    }
    default:
        printf("Error! in hrmainvw.c line:%d\nview mode error.(%d)\n", 790, (s16) gDebugView);
        break;
    }
}

extern s32 gCameraAngle;
extern s16 gCameraPitchIndex;
extern s16 gCameraPitches[];

void UpdateFollowCamera(a, b, c) void *a; void *b; s16 c; {
    s16 r = UpdateCameraAngle(a, b, c);
    s16 p = gCameraAngle / 65536;
    s16 q = gCameraPitches[gCameraPitchIndex];
    s32 f = c != 0 || r != 0;

    UpdateFightView(a, b, p, q, f);
}

void UpdateFollowCamera();

void FollowFighters(s32 p, s32 q) {
    UpdateFollowCamera(p, q, 0);
}

void SetOrbitCamera(a, b, c, d, e) s32 a; s32 b; s16 c; s16 d; s16 e; {
    UpdateCameraTargets(a, b);
    UpdateFightView(a, b, c, d, e);
}

extern s32 gCameraAngle;

void FollowFightersAtPitch(a, b, c, d) s32 a; s32 b; s16 c; s16 d; {
    s32 e = d;
    s16 r = UpdateCameraAngle(a, b, e);
    s32 on = 0;

    if (e != 0 || r != 0) {
        on = 1;
    }
    UpdateFightView(a, b, gCameraAngle / 65536, c, on);
}

void SnapToFighters(s32 p, s32 q) {
    UpdateFollowCamera(p, q, 1);
}

extern s16 gCameraHold;

void HoldCameraAngle(void) {
    gCameraHold = 1;
}

extern s16 gCameraRelease;

void ReleaseCameraAngle(void) {
    gCameraRelease = 1;
}

extern s16 gCameraPitchIndex;

void CycleCameraPitch(void) {
    gCameraPitchIndex = (gCameraPitchIndex + 1) & 3;
}

void GetFightCamera(Cam *camera) {
    *camera = gFightCamera;
    camera->ry = gCameraYaw / 65536;
}

extern s16 gCameraGoalAngle;

void SetFightCamera(Cam *camera) {
    gFightCamera = *camera;
    gCameraYaw = camera->ry << 16;
    gCameraGoalAngle = camera->ry;
}

INCLUDE_RODATA("asm/nonmatchings/hrmainvw", gIntroCameraOffsets);

INCLUDE_RODATA("asm/nonmatchings/hrmainvw", D_800166F4);

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s16 x, y, z; } V3;
extern s16 gIntroCameraLength;
extern s16 gIntroCameraTime;
extern s32 gIntroCameraToX;
extern s32 gIntroCameraToY;
extern s32 gIntroCameraToZ;
extern s32 gIntroCameraTargetX;
extern s32 gIntroCameraTargetY;
extern s32 gIntroCameraTargetZ;
extern s32 gIntroCameraFromY;
extern s32 gIntroCameraFromX;
extern s32 gIntroCameraFromZ;
extern const V3 gIntroCameraOffsets[];

void StartIntroCamera(n, a, b) s16 n; s32 *a; s32 *b; {
    MATRIX m;
    s32 unused[2];
    View v;
    s32 k;

    n = abs(n);
    k = n % 14;
    printf("sta vw no:%d\n", k);
    InitFightCamera(a, b);
    SnapToFighters(a, b);
    GetFightCamera(&m);
    (*(u16 *) &gIntroCameraLength) = 0x35;
    (*(u16 *) &gIntroCameraTime) = 0;
    gIntroCameraToX = m.t[0];
    gIntroCameraToY = m.t[1];
    gIntroCameraToZ = m.t[2];
    gIntroCameraTargetX = m.t[0];
    gIntroCameraTargetY = m.t[1];
    gIntroCameraTargetZ = (a[4] + b[4]) / 2;
    gIntroCameraFromX = gIntroCameraOffsets[k].x + m.t[0];
    gIntroCameraFromY = gIntroCameraOffsets[k].y + m.t[1];
    gIntroCameraFromZ = gIntroCameraOffsets[k].z + m.t[2];
    v.tx = gIntroCameraTargetX;
    v.ty = gIntroCameraTargetY;
    v.tz = gIntroCameraTargetZ;
    v.x = gIntroCameraFromX;
    v.y = gIntroCameraFromY;
    v.z = gIntroCameraFromZ;
    v.a = 0;
    v.b = 0;
    SetCameraLookAt(&v);
}

s32 SquareRoot0();
void SetCameraLookAt();
s16 Atan2();
extern s16 gIntroCameraLength;
extern s16 gIntroCameraTime;
extern s32 gIntroCameraFromX;
extern s32 gIntroCameraFromY;
extern s32 gIntroCameraFromZ;
extern s32 gIntroCameraToX;
extern s32 gIntroCameraToY;
extern s32 gIntroCameraToZ;
extern s32 gIntroCameraTargetX;
extern s32 gIntroCameraTargetY;
extern s32 gIntroCameraTargetZ;

s32 UpdateIntroCamera(void) {
    s32 camera[10];
    s32 view[8];
    s16 ease;
    s32 dx, dz, done;

    ease = gSinTable[(gIntroCameraTime << 10) / (s16) gIntroCameraLength & 0xFFF];
    camera[5] = (gIntroCameraToX - gIntroCameraFromX) * ease / 4096 + gIntroCameraFromX;
    camera[6] = (gIntroCameraToY - gIntroCameraFromY) * ease / 4096 + gIntroCameraFromY;
    camera[7] = (gIntroCameraToZ - gIntroCameraFromZ) * ease / 4096 + gIntroCameraFromZ;
    dx = gIntroCameraTargetX - camera[5];
    dz = gIntroCameraTargetZ - camera[7];
    camera[0] = Atan2(SquareRoot0(dx * dx + dz * dz), gIntroCameraTargetY - camera[6]);
    camera[1] = Atan2(dx, dz) - 0x400;
    camera[2] = 0;
    view[6] = 0;
    view[7] = 0;
    view[3] = gIntroCameraTargetX;
    view[4] = gIntroCameraTargetY;
    view[5] = gIntroCameraTargetZ;
    view[0] = camera[5];
    view[1] = camera[6];
    view[2] = camera[7];
    SetCameraLookAt(view);
    if (gIntroCameraTime < gIntroCameraLength) {
        gIntroCameraTime++;
        done = 0;
    } else {
        camera[0] = 0;
        camera[1] = 0;
        ((s32 (*)()) SetFightCamera)(camera);
        done = 1;
    }
    return done;
}

extern s16 gThrowCameraOn;
extern s16 gThrowCameraWanted;
extern s16 gThrowCameraDelay;

void InitMatchCamera(void) {
    gThrowCameraOn = 0;
    gThrowCameraWanted = 0;
    gThrowCameraDelay = -1;
}

void UpdateMatchCamera(Fighter *a, Fighter *b) {
    s16 wait = -1;
    s32 start = 0;
    s32 end = 0;
    s32 flag;
    s16 on = a->isThrown != 0 || b->isThrown != 0;

    if (on != gThrowCameraWanted) {
        if (on) {
            gThrowCameraDelay = 15;
        } else {
            wait = 1;
        }
    }
    gThrowCameraWanted = on;
    if (gThrowCameraDelay > 0) {
        if (--gThrowCameraDelay == 0) {
            start = 1;
            gThrowCameraDelay = -1;
        }
    }
    if (wait > 0) {
        if (--wait == 0) {
            end = 1;
            start = 0;
            gThrowCameraDelay = wait = -1;
        }
    }
    if (gThrowCameraOn == 0) {
        flag = start;
        if (flag) {
            gThrowCameraOn = 1;
            StartRandomCamera(a, b);
        } else {
            if (a->isThrown == 0 && b->isThrown == 0) {
                ReleaseCameraAngle();
            } else {
                HoldCameraAngle();
            }
            FollowFighters(a, b);
        }
    } else {
        flag = end;
        if (flag) {
            gThrowCameraOn = 0;
            SnapToFighters(a, b);
        } else {
            UpdateRandomCamera(a, b);
        }
    }
}

extern u32 gRandSeed;
extern View gWinCameraA;
extern u16 gWinCameraAStarted;
extern s16 gCosTable[];

void StartWinCameraA(Fighter *p) {
    s32 g, b, c, s, y, t;
    s32 unused[2];

    b = (RND() * 682 >> 16) + 0x2AB;
    g = (b - p->rotY / 16) & 0xFFF;
    c = ((const s16 *) &gCosTable)[g];
    c *= 6640;
    s = ((const s16 *) gSinTable)[g];
    
        gWinCameraA.x = c / 4096 + p->rootX;
    gWinCameraA.y = -500;
    gWinCameraA.z = s * 6640 / 4096 + p->rootZ;
    y = -500;
    t = p->headY + 400;
    if (t > -1000) {
        t = -1000;
    }
    gWinCameraA.tx = p->rootX;
    gWinCameraA.ty = t;
    gWinCameraA.tz = p->rootZ;
    if (y < t) {
        gWinCameraA.ty = y;
    }
    gWinCameraA.a = 0;
    gWinCameraA.b = 0;
    gWinCameraAStarted = 1;
}

/* Creep towards the target until within 0x1450, looking at the fighter. */
void UpdateWinCameraA(Fighter *p) {
    s32 dx = gWinCameraA.tx - gWinCameraA.x;
    s32 dy = gWinCameraA.ty - gWinCameraA.y;
    s32 dz = gWinCameraA.tz - gWinCameraA.z;
    s32 len = SquareRoot0(dx * dx + dy * dy + dz * dz);
    s32 y;

    if (len - 0x1450 > 0) {
        gWinCameraA.x += dx * 8 / len;
        gWinCameraA.y += dy * 8 / len;
        gWinCameraA.z += dz * 8 / len;
    }
    y = p->headY + 400;
    if (y > -1000) {
        y = -1000;
    }
    gWinCameraA.tx += (p->rootX - gWinCameraA.tx) / 32;
    gWinCameraA.ty += (y - gWinCameraA.ty) / 32;
    gWinCameraA.tz += (p->rootZ - gWinCameraA.tz) / 32;
    SetCameraLookAt(&gWinCameraA);
}

extern u32 gRandSeed;
extern s16 gWinCameraBDistances[];
extern s16 D_8001675C[];
extern s16 gWinCameraBHeights[];
extern s16 gCosTable[];

void StartWinCameraB(Fighter *p) {
    s16 a, b;
    s16 *q;
    s32 c, sn, cs, x0, z0, x1, z1, h, g;
    s32 unused[2];

    q = gWinCameraBDistances + (RND() * 3 >> 16);
    a = *q;
    q = D_8001675C + (RND() * 3 >> 16);
    b = *q;
    q = gWinCameraBHeights + (RND() * 3 >> 16);
    c = *q;
    if (c < -0x79D) {
        b = 0x898;
    }
    g = 0x400 - p->rotY / 16;
    cs = gCosTable[g & 0xFFF];
    sn = gSinTable[g & 0xFFF];
    gWinCameraDriftX = -cs / 512;
    gWinCameraDriftZ = -sn / 512;
    x0 = a * cs;
    z0 = a * sn;
    x1 = b * sn;
    z1 = b * -cs;
    if (RND() < 0x8000) {
        x1 = -x1;
        z1 = -z1;
    }
    gWinCameraB.x = (x0 + x1) / 4096 + p->rootX;
    gWinCameraB.y = c;
    gWinCameraB.z = (z0 + z1) / 4096 + p->rootZ;
    h = p->headY + 100;
    if (h > -1000) {
        h = -1000;
    }
    gWinCameraB.tx = p->rootX;
    gWinCameraB.ty = h;
    gWinCameraB.tz = p->rootZ;
    if (c > -1250 && c < h) {
        gWinCameraB.ty = c;
    }
    gWinCameraB.a = 0;
    gWinCameraB.b = 0;
}


void UpdateWinCameraB(Fighter *p) {
    s32 out[8];
    s32 unused[2];
    s32 h, dx, dy, dz, d, n, ex, ez;

    h = p->headY + 100;
    if (h > -1000) {
        h = -1000;
    }
    gWinCameraB.tx += (p->rootX - gWinCameraB.tx) / 16;
    gWinCameraB.ty += (h - gWinCameraB.ty) / 32;
    gWinCameraB.tz += (p->rootZ - gWinCameraB.tz) / 16;
    gWinCameraB.x += gWinCameraDriftX;
    gWinCameraB.z += gWinCameraDriftZ;
    dx = gWinCameraB.tx - gWinCameraB.x;
    dy = gWinCameraB.ty - gWinCameraB.y;
    dz = gWinCameraB.tz - gWinCameraB.z;
    d = 0x113A - SquareRoot0(dx * dx + dy * dy + dz * dz);
    if (d > 0) {
        n = SquareRoot0(dx * dx + dz * dz);
        ex = d * dx / n / 16;
        ez = d * dz / n;
        gWinCameraB.x -= ex;
        if (ez < 0) {
            ez += 15;
        }
        gWinCameraB.z -= ez >> 4;
    }
    LookAtToCamera(&gWinCameraB, out);
    if (out[0] > 0) {
        h = -(gSinTable[out[0] & 0xFFF] * 7500) / 4096;
        if (h < gWinCameraB.y) {
            gWinCameraB.y += (h - gWinCameraB.y) / 16;
        }
    }
    SetCameraLookAt(&gWinCameraB);
}

extern s16 D_800D5F20;
extern s16 D_800D5F30;

void InitOldPositions(void) {
    D_800D5F20 = 0x64;
    D_800D5F30 = 0x64;
}

extern s32 gOldPositions;
extern s32 gOldPosition1Y;
extern s32 gOldPosition1Z;
extern s32 gOldPosition2X;
extern s32 gOldPosition2Y;
extern s32 gOldPosition2Z;

typedef struct { s32 x, y, z, r; } Pos3;

void SaveOldPositions(Fighter *p, Fighter *q) {
    ((Pos3 *) &gOldPositions)[0].x = p->rootX;
    ((Pos3 *) &gOldPositions)[0].y = p->rootY;
    ((Pos3 *) &gOldPositions)[0].z = p->rootZ;
    ((Pos3 *) &gOldPositions)[1].x = q->rootX;
    ((Pos3 *) &gOldPositions)[1].y = q->rootY;
    ((Pos3 *) &gOldPositions)[1].z = q->rootZ;
}

typedef struct { s32 x, y, z, r; } Ball;
#define SQ(x) ((x) * (x))

void CalcPushback(Fighter *a, Fighter *b) {
    Ball s[4];
    s16 max = 0;
    s32 hit = 0;
    s32 k;
    s16 i, j;
    Ball *o, *p, *q;

    a->separateX = 0;
    a->separateY = 0;
    a->separateZ = 0;
    b->separateX = 0;
    b->separateY = 0;
    b->separateZ = 0;
    for (k = 0, o = s, p = b->bodySpheres; k < 4; k++, o++, p++) {
        *o = *p;
    }
    for (i = 0, q = a->bodySpheres; i < 4; i++, q++) {
        for (j = 0, p = s; j < 4; j++, p++) {
            s16 dx = p->x - q->x;
            s16 dy = p->y - q->y;
            s16 dz = p->z - q->z;
            u16 r = q->r + p->r;

            if (ABS(dx) < r && ABS(dy) < r && ABS(dz) < r) {
                s16 d = r - SquareRoot0(dx * dx + dy * dy + dz * dz);

                if (max < d) {
                    max = d;
                }
            }
        }
    }
    if (a->motion->hitStart != 0 && b->motion->hitStart != 0) {
        if (max > 0 || ABS(a->rootY - b->rootY) < 300) {
            s32 dx = b->posX - a->posX;
            s32 dz = b->posZ - a->posZ;
            s32 ax, az, bx, bz, ex, ez;
            s16 t, t2;
            s16 c, sn, c2, sn2;

            t = (0x400 - a->rotY / 16) & 0xFFF;
            sn = gSinTable[t];
            c = gSinTable[t + 0x400];
            ax = c * 200 / 4096 + a->rootX;
            az = sn * 200 / 4096 + a->rootZ;
            t = (0x400 - b->rotY / 16) & 0xFFF;
            sn = gSinTable[t];
            c = gSinTable[t + 0x400];
            bx = c * 200 / 4096 + b->rootX;
            bz = sn * 200 / 4096 + b->rootZ;
            ex = bx - ax;
            ez = bz - az;
            if ((ex < 0 ? -ex : ex) < 500 && (ez < 0 ? -ez : ez) < 500 && dx * ex + dz * ez < 0) {
                hit = 1;
                max = max < 400 ? 400 : max;
            }
        }
    }
    if (max > 0) {
        s32 x1 = a->rootX;
        s32 y1 = a->rootY;
        s32 z1 = a->rootZ;
        s32 x2 = b->rootX;
        s32 y2 = b->rootY;
        s32 z2 = b->rootZ;
        u16 da, db;
        s16 t;
        s16 r1, r2;
        s32 w, v;
        s32 n, g, g2, qa, qb;
        s16 ca, sa, cb, sb;

        da = SquareRoot0(SQ((s16) (x1 - ((Ball *) &gOldPositions)[0].x)) + SQ((s16) (y1 - ((Ball *) &gOldPositions)[0].y)) + SQ((s16) (z1 - ((Ball *) &gOldPositions)[0].z)));
        db = SquareRoot0(SQ((s16) (x2 - ((Ball *) &gOldPositions)[1].x)) + SQ((s16) (y2 - ((Ball *) &gOldPositions)[1].y)) + SQ((s16) (z2 - ((Ball *) &gOldPositions)[1].z)));
        g = 0x400 - a->rotY / 16;
        r1 = g;
        t = Atan2(b->rootX - a->rootX, b->rootZ - a->rootZ);
        g -= t;
        w = g & 0xFFF;
        v = w < 0x800 ? w : 0x1000 - w;
        if (v > 0x400) {
            r1 += 0x800;
        }
        g2 = 0x400 - b->rotY / 16;
        r2 = g2;
        t += 0x800;
        g2 -= t;
        w = g2 & 0xFFF;
        v = w < 0x800 ? w : 0x1000 - w;
        if (v > 0x400) {
            r2 += 0x800;
        }
        sa = gSinTable[r1 & 0xFFF];
        ca = gSinTable[(r1 & 0xFFF) + 0x400];
        sb = gSinTable[r2 & 0xFFF];
        cb = gSinTable[(r2 & 0xFFF) + 0x400];
        x1 += cb * db / 4096;
        z1 += sb * db / 4096;
        x2 += ca * da / 4096;
        z2 += sa * da / 4096;
        if ((da | db) == 0) {
            da = db = 1;
        }
        n = da + db;
        if (n == 0) {
            n = 1;
        }
        qa = max * da / n;
        qb = max * db / n;
        x1 -= ca * qa / 4096;
        z1 -= sa * qa / 4096;
        x2 -= cb * qb / 4096;
        z2 -= sb * qb / 4096;
        if (hit) {
            a->separateX = x1 - a->rootX;
            a->separateY = y1 - a->rootY;
            a->separateZ = z1 - a->rootZ;
            b->separateX = x2 - b->rootX;
            b->separateY = y2 - b->rootY;
            b->separateZ = z2 - b->rootZ;
        } else {
            a->separateX = (x1 - a->rootX) / 2;
            a->separateY = (y1 - a->rootY) / 2;
            a->separateZ = (z1 - a->rootZ) / 2;
            b->separateX = (x2 - b->rootX) / 2;
            b->separateY = (y2 - b->rootY) / 2;
            b->separateZ = (z2 - b->rootZ) / 2;
        }
    }
}

void PushFightersApart(Fighter *a, Fighter *b) {
    CalcPushback(a, b);
}

typedef struct { s32 x0, y0, z0, x1, y1, z1; } Seg;
typedef struct { s32 x, y, z; s16 r; } Sph;

s32 SegmentHitsSphere(Seg *s, Sph *b) {
    s32 r = 0;
    s32 px, py, pz, dx, dy, dz, rad, xp, yp, xm, ym, k;
    s32 qa, qb, qc, ex, ez, dd, q, t;

    px = b->x - s->x0;
    py = b->y - s->y0;
    pz = b->z - s->z0;
    dx = s->x1 - s->x0;
    dy = s->y1 - s->y0;
    dz = s->z1 - s->z0;
    if (dx < 0) {
        dx = -dx;
        px = -px;
    }
    if (dy < 0) {
        dy = -dy;
        py = -py;
    }
    if (dz < 0) {
        dz = -dz;
        pz = -pz;
    }
    rad = b->r;
    xp = px + rad;
    if (xp < 0) {
        goto end;
    }
    yp = py + rad;
    if (yp < 0) {
        goto end;
    }
    if (pz + rad < 0) {
        goto end;
    }
    xm = px - rad;
    if (dx < xm) {
        goto end;
    }
    ym = py - rad;
    if (dy < ym) {
        goto end;
    }
    if (dz < pz - rad) {
        goto end;
    }
    if (dx >= dy) {
        if (dx == 0) {
            goto yes;
        }
        k = (dy << 16) / dx;
        if (yp < k * xm / 65536) {
            goto end;
        }
        if (k * xp / 65536 < ym) {
            goto end;
        }
    } else {
        if (dy == 0) {
            goto yes;
        }
        k = (dx << 16) / dy;
        if (xp < k * ym / 65536) {
            goto end;
        }
        if (k * yp / 65536 < xm) {
            goto end;
        }
    }
    ex = s->x0 - b->x;
    ez = s->z0 - b->z;
    qa = dx * dx + dz * dz;
    qb = ex * dx + ez * dz;
    qc = ex * ex + ez * ez - b->r * b->r;
    dd = qb * qb - qa * qc;
    if (dd < 0) {
        r = 1;
        goto end;
    }
    q = SquareRoot0(dd);
    t = q - qb;
    if (t < 0 || t > qa) {
        t = -qb - q;
        if (t < 0 || t > qa) {
            r = 1;
            goto end;
        }
    }
yes:
    r = 1;
end:
    return r;
}

typedef struct { s32 x1, y1, z1, x2, y2, z2; } Seg_8750;
typedef struct { s32 v[5]; } Box;
typedef struct { s32 x, y, z, w; s16 a, b, c, d; s16 k; } HitO;

s16 TestHits(Fighter *a, Fighter *b, HitO *oa, HitO *ob) {
    Seg_8750 s;
    s16 hit = 0;
    s16 i, j, n;
    Fighter *p = a, *q = b;
    HitO *o = ob;
    s16 bit = 1;
    Seg_8750 *g;
    Box *x;
    s16 k;

    for (i = 0; i < 2; i++) {
        g = p->hitSegments;
        n = p->numHitSegments;
        if (n > 4) {
            n = 4;
        }
        for (j = 0; j < n && q->invincible == 0; j++, g++) {
            s.x1 = g->x1;
            s.y1 = g->y1;
            s.z1 = g->z1;
            s.x2 = g->x2;
            s.y2 = g->y2;
            s.z2 = g->z2;
            for (x = q->hurtSpheres, k = 0; k < 4; k++, x++) {
                if ((s16) SegmentHitsSphere(&s, x) != 0) {
                    o->k = k;
                    o->x = g->x2;
                    o->y = g->y2;
                    o->z = g->z2;
                    o->a = g->x2 - g->x1;
                    o->b = g->y2 - g->y1;
                    o->c = g->z2 - g->z1;
                    hit |= bit;
                    goto next;
                }
            }
        }
    next:
        p = b;
        q = a;
        o = oa;
        bit = 2;
    }
    return hit;
}

s16 TestHits();

s16 CheckHits(void *a, void *b, void *c, void *d) {
    return TestHits(a, b, c, d);
}

typedef struct { u8 p0[4]; u8 u0, v0; u16 clut; u8 u1, v1; u16 tpage; u8 u2, v2, u3, v3; u8 pE[4]; } Fc;
typedef struct { u8 p0[0x10]; Fc *faces; u32 numFaces; } Gm;
typedef struct { s16 f0; u8 p2[0xBA]; Gm *model; } Md;
typedef struct { POLY_FT4 p[42]; } Bf;
typedef struct { s16 f0, num; s32 f4; u8 p8[0x1B8]; Bf *polys; } Ob;
typedef struct { u32 c; s32 p[3]; } Lt;
extern Ob gHimos[];
extern Bf gHimoPolys[][2];
extern Lt gHimoColors[];
extern u16 gStage;

void InitHimoPolys(Fighter *f) {
    s16 n;
    u16 cx;
    s16 i;
    s16 j, k;
    u16 vy;
    u32 col;
    s32 id;
    Ob *o;
    Md *m;
    Gm *g;
    Fc *d;
    POLY_FT4 *p;

    ResetGraph(1);
    id = f->player;
    o = &gHimos[id];
    vy = id << 7;
    cx = id << 9;
    SetupHimo(f, o);
    o->polys = gHimoPolys[f->player];
    for (i = 0; i < 2; i++) {
        p = o->polys[i].p;
        m = (Md *) o->p8;
        for (n = o->num; n > 0; n--, m++) {
            g = m->model;
            for (j = 0; j < m->f0; j++) {
                d = g->faces;
                for (k = 0; k < g->numFaces; k++) {
                    col = gHimoColors[gStage].c;
                    SetPolyFT4(p);
                    SetSemiTrans(p, 0);
                    SetShadeTex(p, 0);
                    p->r0 = col;
                    p->g0 = col >> 8;
                    p->b0 = col >> 16;
                    p->u0 = d->u0;
                    p->v0 = d->v0 + vy;
                    p->u1 = d->u1;
                    p->v1 = d->v1 + vy;
                    p->u2 = d->u2;
                    p->v2 = d->v2 + vy;
                    p->u3 = d->u3;
                    p->v3 = d->v3 + vy;
                    p->clut = cx + d->clut;
                    p->tpage = d->tpage;
                    d++;
                    p++;
                }
            }
        }
    }
}

void InitHimoPolys();
void himoInit();

void InitHimos(s32 p, s32 q) {
    InitHimoPolys(p);
    InitHimoPolys(q);
    himoInit(p, q);
}

INCLUDE_RODATA("asm/nonmatchings/hrmainvw", gWinCameraBDistances);

INCLUDE_RODATA("asm/nonmatchings/hrmainvw", D_8001675C);

INCLUDE_RODATA("asm/nonmatchings/hrmainvw", gWinCameraBHeights);

typedef struct { s32 p[3], v[3]; } Bead;
typedef struct { s16 n, w; Bead bead[7]; s32 pad[5]; } Cord;
typedef struct { s16 on, num; s32 pad; Cord cord[2]; s32 tail[15]; } Himo;
extern Ob gHimos[];
extern s16 D_800B7B44;
extern s16 D_800B7B3C;

void himoInit(Fighter *p, void *q) {
    s16 i, j, n;

    printf("himoInit\n");
    for (i = 0; i < 2; i++) {
        Himo *h = &gHimos[i];
        Cord *c;
        Bead *b;

        h->on = 1;
        c = h->cord;
        for (n = h->num; n > 0; n--, c++) {
            c->bead[0].p[0] = p->rootX << 8;
            c->bead[0].p[1] = 0xFFFC1800;
            c->bead[0].p[2] = p->rootZ << 8;
            for (j = 0, b = &c->bead[1]; j < c->n + 1; j++, b++) {
                b->p[0] = b[-1].p[0];
                b->p[1] = (c->w << 8) + b[-1].p[1];
                b->p[2] = b[-1].p[2];
                b->v[2] = 0;
                b->v[1] = 0;
                b->v[0] = 0;
            }
        }
        p = q;
    }
    D_800B7B44 = 0;
    D_800B7B3C = 0;
}

typedef struct { s16 vx, vy, vz, pad; } SVECTOR;

typedef struct { u8 p0[0x10]; u8 i[4]; } CordFace;
typedef struct { SVECTOR *vert; s16 nvert; u8 p6[10]; CordFace *face; s16 nface; } CordModel;
typedef struct { s16 n, w; Bead bead[7]; SVECTOR root[2]; CordModel *model; } Cord_8DE8;
typedef struct { u32 tag, rgb; s32 xy0; u32 uv0; s32 xy1; u32 uv1; s32 xy2; u32 uv2; s32 xy3; u32 uv3; } CordPoly;
typedef struct { CordPoly p[42]; } Bf_8DE8;
typedef struct {
    s16 on, num; MATRIX *mat; Cord_8DE8 cord[2];
    s16 plane; MATRIX *planeMat; SVECTOR pos, normal, side;
    s16 ball; MATRIX *ballMat; SVECTOR center; s16 radius; s32 radius2;
    Bf_8DE8 *poly;
} Himo_8DE8;
typedef struct { s32 length; u32 *org; } Ot;
extern s32 gActiveBuffer;
extern MATRIX GsWSMATRIX;
extern Ot *gOt;
s16 Atan2(s32, s32);

#define SPRING(k) b->v[k] += (b[-1].p[k] - b[-2].p[k] + b[-1].p[k] - b->p[k]) * 12 / 1024;
#define DOT(x, y, z, n) (((x) / 256 - at.vx) * n.vx + ((y) / 256 - at.vy) * n.vy + ((z) / 256 - at.vz) * n.vz)

void UpdateHimo(s16 id, s16 step) {
    VECTOR at, normal, side, ball;
    MATRIX ry, rz;
    s32 flag, flag2, flag3;
    Himo_8DE8 *h = &((Himo_8DE8 *) gHimos)[id];
    Cord_8DE8 *c;
    CordFace *f;
    SVECTOR *v;
    s32 *s;
    Bead *b;
    CordPoly *poly;
    s16 n, k;
    CordModel *g;
    s32 hit;

    ry.m[0][1] = 0;
    ry.m[1][0] = 0;
    ry.m[1][1] = 0x1000;
    ry.m[1][2] = 0;
    ry.m[2][1] = 0;
    rz.m[0][2] = 0;
    rz.m[1][2] = 0;
    rz.m[2][0] = 0;
    rz.m[2][1] = 0;
    rz.m[2][2] = 0x1000;
    if (h->plane) {
        GsSetLsMatrix(h->planeMat);
        RotTrans(&h->pos, &at, &flag);
        RotTrans(&h->normal, &normal, &flag);
        RotTrans(&h->side, &side, &flag);
        normal.vx -= at.vx;
        normal.vy -= at.vy;
        normal.vz -= at.vz;
        side.vx -= at.vx;
        side.vy -= at.vy;
        side.vz -= at.vz;
    }
    if (h->ball) {
        GsSetLsMatrix(h->ballMat);
        RotTrans(&h->center, &ball, &flag2);
    }
    poly = h->poly[gActiveBuffer].p;
    c = h->cord;
    for (n = h->num; n > 0; n--, c++) {
        g = c->model;
        GsSetLsMatrix(h->mat);
        RotTrans(&c->root[0], c->bead[0].p, &flag3);
        RotTrans(&c->root[1], c->bead[1].p, &flag3);
        c->bead[0].p[0] <<= 8;
        c->bead[0].p[1] <<= 8;
        c->bead[0].p[2] <<= 8;
        c->bead[1].p[0] <<= 8;
        c->bead[1].p[1] <<= 8;
        c->bead[1].p[2] <<= 8;
        for (k = c->n, b = &c->bead[2]; k > 0; k--, b++) {
            MATRIX m;
            s32 sxy[20];
            s32 p, flag4;
            s32 vx, vy, vz;
            s32 px, py, pz;
            s32 rx, rz_, len;
            s32 stretch;
            u16 dist;
            s16 sn, cs;
            s16 i, j;
            s16 a;
            s32 pad;

            hit = 0;
            if (h->on) {
                b->p[0] = (c->w << 8) + b[-1].p[0];
                b->p[1] = (c->w << 8) + b[-1].p[1];
                b->p[2] = (c->w << 8) + b[-1].p[2];
            }
            if (step) {
                b->v[1] += 0x100;
                SPRING(0)
                SPRING(1)
                SPRING(2)
                b->v[0] = b->v[0] * 127 / 128;
                b->v[1] = b->v[1] * 127 / 128;
                b->v[2] = b->v[2] * 127 / 128;
                if (b->p[1] > -10) {
                    b->p[1] = -10;
                    hit = 1;
                }
                if (h->plane) {
                    s32 d;
                    s32 tx = b->p[0] / 256 - at.vx;
                    s32 ty = b->p[1] / 256 - at.vy;
                    s32 tz = b->p[2] / 256 - at.vz;

                    d = tx * normal.vx + ty * normal.vy + tz * normal.vz;
                    if (d < 0) {
                        s32 ex, ey, ez;
                        s32 e = -d << 8;

                        ex = e * normal.vx / 0x4000 + b->p[0];
                        ey = e * normal.vy / 0x4000 + b->p[1];
                        ez = e * normal.vz / 0x4000 + b->p[2];
                        if (DOT(ex, ey, ez, side) > 0) {
                            b->p[0] += (ex - b->p[0]) * 96 / 128;
                            b->p[1] += (ey - b->p[1]) * 96 / 128;
                            b->p[2] += (ez - b->p[2]) * 96 / 128;
                            hit = 1;
                        }
                    }
                }
                if (h->ball) {
                    s32 dx, dy, dz, d, len;

                    dx = b->p[0] / 256 - ball.vx;
                    dy = b->p[1] / 256 - ball.vy;
                    dz = b->p[2] / 256 - ball.vz;
                    d = dx * dx + dy * dy + dz * dz;
                    if (d < h->radius2) {
                        len = SquareRoot0(d);
                        if (len == 0) {
                            len = 1;
                        }
                        hit = 1;
                        b->p[0] = (dx * h->radius / len + ball.vx) << 8;
                        b->p[1] = (dy * h->radius / len + ball.vy) << 8;
                        b->p[2] = (dz * h->radius / len + ball.vz) << 8;
                    }
                }
                if (hit) {
                    b->v[0] = 0;
                    b->v[1] = b->v[1] * 96 / 128;
                    b->v[2] = 0;
                }
                b->p[0] += b->v[0];
                b->p[1] += b->v[1];
                b->p[2] += b->v[2];
            }
            vx = (b[-1].p[0] - b->p[0]) / 16;
            vy = (b[-1].p[1] - b->p[1]) / 16;
            vz = (b[-1].p[2] - b->p[2]) / 16;
            dist = SquareRoot0(vx * vx + vy * vy + vz * vz);
            if (dist == 0) {
                dist = 1;
            }
            /* FAKE: the original leaves one unused stack slot. An unset variable whose use cancels out gives the same. */
            stretch = dist - (c->w << 4) + ((pad << 8) & 0xFF);
            px = stretch * vx / dist;
            py = stretch * vy / dist;
            pz = stretch * vz / dist;
            b->p[0] += px * 16;
            b->p[1] += py * 16;
            b->p[2] += pz * 16;
            if (step) {
                b->v[0] += px * 192 / 128;
                b->v[1] += py * 192 / 128;
                b->v[2] += pz * 192 / 128;
            }
            rx = (b->p[0] - b[-1].p[0]) / 256;
            rz_ = (b->p[2] - b[-1].p[2]) / 256;
            len = SquareRoot0(rx * rx + rz_ * rz_);
            a = Atan2(len, (b->p[1] - b[-1].p[1]) / 256);
            if (len != 0) {
                sn = (rz_ << 12) / len;
                cs = (rx << 12) / len;
            } else {
                sn = 0;
                cs = 0x1000;
            }
            ry.m[0][0] = cs;
            ry.m[0][2] = -sn;
            ry.m[2][0] = sn;
            ry.m[2][2] = cs;
            sn = gSinTable[a & 0xFFF];
            cs = gCosTable[a & 0xFFF];
            rz.m[0][0] = cs;
            rz.m[0][1] = -sn;
            rz.m[1][0] = sn;
            rz.m[1][1] = cs;
            MulMatrix0(&ry, &rz, &m);
            m.t[0] = b[-1].p[0] / 256;
            m.t[1] = b[-1].p[1] / 256;
            m.t[2] = b[-1].p[2] / 256;
            MulCoord3(&GsWSMATRIX, &m);
            GsSetLsMatrix(&m);
            {
            s32 otz;

            v = g->vert;
            s = sxy;
            for (j = g->nvert; j > 0; j -= 4, v += 4, s += 4) {
                otz = RotAverage4(&v[0], &v[1], &v[2], &v[3], &s[0], &s[1], &s[2], &s[3], &p, &flag4);
            }
            f = g->face;
            for (i = g->nface; i > 0; i--, f++, poly++) {
                s32 p0, p1, p2;

                p0 = sxy[f->i[0]];
                p1 = sxy[f->i[1]];
                p2 = sxy[f->i[2]];
                if ((s16) (p1 - p0) * (s16) ((p2 >> 16) - (p1 >> 16)) - (s16) ((p1 >> 16) - (p0 >> 16)) * (s16) (p2 - p1) > 0) {
                    poly->xy0 = p0;
                    poly->xy1 = p1;
                    poly->xy2 = p2;
                    poly->xy3 = sxy[f->i[3]];
                    addPrim(gOt->org + (((otz >> 3) - 1) & 0x3FF), poly);
                }
            }
            }
        }
    }
    h->on = 0;
}


void DrawHimo(side, step) s16 side; s16 step; {
    UpdateHimo(side, step);
}

extern s16 gArctanTable[];

s16 Arctan(ratio) s16 ratio; {
    s32 i = ratio / 4;
    s16 v;

    if (i < 0) {
        i = -i;
    }
    v = gArctanTable[i];
    if (ratio < 0) {
        v = -v;
    }
    return v;
}

s16 Atan2(s32 x, s32 y) {
    if (x == 0 && y == 0) {
        return 0;
    }
    if (x >= 0) {
        if (y >= 0) {
            if (x >= y) {
                return gArctanTable[y * 1024 / x];
            } else {
                return 0x400 - gArctanTable[x * 1024 / y];
            }
        } else {
            if (x >= -y) {
                return 0x1000 - gArctanTable[-y * 1024 / x];
            } else {
                return gArctanTable[x * 1024 / -y] + 0xC00;
            }
        }
    } else {
        if (y >= 0) {
            if (-x >= y) {
                return 0x800 - gArctanTable[y * 1024 / -x];
            } else {
                return gArctanTable[-x * 1024 / y] + 0x400;
            }
        } else {
            if (-x >= -y) {
                return gArctanTable[y * 1024 / x] + 0x800;
            } else {
                return 0xC00 - gArctanTable[x * 1024 / y];
            }
        }
    }
}

s16 Atan2Large(s32 x, s32 y) {
    s32 a = x < 0 ? -x : x;
    s32 b = y < 0 ? -y : y;

    while (a > 0x1FFFFF || b > 0x1FFFFF) {
        a >>= 1;
        b >>= 1;
    }
    if (x < 0) {
        a = -a;
    }
    if (y < 0) {
        b = -b;
    }
    return Atan2(a, b);
}

INCLUDE_RODATA("asm/nonmatchings/hrmainvw", gArctanTable);
