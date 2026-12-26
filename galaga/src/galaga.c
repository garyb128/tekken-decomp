#include "game.h"

void InitFrame(s32 n, Frame *frame, Object *object) {
    POLY_FT4 *p;
    TILE *star;
    s32 i, c, u, v, digit = 0;

    SetBlockFill(&frame->clear);
    frame->clear.w = 320;
    frame->clear.h = 240;
    frame->clear.r0 = 0;
    frame->clear.g0 = 0;
    frame->clear.b0 = 0;
    frame->clear.x0 = gScreenDrawEnvs[n].ofs[0];
    frame->clear.y0 = gScreenDrawEnvs[n].ofs[1];
    for (i = 0, p = frame->sprites; i < 64; i++, p++, object++) {
        SetPolyFT4(p);
        SetSemiTrans(p, 0);
        SetShadeTex(p, 0);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->tpage = gSpritePage;
        p->clut = gSpriteCluts[0];
        switch (i) {
        case 35:
            setUV4(p, 0, 0x80, 0x58, 0x87);
            setXY4(p, 0x27, 0x5D, 0x7F, 0x64);
            break;
        case 36:
            setUV4(p, 0, 0xBE, 0x28, 0xC5);
            setXY4(p, 0x87, 0x5D, 0xAF, 0x64);
            break;
        case 28:
        case 29:
        case 30:
            setUV4(p, 0, 0x70, 7, 0x80);
            u = 0xB4 + (i - 28) * 8;
            setXY4(p, u, 0xE0, u + 7, 0xF0);
            break;
        case 31:
        case 32:
        case 33:
            setUV4(p, 0, 0x70, 7, 0x80);
            u = 0x11A + (i - 31) * 8;
            setXY4(p, u, 0xE0, u + 7, 0xF0);
            break;
        case 25:
            p->tpage = LoadClut(1, 1, 0x140, 0x100);
            p->clut = GetClut(0, 0x1E1);
            setUV4(p, 0, 0, 0x50, 0x96);
            setXY4(p, 0xDE, 0x16, 0x12E, 0xAC);
            break;
        case 27:
            setUV4(p, 0x70, 0xA0, 0x7F, 0xAF);
            setXY4(p, 0xD3, 0, 0x140, 0xF0);
            break;
        case 26:
            setUV4(p, 0x70, 0xA0, 0x7F, 0xAF);
            setXY4(p, 0, 0, 9, 0xF0);
            break;
        case 21:
            setUV4(p, 0, 0x88, 0x70, 0x9C);
            SetSemiTrans(p, 1);
            p->tpage = LoadClut(1, 1, 0x140, 0);
            break;
        case 20:
            setUV4(p, 0x50, 0xB6, 0x7F, 0xC6);
            setXY4(p, 0xE8, 0xD0, 0x117, 0xE0);
            p->tpage = LoadClut(1, 1, 0x140, 0);
            SetSemiTrans(p, 1);
            break;
        case 41:
            setUV4(p, 0x30, 0x50, 0x3F, 0x60);
            break;
        case 42:
            setUV4(p, 0x30, 0x50, 0x3F, 0x60);
            break;
        case 24:
            setUV4(p, 0, 0xCE, 0x41, 0xD6);
            setXY4(p, 0x83, 0xE6, 0xC4, 0xEE);
            break;
        case 38:
            setUV4(p, 0x10, 0xF0, 0x58, 0xF8);
            setXY4(p, 0x4F, 0x55, 0x97, 0x5D);
            break;
        case 14:
            setUV4(p, 0, 0xC6, 0x7F, 0xCE);
            setXY4(p, 0x36, 0x2C, 0xB5, 0x34);
            break;
        case 18:
            setUV4(p, 0x40, 0xCE, 0x60, 0xD5);
            setXY4(p, 0x5C, 0x8D, 0x7C, 0x94);
            break;
        case 19:
            setUV4(p, 0x28, 0xBE, 0x50, 0xC5);
            setXY4(p, 0x59, 0x9D, 0x81, 0xA4);
            break;
        case 15:
            setUV4(p, 0, 0, 8, 7);
            setXY4(p, 0x59, 0x9D, 0x61, 0xA4);
            break;
        case 16:
            setUV4(p, 0, 0, 8, 7);
            setXY4(p, 0x61, 0x9D, 0x69, 0xA4);
            break;
        case 17:
            setUV4(p, 0, 0, 7, 7);
            setXY4(p, 0x70, 0x9D, 0x78, 0xA4);
            break;
        case 13:
            setUV4(p, 0x10, 0xF8, 0x7F, 0xFF);
            setXY4(p, 0x2E, 0x74, 0x9D, 0x7B);
            break;
        case 11:
            setUV4(p, 0, 0, 8, 7);
            setXY4(p, 0xA6, 0x74, 0xAE, 0x7B);
            break;
        case 12:
            setUV4(p, 0, 0, 8, 7);
            setXY4(p, 0xAE, 0x74, 0xB6, 0x7B);
            break;
        case 22:
            setUV4(p, 0, 0xAE, 0x58, 0xB6);
            setXY4(p, 0x15, 0x75, 0x6D, 0x7D);
            break;
        case 23:
            setUV4(p, 0, 0xB6, 0x50, 0xBE);
            setXY4(p, 0x75, 0x75, 0xC5, 0x7D);
            break;
        case 43:
        case 44:
            setUV4(p, 0x20, 0x50, 0x2F, 0x60);
            break;
        case 45:
        case 46:
            setUV4(p, 0x10, 0x70, 0x1F, 0x80);
            break;
        case 1:
            p->r0 = p->g0 = p->b0 = 0;
            setUV4(p, 0x70, 0x80, 0x7F, 0x8F);
            setXY4(p, 0, 0, 0xFF, 0xF0);
            SetSemiTrans(p, 1);
            p->tpage = LoadClut(1, 2, 0x140, 0);
            break;
        case 2:
            p->r0 = p->g0 = p->b0 = 0;
            setUV4(p, 0x70, 0x80, 0x7F, 0x8F);
            setXY4(p, 0xFF, 0, 0x140, 0xF0);
            SetSemiTrans(p, 1);
            p->tpage = LoadClut(1, 2, 0x140, 0);
            break;
        default:
            c = digit % 3;
            u = gSpriteU[gStageKinds[c]];
            v = gSpriteV[gStageKinds[c]];
            setUV4(p, u, v - 1, u + 16, v + 16);
            object->kind = gStageKinds[c];
            digit++;
            break;
        }
    }
    for (star = frame->stars, i = 0; i < 192; i++, star++) {
        SetTile(star);
        SetSemiTrans(star, 0);
        if (i >= 14) {
            star->w = 1;
            star->h = 1;
            c = rand() % 36;
            if (c < 15 || c > 30) {
                c = rand() % 36;
            }
            star->r0 = *(gStarColors[c] + 0);
            star->g0 = *(gStarColors[c] + 1);
            star->b0 = *(gStarColors[c] + 2);
        } else {
            star->w = 1;
            star->h = 240;
            if (i < 7) {
                c = i % 7 * 5;
            } else {
                c = i % 7 * 5;
            }
            star->r0 = 0x30 - c;
            star->g0 = 0x38 - c;
            star->b0 = 0x28 - c;
            star->x0 = i < 7 ? i + 9 : 0xD9 - i;
            star->y0 = 0;
        }
    }
}

void InitObjects(Object *p) {
    s32 seed = 0x59F71B3D;
    s32 i;

    for (i = 0; i < 256; p++, i++) {
        if (i < 64) {
            switch (i) {
            case 28:
            case 29:
            case 30:
                p->visible = 0;
                p->kind = 20;
                p->timer = (i - 28) * 8;
                break;
            case 31:
            case 32:
            case 33:
                p->kind = 0;
                p->visible = 0;
                break;
            case 11:
            case 12:
            case 13:
            case 20:
            case 24:
            case 35:
            case 36:
                p->visible = 0;
                break;
            case 21:
                p->x = 206;
                p->y = 196;
                p->visible = 1;
                p->speed = 0;
                p->speed2 = 1;
                p->angle = 0;
                p->turn = -1;
                break;
            case 22:
            case 23:
            case 25:
                p->timer = 0x80;
            case 26:
            case 27:
                p->visible = 1;
                break;
            case 18:
            case 19:
                p->visible = 0;
                p->timer = 0;
                break;
            case 41:
                p->x = 101 - gDoubleShip * 8;
                p->y = 210;
                p->visible = 1;
                p->timer = 0;
                p->speed = 0;
                p->speed2 = 0;
                break;
            case 42:
                p->x = 116 - gDoubleShip * 8;
                p->y = 210;
                p->visible = gDoubleShip;
                p->timer = 0;
                p->speed = 0;
                p->speed2 = 0;
                break;
            case 43:
            case 44:
            case 45:
            case 46:
                p->x = 0;
                p->y = 0;
                p->visible = 0;
                p->timer = 0;
                p->speed = 0;
                p->speed2 = 0;
                break;
            case 1:
            case 2:
            case 14:
            case 38:
                p->wait = 0;
                p->visible = 0;
                break;
            default:
                p->x = 300;
                p->y = 0;
                p->speed = 0;
                p->speed2 = 0;
                p->angle = 0x200;
                p->turn = 0;
                p->visible = 0;
                p->timer = 0;
                p->wait = 0;
                p->hits = -1;
                p->mirror = 0;
                p->path = 0;
                p->pathPos = 15;
                break;
            }
        } else {
            srand(seed);
            seed *= 5;
            p->x = rand() % 2101 / 11 + 16;
            p->y = rand() % 3133 / 13;
            p->speed = rand() % 12 / 2 * 8 + 8;
            p->angle = 0;
            srand(rand());
            p->timer = ++seed % 4;
            p->speed2 = 1;
            p->visible = 1;
            p->hits = rand() % 64;
            p->wait = 0;
        }
    }
}

s32 InitGalaga(void) {
    s32 i;

    gTekkenLoaded = 0;
    gFrames = gFrameBuffers;
    gSpritePage = (u16) LoadClut(1, 1, 0x140, 0);
    for (i = 0; i < 1; i++) {
        gSpriteCluts[i] = (u16) GetClut(0, 0x1E0);
    }
    InitFrame(0, &gFrames[0], gObjects);
    InitFrame(1, &gFrames[1], gObjects);
    ClearOTag(gFrames[0].ot, 16);
    ClearOTag(gFrames[1].ot, 16);
    gScreenDrawEnvs[0].dtd = 1;
    gScreenDrawEnvs[1].dtd = 1;
    return 0;
}

void StartGalaga(void) {
    gFirstStagePerfect = 0;
    gStage = 3;
    gNextPaths = gStagePaths;
    gNextKinds = gStageKinds;
    gNextStarts = gStageStarts;
    gStageTimer = -0x50;
    gWave = 0;
    gGameTimer = 0;
    gUnusedCounter = 0;
    gContinued = 0;
    gShotsFired = 0;
    gKills = 0;
    gWaveKills = 0;
    gClearTime = 0;
    gFirstStageDone = 0;
    gShotSoundOff = 1;
    gOldButtons = gButtons;
    /* Up, L1, triangle and cross on the second pad: start with the double ship */
    if ((gButtons >> 0x10) == 0x1054) {
        PlaySound(1);
        gDoubleShip = 1;
        gCheatUsed = 1;
    } else {
        gDoubleShip = 0;
    }
    InitObjects(gObjects);
    gFrames[0].sprites[1].r0 = 0;
    gFrames[0].sprites[1].g0 = 0;
    gFrames[0].sprites[1].b0 = 0;
    gFrames[1].sprites[1].r0 = 0;
    gFrames[1].sprites[1].g0 = 0;
    gFrames[1].sprites[1].b0 = 0;
    gFrames[0].sprites[2].r0 = 0;
    gFrames[0].sprites[2].g0 = 0;
    gFrames[0].sprites[2].b0 = 0;
    gFrames[1].sprites[2].r0 = 0;
    gFrames[1].sprites[2].g0 = 0;
    gFrames[1].sprites[2].b0 = 0;
}

#define SHOW_NAME() \
    a = gStage / 4; \
    if ((u32) a >= 8) { \
        a = 0; \
    } \
    b = gStageNames[a][0]; \
    x = 204 - b * 8; \
    for (b = 1, o2 = &gObjects[28], q = &frame->sprites[28]; b < 7; b++, q++, o2++) { \
        k = gStageNames[a][b]; \
        o2->visible = 0; \
        o2->kind = k; \
        if (k != 0) { \
            y = 7; \
            if (k > 24) { \
                y = 15; \
            } \
            u = gSpriteU[k]; \
            v = gSpriteV[k]; \
            setUV4(q, u, v, u + y, v + 16); \
            setXY4(q, x, 0xE0, x + y, 0xF0); \
            x += y + 1; \
            o2->timer = b * 8; \
        } \
    } \
    q = frame->sprites;

/* One frame of the game. Returns 0 when it is over.
 * gStage is four times the stage number, plus 3: 3 is the first stage, 31 the last, 32 and up the end.
 * gStageTimer is below 0 between stages, and enemies come from 180 on. A stage has 5 waves of 8 enemies. */
s32 UpdateGalaga(u32 *ot) {
    Frame *other;
    Frame *frame;
    u32 *layer;
    s16 **path, **paths;
    u32 pressed, held;
    Object *o, *o2, *enemy;
    POLY_FT4 *p, *q, *r, *twin;
    TILE *star;
    s32 i, j, k, n, d, a, b, t, u, v, m, x, y, c, w, z;
    u8 color;

    frame = &gFrames[gDrawBuffer];
    other = gFrames;
    if (gDrawBuffer == 0) {
        other++;
    }
    for (i = 0, p = frame->sprites, q = other->sprites; i < 64; i++, p++, q++) {
        p->u0 = q->u0;
        p->v0 = q->v0;
        p->u1 = q->u1;
        p->v1 = q->v1;
        p->u2 = q->u2;
        p->v2 = q->v2;
        p->u3 = q->u3;
        p->v3 = q->v3;
        p->x0 = q->x0;
        p->y0 = q->y0;
        p->x1 = q->x1;
        p->y1 = q->y1;
        p->x2 = q->x2;
        p->y2 = q->y2;
        p->x3 = q->x3;
        p->y3 = q->y3;
    }
    held = gButtons;
    gGameTimer++;
    gClearTime++;
    z = held >> 16;
    held |= z;
    pressed = ~gOldButtons & held;
    gOldButtons = held;
    ClearOTag(frame, 16);
    if (gStage < 32 && gTekkenLoaded != 0 && (held & 0x800)) {
        PlaySound(0);
        gStage = 35;
        gObjects[1].timer = 255;
        gObjects[1].visible = 1;
        gObjects[2].visible = 1;
    }
    UpdateSound();
    q = frame->sprites;
    layer = frame->ot;
    o = gObjects;
    if (gStageTimer > 180) {
        for (o += 50, j = 0, p = &frame->sprites[50]; j < 8; j++, o++, p++) {
            if (o->wait <= 0) {
                paths = gPaths;
                n = o->pathPos;
                i = o->path;
                path = paths + i;
                t = (*path)[n++];
                if (t == 0xFF) {
                    if (j == 0) {
                        if ((u32) ++gWave >= 6) {
                            gFirstStageDone = 1;
                            gShotSoundOff = 1;
                            q = &frame->sprites[15];
                            k = gClearTime / 600;
                            d = k * 8;
                            if (k == 0) {
                                setUV4(q, 0, 0xD6, 7, 0xDD);
                            } else {
                                setUV4(q, d, 0, d + 8, 7);
                            }
                            q++;
                            k = gClearTime % 600 / 60;
                            d = k * 8;
                            setUV4(q, d, 0, d + 8, 7);
                            q++;
                            k = gClearTime % 60 / 6;
                            d = k * 8;
                            setUV4(q, d, 0, d + 8, 7);
                            for (enemy = &gObjects[15], k = 0; k < 5; k++, enemy++) {
                                d = (u32) gKills >= 40;
                                enemy->visible = d;
                                a = (u32) gKills < 40;
                                if (!a) {
                                    b = 330;
                                    w = b;
                                } else {
                                    w = 270;
                                }
                                enemy->timer = w;
                            }
                            q = &frame->sprites[11];
                            k = gKills;
                            d = k / 10 * 8;
                            if (d == 0) {
                                setUV4(q, 0, 0xD6, 7, 0xDD);
                            } else {
                                setUV4(q, d, 0, d + 8, 7);
                            }
                            q++;
                            d = k % 10 * 8;
                            setUV4(q, d, 0, d + 8, 7);
                            for (k = 0, enemy = &gObjects[11]; k < 3; k++, enemy++) {
                                enemy->visible = 1;
                            }
                            k = gStage;
                            gLastStage = k;
                            enemy = &gObjects[38];
                            if ((u32) gKills >= 40 && k < 32) {
                                gPerfectSound = 1;
                                if (k == 3) {
                                    gFirstStagePerfect = 1;
                                }
                                if (((u32) gShotsFired < 50 || (k == 3 && gClearTime < 1116)) && gDoubleShip == 0) {
                                    gObjects[42].visible = 1;
                                    gDoubleShip = 1;
                                    x = gObjects[41].x;
                                    gObjects[42].x = x + 15;
                                }
                                enemy->visible = 1;
                                enemy->wait = 320;
                            } else if (gContinued == 0 && gStage < 32) {
                                gStage = 32;
                            }
                            gShotsFired = 0;
                            if (gStage != 35) {
                                if (gPerfectSound != 0) {
                                    PlaySound(6);
                                } else {
                                    PlaySound(5);
                                }
                            }
                            gPerfectSound = 0;
                            if (gStage < 35) {
                                gStageTimer = (u32) gKills >= 40 ? -360 : -300;
                            }
                            for (a = 0, enemy = &gObjects[28]; a < 6; a++, enemy++) {
                                enemy->visible = 0;
                            }
                            if ((held & 0x100) && (u32) gKills < 40) {
                                if (gStage != 35) {
                                    gContinuesUsed++;
                                    PlaySound(4);
                                    gStage = k - 4;
                                    gNextPaths -= 15;
                                    gNextKinds -= 15;
                                    gNextStarts -= 30;
                                }
                            }
                            gWave = 1;
                            gKills = 0;
                            gStage += 4;
                            if ((u32) (gStage - 32) < 3) {
                                gStage = 35;
                                o = &gObjects[1];
                                o->timer = 255;
                                o->visible = 1;
                                o++;
                                o->visible = 1;
                            }
                            SHOW_NAME()
                        }
                        if (gStage < 35) {
                            gNextPaths += 3;
                            gNextStarts += 6;
                        } else {
                            gNextPaths = gEndPaths;
                            gNextStarts = gBonusU;
                        }
                        gNextKinds += 3;
                        for (a = 1, enemy = &o[1]; a < 8; a++, enemy++) {
                            enemy->turn = 0;
                            enemy->path = 0;
                            enemy->wait = 0;
                            enemy->pathPos = 15;
                        }
                        o = &gObjects[50];
                    }
                    if (gNextKinds[-1] != 0) {
                        if (j < 4) {
                            i = gNextPaths[-2];
                            a = j * 8 + 1;
                            if (gStage >= 32) {
                                a += 0x4000;
                            }
                        } else {
                            i = gNextPaths[-1];
                            a = (j - 4) * 8 + 1;
                            if (gStage >= 32) {
                                a += 0x4000;
                            }
                        }
                    } else {
                        if (j & 1) {
                            i = gNextPaths[-1];
                        } else {
                            i = gNextPaths[-2];
                        }
                        a = j * 8 + 1;
                    }
                    if (i & 0x40) {
                        o->mirror = -1;
                    } else {
                        o->mirror = 1;
                    }
                    o->wait = a;
                    o->path = i & 0x1F;
                    gWaveKills = 0;
                    o->speed2 = 0;
                    o->speed = 0;
                    o->angle = 0;
                    o->turn = 0;
                    o->timer = 0;
                    o->pathPos = 0;
                    o->hits = 1;
                    if (j >= 4) {
                        o->y = gNextStarts[-3] * 0x5300 / 90;
                        o->x = gNextStarts[-2] * 0x5300 / 90;
                        switch (gNextStarts[-1]) {
                        case 0:
                            o->angle = 0x100;
                            break;
                        case 2:
                            o->angle = 0x300;
                            break;
                        case 3:
                            o->angle = 0x200;
                            break;
                        }
                    } else {
                        o->y = gNextStarts[-6] * 0x5300 / 90;
                        o->x = gNextStarts[-5] * 0x5300 / 90;
                        switch (gNextStarts[-4]) {
                        case 0:
                            o->angle = 0x100;
                            break;
                        case 2:
                            o->angle = 0x300;
                            break;
                        case 3:
                            o->angle = 0x200;
                            break;
                        }
                    }
                    if (gNextKinds[-1] != 0) {
                        if (j < 4) {
                            i = gNextKinds[-3];
                        } else {
                            i = gNextKinds[-2];
                        }
                    } else {
                        if (j & 1) {
                            i = gNextKinds[-2];
                        } else {
                            i = gNextKinds[-3];
                        }
                    }
                    if (gStage < 32) {
                        o->kind = i;
                        u = gSpriteU[i];
                        v = gSpriteV[i];
                        setUV4(p, u, v - 1, u + 16, v + 16);
                    }
                } else {
                    if (o->hits > 0) {
                        o->speed = t << 4 & 0xF00;
                        o->speed2 = t << 8 & 0xF00;
                    }
                    t = (*path)[n++];
                    if (t >= 127) {
                        t -= 256;
                    }
                    o->turn = t;
                    t = (*path)[n++];
                    o->wait = t;
                    o->pathPos = n;
                }
            }
            o->wait--;
        }
    }
    if ((pressed & 0x100) && gStage >= 32) {
        if (gStageTimer < 0) {
            z = gLastStage;
            if (z == 31 && gObjects[38].wait != 0) {
                gLastStage = 3;
            }
            PlaySound(4);
            gContinued = 1;
            gWave = 0;
            gStage = gLastStage;
            i = gLastStage / 4;
            i *= 15;
            gNextStarts = &gStageStarts[i * 2];
            gNextPaths = &gStagePaths[i];
            gNextKinds = &gStageKinds[i];
            gContinuesUsed++;
            for (a = 0, enemy = &gObjects[50]; a < 8; a++, enemy++) {
                enemy->turn = 0;
                enemy->path = 0;
                enemy->wait = 0;
                enemy->pathPos = 15;
            }
            SHOW_NAME()
            o = &gObjects[1];
            o->visible = 0;
            o++;
            o->visible = 0;
        }
    }
    if (gStageTimer >= 0 && gStage >= 32) {
        o = &gObjects[1];
        o->timer -= 3;
        if (o->timer < 64) {
            o->timer -= 2;
        }
        i = o->timer;
        if (i < 0) {
            return 0;
        }
        i = 255 - i;
        frame->sprites[1].r0 = i;
        frame->sprites[1].g0 = i;
        frame->sprites[1].b0 = i;
        frame->sprites[2].r0 = i;
        frame->sprites[2].g0 = i;
        frame->sprites[2].b0 = i;
    }
    if ((u32) (gStageTimer - 16) < 134 && gStage < 32) {
        if (gStageTimer == 16) {
            PlaySound(7);
        }
        gObjects[14].visible = 0;
        gContinued = 0;
        gObjects[35].visible = 1;
        gObjects[36].visible = 1;
    } else if (gStageTimer == 150) {
        gShotSoundOff = 0;
        gObjects[35].visible = 0;
        gObjects[36].visible = 0;
        gClearTime = 0;
        gShotsFired = 0;
        gBonusStage = gStage;
    }
    if (gStageTimer > 25 && gStage < 32) {
        for (i = 0, o = &gObjects[28]; i < 6; i++, o++) {
            if (o->kind != 0 && --o->timer == -1) {
                o->visible = 1;
                o->kind = 0;
            }
        }
    }
    o = &gObjects[15];
    if (o->timer != 0 && --o->timer == 0) {
        for (i = 0; i < 5; i++, o++) {
            o->visible = 0;
        }
        for (i = 0, o = &gObjects[11]; i < 3; i++, o++) {
            o->visible = 0;
        }
    }
    o = &gObjects[38];
    if (o->wait > 0) {
        o->wait--;
        if ((o->wait & 15) >= 9 && o->wait > 224) {
            o->visible = 0;
        } else {
            o->visible = 1;
        }
        if (o->wait == 0) {
            o->visible = 0;
        }
    } else {
        o->wait = 0;
    }
    if (o->wait > 0 && gLastStage == 31) {
        gLastStagePerfect = 1;
        gObjects[14].visible = 1;
    }
    for (i = 0, o = &gObjects[50]; i < 8; i++, o++) {
        o->visible = 0;
    }
    if (gStageTimer > 180) {
        for (p = &frame->sprites[50], o = &gObjects[50], i = 50; i < 58; i++, p++, o++) {
            if (o->hits > 0) {
                m = o->angle;
                t = m + o->mirror * o->turn;
                t &= 0x3FF;
                o->angle = t;
                gEnemyAngle = t;
                if ((gEnemyAngle & 0xFF) > 234) {
                    gEnemyAngle = (gEnemyAngle & 0xFF00) + 0x100;
                } else {
                    gEnemyAngle += 21;
                }
                gEnemyAngle = ((gEnemyAngle >> 1) + (gEnemyAngle >> 2) >> 5) % 24;
                if (!(gGameTimer & 1)) {
                    k = o->speed;
                } else {
                    k = o->speed2;
                }
                switch (t / 128) {
                case 0:
                case 8:
                    b = t & 0x7F;
                    y = o->y -= k;
                    x = o->x -= k * b >> 7;
                    break;
                case 1:
                    b = 0x7F - (t & 0x7F);
                    x = o->x -= k;
                    y = o->y -= k * b >> 7;
                    break;
                case 2:
                    b = t & 0x7F;
                    x = o->x -= k;
                    y = o->y += k * b >> 7;
                    break;
                case 3:
                    b = 0x7F - (t & 0x7F);
                    y = o->y += k;
                    x = o->x -= k * b >> 7;
                    break;
                case 4:
                    b = t & 0x7F;
                    y = o->y += k;
                    x = o->x += k * b >> 7;
                    break;
                case 5:
                    b = 0x7F - (t & 0x7F);
                    x = o->x += k;
                    y = o->y += k * b >> 7;
                    break;
                case 6:
                    b = t & 0x7F;
                    x = o->x += k;
                    y = o->y -= k * b >> 7;
                    break;
                case 7:
                    b = 0x7F - (t & 0x7F);
                    y = o->y -= k;
                    x = o->x += k * b >> 7;
                    break;
                }
                if (o->kind == 6) {
                    k = gEnemyAngle;
                    k %= 6;
                    j = p - q;
                    k *= 16;
                    p->u0 = k;
                    p->u2 = k;
                    p->u1 = k + 16;
                    p->u3 = k + 16;
                    twin = &other->sprites[j];
                    twin->u0 = k;
                    twin->u2 = k;
                    twin->u1 = k + 16;
                    twin->u3 = k + 16;
                    switch (gEnemyAngle / 6) {
                    case 0:
                        gEnemyAngle = 18;
                        break;
                    case 1:
                        gEnemyAngle = 12;
                        break;
                    case 2:
                        gEnemyAngle = 6;
                        break;
                    case 3:
                        gEnemyAngle = 0;
                        break;
                    }
                } else {
                    c = gSpriteV[o->kind];
                    u = gSpriteU[o->kind];
                    v = c - 1;
                    if (gEnemyAngle & 1) {
                        u += 16;
                    }
                    setUV4(p, u, v, u + 16, c + 16);
                }
                x >>= 8;
                x &= 0x1FF;
                if (x > 0x1C0) {
                    x -= 0x200;
                }
                x = x * 90 / 100 + 16;
                y >>= 8;
                y &= 0x1FF;
                if (y > 0x1F0) {
                    y -= 0x200;
                }
                y = y * 92 / 100;
                p->x0 = x + gCornerX0[gEnemyAngle];
                p->y0 = y + gCornerY0[gEnemyAngle];
                p->x1 = x + gCornerX1[gEnemyAngle];
                p->y1 = y + gCornerY1[gEnemyAngle];
                p->x2 = x + gCornerX2[gEnemyAngle];
                p->y2 = y + gCornerY2[gEnemyAngle];
                p->x3 = x + gCornerX3[gEnemyAngle];
                p->y3 = y + gCornerY3[gEnemyAngle];
                o->visible = 1;
            } else if (o->hits >= 0) {
                n = o->speed;
                if (o->timer <= 0) {
                    o->speed = ++n;
                    if (n > 6) {
                        o->hits = -1;
                        o->visible = -1;
                    } else if (n < 6) {
                        u = gSpriteU[12 + n];
                        v = gSpriteV[12 + n];
                        setUV4(p, u, v, u + 31, v + 32);
                        o->timer = 2;
                    } else {
                        o->x += 8;
                        o->timer = 1;
                        o->y += 8;
                        if (o->angle != 0x8000) {
                            o->angle = o->kind;
                        } else {
                            o->angle = 22;
                            if (gStage > 15) {
                                o->x -= 8;
                            }
                        }
                        o->kind = 23;
                        if (o->angle == 1) {
                            setUV4(p, 0, 0x50, 0x10, 0x5F);
                            o->timer = 50;
                            o->kind = 21;
                        }
                        if (o->angle == 22) {
                            u = gBonusU[gBonusStage / 8];
                            v = gBonusV[gBonusStage / 8];
                            if (gBonusStage < 16) {
                                setUV4(p, u, v, u + 16, v + 15);
                            } else {
                                setUV4(p, u, v, u + 30, v + 15);
                            }
                            o->timer = 50;
                            o->kind = 22;
                            o->kind = gBonusStage * 256 + 22;
                        } else {
                            o->visible = -1;
                        }
                    }
                } else {
                    o->timer--;
                }
                x = o->x;
                y = o->y;
                if (o->kind < 18) {
                    setXY4(p, x, y, x + 31, y + 32);
                } else {
                    b = o->kind;
                    k = b & 0xFF;
                    b = (s16) b / 256;
                    if (b < 16 || k == 21) {
                        setXY4(p, x, y, x + 16, y + 15);
                    } else {
                        setXY4(p, x, y, x + 30, y + 15);
                    }
                }
                o->visible = ~o->visible;
            }
        }
    }
    p = &frame->sprites[41];
    o = &gObjects[41];
    r = &frame->sprites[42];
    t = ((held & 0x200A) != 0) - ((held & 0x8005) != 0);
    enemy = &gObjects[42];
    if (t > 0) {
        t += gShipStep;
    } else if (t < 0) {
        t -= gShipStep;
    }
    gShipStep ^= 1;
    x = o->x;
    y = o->y;
    x += t;
    if (x <= 16 || (u32) x > 188 - gDoubleShip * 15) {
        x = o->x;
    }
    o->x = x;
    setXY4(p, x, y, x + 15, y + 16);
    x += 15;
    enemy->x = x;
    setXY4(r, x, y, x + 15, y + 16);
    if ((pressed & 0xF0) || (held & 0x10)) {
        if (o->timer == 0) {
            o->timer = 12;
            enemy = &gObjects[43];
            o2 = &gObjects[45];
            if (enemy->visible == 0) {
                if (gShotSoundOff == 0) {
                    PlaySound(3);
                }
                gShotsFired++;
                enemy->x = o->x;
                enemy->y = o->y;
                enemy->visible = 1;
                enemy->speed = -5;
                o->timer = 6;
                if (gDoubleShip != 0) {
                    o2->x = o->x + 16;
                    o2->y = o->y;
                    o2->visible = 1;
                    o2->speed = -5;
                }
            } else {
                enemy++;
                o2++;
                if (enemy->visible == 0) {
                    if (gShotSoundOff == 0) {
                        PlaySound(3);
                    }
                    gShotsFired++;
                    enemy->x = o->x;
                    enemy->y = o->y;
                    enemy->visible = 1;
                    enemy->speed = -5;
                    o->timer = 6;
                    if (gDoubleShip != 0) {
                        o2->x = o->x + 16;
                        o2->y = o->y;
                        o2->visible = 1;
                        o2->speed = -5;
                    }
                }
            }
        } else {
            o->timer--;
        }
    } else if (o->timer != 0) {
        o->timer--;
    }
    d = gGameTimer & 1;
    for (o = &gObjects[43], i = 0, p = &frame->sprites[43]; i < 4; i++, o++, p++) {
        if (o->visible != 0) {
            y = o->y;
            y += o->speed - d;
            y &= 0x1FF;
            if ((u32) (y - 491) < 13) {
                o->visible = 0;
                o->x = -8;
            }
            x = o->x;
            o->y = y;
            setXY4(p, x, y, x + 15, y + 16);
            y += 8;
            x += 8;
            for (r = &frame->sprites[50], enemy = &gObjects[50], n = 50; n < 58; n++, r++, enemy++) {
                if (enemy->visible != 0 && enemy->hits > 0) {
                    m = enemy->x >> 8;
                    j = enemy->y >> 8;
                    m &= 0x1FF;
                    if (m > 0x1C0) {
                        m -= 0x200;
                    }
                    m = m * 90 / 100 + 16;
                    j &= 0x1FF;
                    if (j > 0x1F0) {
                        j -= 0x200;
                    }
                    j = j * 92 / 100;
                    m -= x;
                    j -= y;
                    t = m * m + j * j;
                    if (t < 68) {
                        enemy->hits--;
                        if (enemy->kind == 0) {
                            PlaySound(1);
                            r->u0 -= 32;
                            r->u1 -= 32;
                            r->u2 -= 32;
                            r->u3 -= 32;
                            r->v0 += 24;
                            r->v1 += 24;
                            r->v2 += 24;
                            r->v3 += 24;
                            t = r - q;
                            r = &other->sprites[t];
                            r->u0 -= 32;
                            r->u1 -= 32;
                            r->u2 -= 32;
                            r->u3 -= 32;
                            r->v0 += 24;
                            r->v1 += 24;
                            r->v2 += 23;
                            r->v3 += 23;
                            enemy->hits++;
                            enemy->kind = 1;
                            r = &frame->sprites[t];
                        } else {
                            PlayHitSound(enemy->kind);
                            gKills++;
                            if ((u32) ++gWaveKills >= 8) {
                                enemy->angle = 0x8000;
                                for (b = 0, o2 = &gObjects[50]; b < 8; b++, o2++) {
                                    o2->pathPos = 0;
                                    o2->path = 16;
                                    o2->wait = 0;
                                }
                                enemy->turn = 0;
                                enemy->timer = 2;
                                enemy->speed = 0;
                            } else {
                                enemy->angle = 0;
                                enemy->turn = 0;
                                enemy->timer = 2;
                                enemy->speed = 0;
                            }
                            enemy->x = m + x - 16;
                            m = enemy->x;
                            enemy->y = j + y - 16;
                            j = enemy->y;
                            setUV4(r, 0, 0x30, 0x1F, 0x50);
                            setXY4(r, m, j, m + 31, j + 32);
                            enemy->visible = 1;
                        }
                        o->visible = 0;
                        n = 58;
                    }
                }
            }
        }
    }
    if (gDoubleShip != 0) {
        for (i = 0, o = &gObjects[43]; i < 4; i++, o++) {
            if (o->visible == 0) {
                if (i < 2) {
                    o += 2;
                    o->visible = 0;
                    o->x = -8;
                    o -= 2;
                } else {
                    o -= 2;
                    o->visible = 0;
                    o->x = -8;
                    o += 2;
                }
            }
        }
    }
    star = &frame->stars[14];
    o = &gObjects[64];
    m = 0;
    if ((u32) gStageTimer > 150 || gStage >= 32) {
        m = 1;
    }
    j = 0;
    if (gStageTimer < 0 && gStage < 4) {
        j = gFirstStageDone == 0;
    }
    k = gLastStage / 2;
    for (i = 14; i < 192; i++, star++, o++) {
        x = o->x;
        y = o->y;
        n = o->angle + o->speed + k;
        o->hits++;
        o->hits &= 0x3F;
        if (j == 0) {
            if (m != 0) {
                y += n >> 4;
            } else {
                y += (n >> 4) * gStageTimer / 150;
            }
        }
        o->y = y;
        n &= 15;
        o->angle = n;
        if (y > 240) {
            o->y -= 240;
        }
        if (--o->speed2 <= 0) {
            o->speed2 = 8;
            o->timer--;
            o->timer &= 3;
        }
        star->x0 = x;
        star->y0 = y;
        if (!(o->timer & 1)) {
            o->visible = o->timer;
        }
    }
    o = &gObjects[21];
    if (gStage < 32 || gStageTimer < 0) {
        o->visible = 1;
        m = gGameTimer * 4 & 0xFF;
        p = &frame->sprites[21];
        if (m > 127) {
            m = 255 - m;
        }
        x = o->x;
        y = o->y;
        color = -128 - m;
        if (gTekkenLoaded != 0) {
            setUV4(p, 0, 0x9E, 0x70, 0xAE);
            y -= 5;
            setXY4(p, x, y, x + 112, y + 16);
            gObjects[20].visible = 1;
            color = 128 - color;
            frame->sprites[20].r0 = color;
            frame->sprites[20].g0 = color;
            frame->sprites[20].b0 = color;
            color = 128 - color;
        } else {
            setXY4(p, x, y - 2, x + 112, y + 18);
        }
        p->r0 = color;
        p->g0 = color;
        p->b0 = color;
    } else {
        gObjects[21].visible = 0;
        gObjects[20].visible = 0;
    }
    o = &gObjects[22];
    if (gStage == 3 && o->visible != 0) {
        if (gStageTimer >= 150) {
            o->visible = 0;
            o++;
            o->visible = 0;
        } else if (gStageTimer > 0 && o->timer != 0) {
            if (gStageTimer == 1) {
                p = &frame->sprites[22];
                p->tpage = LoadClut(1, 1, 0x140, 0);
                SetSemiTrans(p, 1);
                p = &frame->sprites[23];
                p->tpage = LoadClut(1, 1, 0x140, 0);
                SetSemiTrans(p, 1);
            }
            o->timer--;
            color = o->timer;
            frame->sprites[22].r0 = color;
            frame->sprites[22].g0 = color;
            frame->sprites[22].b0 = color;
            frame->sprites[23].r0 = color;
            frame->sprites[23].g0 = color;
            frame->sprites[23].b0 = color;
        }
    }
    for (p = frame->sprites, o = gObjects, i = 0; i < 22; i++, p++, o++) {
        if (o->visible != 0) {
            AddPrim(&layer[1], p);
        }
    }
    for (star = frame->stars, n = 0; n < 14; n++) {
        AddPrim(&layer[1], star++);
    }
    for (; i < 64; i++, p++, o++) {
        if (o->visible != 0) {
            AddPrim(&layer[1], p);
        }
    }
    for (o = &gObjects[78], i = 14; i < 192; i++, star++, o++) {
        if (o->visible != 0) {
            AddPrim(&layer[1], star);
        }
    }
    ((P_TAG *) &frame->ot[15])->addr = ((P_TAG *) ot)->addr;
    ((P_TAG *) ot)->addr = (u32) frame;
    gStageTimer++;
    return 1;
}

