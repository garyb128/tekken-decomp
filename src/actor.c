#include "common.h"
#include "fighter.h"

s32 exit();
s32 GetCpxReadStatus();
s32 printf();

s32 wait_cd_read_complex(s32 sector) {
    s32 pos[4];
    s32 tries = 0;
    s32 status;

    for (;;) {
        status = GetCpxReadStatus(pos);
        tries++;
        if (status < 0) {
            printf("ERROR!! wait_cd_read_complex() in actor.c\n ret = %08x\n", status);
            status = exit(1);
        }
        if (sector < 0) {
            if (status == 0) {
                break;
            }
        } else if (sector < pos[0]) {
            break;
        }
    }
    return tries;
}

typedef struct { s32 a, b, c, d; } Stg;
typedef struct { s32 id, flags, nobj, objects; u8 p10[0x62F0]; } Mdl;
typedef struct { s32 id, flags, nobj, objects; u8 p10[0x8F0]; } Shd;
extern u16 gStage;
extern s16 gModelIds[2];
extern Mdl gFighterModels[2];
extern Shd gShadowModels[2];
extern Stg gStageShadows[];

typedef struct { void *hdr, *buf, *vb; s32 adr, f10; } Req;
extern s32 gLoadedModelIds[2];
extern u8 gLoadBuffer[];
extern u8 gWorkBuffer[];
extern Req gFighterCdRequest;

void LoadFighterModels(void *a, void *b) {
    s32 sz[6];
    void *p;
    s32 i, j, k, n1, n2;
    void *q;
    s32 vb;
    void *buf;
    s32 adr;
    u8 *arc;

    InitPacketBuffers();
    for (j = 0, p = a; j < 2; j++, p = b) {
        gModelIds[j] = GetFighterModelIndex(p);
    }
    MkInitMkShadow(gStageShadows[gStage].c, gStageShadows[gStage].d);
    printf("MkInitMkShadow End\n");
    for (i = 0, p = a; i < 2; i++, p = b) {
        if (gLoadedModelIds[i] != gModelIds[i]) {
            buf = GetVabHeadBuffer(i + 4);
            arc = gLoadBuffer;
            vb = gWorkBuffer;
            adr = 0x80194000;
            if (i == 0) {
                adr = 0x80140000;
            }
                                    gFighterCdRequest.hdr = arc;
            gFighterCdRequest.buf = buf;
            gFighterCdRequest.vb = vb;
            gFighterCdRequest.adr = adr;
            gFighterCdRequest.f10 = 0;
            printf("-----start_cd_read_complex(%d)\n", gModelIds[i]);
            while (start_cd_read_complex(gModelIds[i], &gFighterCdRequest) != 0) {
            }
            sz[0] = wait_cd_read_complex(0);
            sz[1] = wait_cd_read_complex(1);
            sz[2] = wait_cd_read_complex(2);
            sz[3] = wait_cd_read_complex(3);
            sz[4] = wait_cd_read_complex(4);
            sz[5] = wait_cd_read_complex(-1);
            n1 = DecompressNlz(GetArcEntry(0, arc), &gShadowModels[i]);
            if (n1 > 0x900 || (n2 = DecompressNlz(GetArcEntry(1, arc), &gFighterModels[i])) > 0x6300) {
                printf("ERROR! model data file size is too large!\n in actor.c");
                printf(":%dP_kag TMD_SDW_MAX=%d, nlz=%d\n", i + 1, 0x900, n1);
                printf(":%dP_kmd TMD_MAN_MAX=%d, nlz=%d\n", i + 1, 0x6300, n2);
                exit(1);
            }
            CloseVab(i + 4);
            OpenVabHead(i + 4, buf);
            DrawSync(0);
            LoadFighterTextures(i, GetArcEntry(2, arc), 0, 0);
            DrawSync(0);
            LoadEffectTexture(p, GetArcEntry(3, arc));
            TransferVabBody(i + 4, vb);
            printf("HDR=%d MDL=%d VH=%d VB=%d MOT=%d end=%d\n", sz[0], sz[1], sz[2], sz[3], sz[4], sz[5]);
        }
        gLoadedModelIds[i] = gModelIds[i];
    }
    for (j = 0, p = a; j < 2; j++, p = b) {
        ActInit(p, j);
        printf("ActInit(Player %d) End\n", j);
    }
    func_8004E4DC();
    DrawSync(0);
}

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 flag; s16 m[10]; s32 t[3]; MATRIX w; u8 p44[0xC]; } Qa;
typedef struct { s32 attribute; Qa *coord2; s32 *tmd; u8 pC[8]; s32 packets[2]; u8 p1C[8]; } Xa;
typedef struct { u8 p0[0x2C0]; Qa rootCoord; Xa parts[19]; Qa joints[18]; u8 pB5C[0xA0]; s16 screenPos, screenDepth; u8 pC00[0x178]; Xa shadowParts[19]; s32 *shadowStart[2], *shadowEnd[2]; } Act;
typedef struct { s16 (*pos)[3]; s16 f4; s16 part[23]; } Kmd;
extern s16 gPartParents[];
extern Kmd gSkeletons[];
extern s32 gParentJoints[];
extern s8 sEnd[];

void ActInit(Act *p, s32 n) {
    Qa *root = &p->rootCoord;
    Xa *x = p->parts;
    Xa *s = p->shadowParts;
    Qa *q = p->joints;
    s16 k = gModelIds[n];
    s32 i, v;
    s32 c;

    printf("Init KMD:%dP-%d Start...", n + 1, k);
    GsMapModelingData(&gFighterModels[n].flags);
    GsMapModelingData(&gShadowModels[n].flags);
    for (i = 0; i < 2; i++) {
        p->shadowStart[i] = (s32 *) GetFlatPacket(i);
    }
    InitCoordinate(0, root);
    for (i = 0; i < 18; i++) {
        c = k;
        if (gSkeletons[c].part[i] < 0) {
            v = 0x80000000;
        } else {
            InitTexturedObject(&gFighterModels[n].objects, &x[i], gParentJoints[i], gStageShadows[gStage].a, n);
            InitFlatObject(&gShadowModels[n].objects, &s[i], gParentJoints[i], gStageShadows[gStage].b);
            v = 0x40;
        }
        x[i].attribute = v;
        x[i].coord2 = &q[i];
        InitCoordinate(gPartParents[i] < 0 ? root : x[gPartParents[i]].coord2, &q[i]);
        q[i].t[0] = gSkeletons[c].pos[i][0];
        q[i].t[1] = gSkeletons[c].pos[i][1];
        q[i].t[2] = -gSkeletons[c].pos[i][2];
    }
    for (i = 0; i < 2; i++) {
        p->shadowEnd[i] = (s32 *) (GetFlatPacket(i) - 0x18);
    }
    printf(sEnd, n);
}

typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u32 mode; Rect *crect; s32 caddr; Rect *prect; s32 paddr; } Tim;

void LoadFighterTextures(s32 side, s32 n, s32 x, s32 y) {
    Tim tim;
    s32 i, data;

    DrawSync(0);
    for (i = 0; (data = GetArcEntry(i, n)) != 0; i++) {
        if (OpenTIM(data) == -1) {
            printf("TIM OPEN ERROR! in actor.c\n");
            return;
        }
        ReadTIM(&tim);
        if (tim.prect->x != 0 || tim.prect->y != 0) {
            tim.prect->x += x;
            tim.prect->y += y;
            if (tim.mode & 8) {
                if (side != 0) {
                    tim.crect->y += 8;
                }
                DrawSync(0);
                LoadImage(tim.crect, tim.caddr);
            }
            if (side != 0) {
                tim.prect->y += 0x80;
            }
            DrawSync(0);
            LoadImage(tim.prect, tim.paddr);
        }
    }
}

s32 PlayFighterSe();
extern s32 gMotionSes;
extern s16 gMotionSeNumbers[];

void PlayMotionSe(id, player) s16 id; s16 player; {
    if (((s16 (*)[2]) &gMotionSes)[id][0] != 0xFF) {
        PlayFighterSe(((s16 (*)[2]) &gMotionSes)[id][0], ((s16 (*)[2]) gMotionSeNumbers)[id][0], player);
    }
}

extern s32 gFighterVoiceTable;

void PlayFighterVoice(player, character, voice) s16 player; s16 character; s32 voice; {
    s16 *table = (s16 *) &gFighterVoiceTable;
    s16 *row = table + character * 10;

    PlayFighterSe(6, row[voice & 0xFF], player);
}

void PlayFighterVoiceNo(player, character, voice) s16 player; s16 character; s16 voice; {
    ((s32 (*)()) PlayFighterVoice)(player, character, voice);
}

void PlayKoVoice(player, character) s16 player; s16 character; {
    ((s32 (*)()) PlayFighterVoice)(player, character, 5);
}

typedef struct { s16 a, b; } Se;
extern const Se gHitSes[];

void PlayHitSe(c, n) s16 c; u8 n; {
    if (gHitSes[n].a != 0xFF) {
        PlayFighterSe(gHitSes[n].a, gHitSes[n].b, c);
    }
}

s32 ToMetalHitSe(se) s16 se; {
    if (se == 0x10 || se == 0x16 || se == 0x18 || se == 0x19) {
        return 0x1B;
    }
    return se;
}

INCLUDE_RODATA("asm/nonmatchings/actor", gMotionSes);

INCLUDE_RODATA("asm/nonmatchings/actor", gFighterVoiceTable);

INCLUDE_RODATA("asm/nonmatchings/actor", gHitSes);

INCLUDE_RODATA("asm/nonmatchings/actor", gLandingSes);

INCLUDE_RODATA("asm/nonmatchings/actor", gFallSes);

extern u8 gSeBank[];
extern u8 gCharacters[];
extern s16 gKoVoicePlayed[2];
extern s16 *gSoundSequences[];
extern s16 *gAttackGrunts[];
extern u16 gFrameCount;
extern const s16 gFallSes[];
extern const s16 gLandingSes[];

void UpdateFighterSounds(Fighter *me, Fighter *foe) {
    s16 i;
    s16 oid;
    s16 f20;
    s16 f28;
    s16 f30 = 0;
    s16 who = me->player;
    s16 id;
    s16 bank;
    u8 lo;
    u8 tog;
    u16 *ev;
    s16 *seq, *t;
    s32 pos;

    f28 = 0;
    bank = gSeBank[who] & 1;
    f20 = 0;
    ev = me->motion->sounds;
    id = gCharacters[who];
    oid = gCharacters[(who + 1) & 1];
    if (me->knockedOut != 0) {
        PlayKoVoice(who, id);
        gKoVoicePlayed[who] = 1;
        f28 = 1;
    }
    if (foe->wasHit != 0 && foe->life == 0) {
        if (me->motion->hitFrom1 < 0xB) {
            PlayHitSe(who, 0x306, bank);
        } else {
            PlayHitSe(who, 0x30A, bank);
        }
        bank = bank == 0;
        f30 = 1;
    }
    for (i = 0; i < 3; i++, ev++) {
        lo = *ev;
        switch (*ev >> 8) {
        case 0:
            break;
        case 1:
            PlayHitSe(who, lo, bank);
            bank = (bank + 1) & 1;
            break;
        case 2:
            if (me->frame == me->motion->hitStart) {
                PlayHitSe(who, lo, bank);
                bank = (bank + 1) & 1;
            }
            break;
        case 3:
            if (me->hasHit != 0 && f30 == 0) {
                if (me->attackFlags & foe->guardFlags) {
                    PlayHitSe(who, 0xF, bank);
                } else if (oid == 3) {
                    if (me->motion->hitFrom1 < 0xB) {
                        if (me->damage >= 0xA) {
                            PlayHitSe((who + 1) & 1, 0x31E, bank);
                        } else {
                            PlayHitSe((who + 1) & 1, 0x31D, bank);
                        }
                    } else {
                        PlayHitSe((who + 1) & 1, 0x322, bank);
                    }
                } else {
                    PlayHitSe(who, lo, bank);
                }
                bank = (bank + 1) & 1;
            }
            break;
        case 4:
            if (me->frame == 1 && me->life != 0 && f20 == 0 && f28 == 0 && gKoVoicePlayed[who] == 0) {
                PlayFighterVoice(who, id, lo);
                f20 = 1;
            }
            break;
        case 5:
            if (me->frame == 1 && me->life != 0 && f20 == 0 && f28 == 0 && gKoVoicePlayed[who] == 0) {
                PlayFighterVoiceNo(who, id, lo);
                f28 = 1;
            }
            break;
        case 6:
            if (me->soundSeq != lo && me->motionStarted != 0) {
                me->soundSeq = lo;
                me->soundPos = 0;
                me->soundTime = 0;
            }
            break;
        }
    }
    if (me->soundSeq != -1 && IsMatchEndCamera() == 0) {
        pos = me->soundPos;
        me->soundTime += me->playDir;
        seq = gSoundSequences[me->soundSeq];
    loop:
            if (seq[pos] == 0 || me->wasHit != 0) {
                me->soundSeq = -1;
                me->soundPos = 0;
                me->soundTime = 0;
                goto end;
            }
            if (seq[pos] >= (s16) me->soundTime) {
                if ((s16) me->soundTime != seq[pos]) {
                    goto save;
                }
                if (seq[pos + 1] & 0x8000) { if ((seq[pos + 1] & 0x7F00) >> 8 != id) { i = 0; goto next; } } {
                    switch (((u8 *) &seq[pos + 1])[0]) {
                    case 0:
                        PlayMotionSe(seq[pos + 2], who);
                        break;
                    case 1:
                        PlayFighterVoice(who, id, seq[pos + 2]);
                        f20 = 1;
                        break;
                    case 2:
                        if (oid == 3) {
                            PlayHitSe((who + 1) & 1, (s16) ToMetalHitSe(seq[pos + 2]), bank);
                            bank = (bank + 1) & 1;
                        } else {
                            PlayHitSe(who, seq[pos + 2], bank);
                            bank = (bank + 1) & 1;
                        }
                        break;
                    case 3:
                        if (f20 == 0 && f28 == 0 && gKoVoicePlayed[(who + 1) & 1] == 0) {
                            PlayFighterVoiceNo((who + 1) & 1, oid, seq[pos + 2]);
                            bank = (bank + 1) & 1;
                        }
                        break;
                    case 4:
                        if (id == 3) {
                            PlayHitSe(who, (s16) ToMetalHitSe(seq[pos + 2]), bank);
                            bank = (bank + 1) & 1;
                        } else {
                            PlayHitSe((who + 1) & 1, seq[pos + 2], bank);
                            bank = (bank + 1) & 1;
                        }
                        break;
                    case 5:
                        if (who == 0) {
                            PlayMotionSe(seq[pos + 2], who);
                        } else {
                            PlayMotionSe(seq[pos + 2] + 1, who);
                        }
                        break;
                    case 6:
                        PlayFighterSe(6, seq[pos + 2], who);
                        break;
                    case 7:
                        PlayHitSe(who, seq[pos + 2], bank);
                        bank = (bank + 1) & 1;
                        break;
                    case 8:
                        if (oid == 3) {
                            PlayHitSe((who + 1) & 1, (s16) ToMetalHitSe(seq[pos + 2]), bank);
                            bank = (bank + 1) & 1;
                        } else {
                            PlayHitSe((who + 1) & 1, seq[pos + 2], bank);
                            bank = (bank + 1) & 1;
                        }
                        break;
                    case 9:
                        if (gKoVoicePlayed[who] == 0) {
                            PlayFighterVoice(who, id, seq[pos + 2]);
                            f20 = 1;
                        }
                        break;
                    }
                }
            }
        next:
            pos += 3;
            goto loop;
        save:
            me->soundPos = pos;
    } else {
        if (f20 == 0 && me->damage != 0 && me->isThrowing == 0 && me->frame == 1 && (gFrameCount & 1)) {
            t = gAttackGrunts[id];
            PlayFighterSe(6, t[(s16) (t[0] * (rand() & 0xFF) >> 8) + 1], who);
        }
        if (f28 == 0 && gKoVoicePlayed[who] == 0 && foe->hasHit != 0 && !(foe->attackFlags & me->guardFlags) && (gFrameCount & 3)) {
            if (foe->damage < 0x14) {
                PlayFighterVoiceNo(who, id, 3);
            } else {
                PlayFighterVoiceNo(who, id, 4);
            }
        }
        if (me->frame == me->motion->airStart && me->frame != 1) {
            {
            s32 b = bank;
            PlayHitSe(who, 0x13, b);
            bank = !b;
            }
        }
        if (me->hasFallen != 0) {
            {
            s32 b = bank;
            PlayHitSe(who, gFallSes[id], b);
            bank = !b;
            }
        } else if (me->hasLanded != 0 && NeedsLandingSe(me) != 0) {
            {
            s32 b = bank;
            PlayHitSe(who, gLandingSes[id], b);
            bank = !b;
            }
        }
    }
end:
    gSeBank[who] = bank;
}

s32 NeedsLandingSe(s32 p) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (((s16) ((Motion *) ((Fighter *) p)->motion)->sounds[0]) == 0xF) {
            return 0;
        }
    }
    return 1;
}

s32 SsSetStereo();

void SetSoundStereo(void) {
    SsSetStereo();
}

s32 SsSetMono();

void SetSoundMono(void) {
    SsSetMono();
}

s32 ClearVoiceSequences();
s32 func_8008B99C();
s32 func_8008BB84();
s32 func_8008BF94();
s32 func_80090158();
extern s32 gJoinSeTimer;
extern u8 gStereoOption;

void InitSound(void) {
    func_8008B99C();
    if (gStereoOption != 0) {
        SsSetStereo();
    } else {
        SsSetMono();
    }
    func_8008BB84(0x1000);
    func_8008BF94();
    func_80090158(0x7F, 0x7F);
    ClearVoiceSequences();
    gJoinSeTimer = 0;
}

s32 UpdateJoinSe();
s32 UpdateVoiceSequences();
s32 func_8009041C();

void UpdateSound(void) {
    UpdateVoiceSequences();
    UpdateJoinSe();
    func_8009041C();
}
