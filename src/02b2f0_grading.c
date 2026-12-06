/* @unit Grade */

#include <shinobi.h>
#include "includes.h" /* STATIC */
#include "serial_debug.h"
#include "02b2f0_grading.h"
#include "0100bc_sound.h"
#include "014f54_sprite.h"
#include "015034_text.h"
#include "1ba1c8_globals.h"
#include "01fa78_hud.h" /* var_hudState_8c22643c */
#include "020214_drive_cue.h" /* var_driveCueState_8c2264b8 */
#include "010e90_vibration.h"
#include "02e400_collision.h"
#include "02e2dc_bus_collision.h"
#include "023938_bus_drive.h"
#include "028258_signal.h"
#include "0289ac_pedestrians.h"
#include "02a9fc_message_box.h"
#include "02c884_stop.h"
#include "014a9c_tasks.h"
#include "02239c_render_queue.h"
#include "022464_render.h"
#include "01614c_replay_menu.h"
#include "01e27c_practice_menu.h"
#include "013ae8_route.h"
#include "015ab8_title.h"
#include "028ce4_title.h"
#include "024b4c_bus_camera.h"
#include "012324_io.h"
#include "0129cc_game.h"
#include "01d7fc_results.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Banner glyphs and 0129cc_game.c's MARK_* sprites share
 * var_markTexlist_8c1bc418: a 16x16 grid of 32x32 cells, an id's low nibble
 * picking the column and the high nibble the row. What 0x78 depicts is
 * unverified. */
#define GLYPH_SIZE        32.0f
#define ATLAS_CELLS       16
#define CELL_UV           0.0625f
#define GLYPH_Z           0.82644623f
#define MARK_RUN_PASSED   0x78
#define MARK_Z_RUN_PASSED -1.16f

#define MSG_SLOTS ((int)(sizeof(var_driveMsgQueue_8c228564) / \
                         sizeof(var_driveMsgQueue_8c228564[0])))

/* Newest slot's top edge; each older one sits a row above. */
#define FIRST_ROW_Y 192.0f

/* RunState.crossingState_0x64 */
#define CROSSING_IDLE    1
#define CROSSING_ARMED   2 /* in the approach, not yet stopped */
#define CROSSING_STOPPED 5

/* The accelerator pressed all the way: the pad's R trigger, or the
 * cabinet's pedal axis. */
#ifdef NAOMI_USE_ARCADE_BUS_CONTROLS
#define FULL_THROTTLE() (IoGetAxis_8c024c26(1) >= 0xfa)
#else
#define FULL_THROTTLE() (var_peripherals_8c1ba35c.r >= 0xff)
#endif

/* A penalty's points: DC's, or NAOMI's (whose banners print the number). */
#ifdef NAOMI_USE_ARCADE_PENALTIES
#define PENALTY(dc, arcade) (arcade)
#else
#define PENALTY(dc, arcade) (dc)
#endif

/* ====================
 * Type Declarations
 * ====================
 */

/* Task layout for driveEndFadeTask_8c02c69a. */
typedef struct {
    TaskAction action;
    void *state;
    int phase_0x08;
    int frames_0x0c;
    int field_0x10;
    int field_0x14;
    void *queuedItem_0x18;
    int field_0x1c;
} DriveEndFadeTask;

#ifdef NAOMI_ADD_RELINE_BUS
/* What a reline restores after GameEnterDrive_8c01306e re-enters the drive. */
typedef struct {
    int driveMarkIcon_0x00;
    int stopPhase_0x04;
    int announceRequested_0x08;
} RelineSave;
#endif

/* ====================
 * Initialized Globals
 * ====================
 */

STATIC int init_8c04bef0[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    9, 32, 33, 34, 35, 36, 37, 26,
    18, 16,
#else
    6, 32, 33, 34, 35, 36, 37,
#endif
};

STATIC int init_8c04bf0c[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    9, 32, 33, 34, 35, 36, 37, 26,
    18, 21,
#else
    9, 32, 33, 34, 35, 36, 37, 26,
    19, 16,
#endif
};

STATIC int init_8c04bf34[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    9, 32, 33, 34, 35, 36, 37, 26,
    19, 16,
#else
    9, 32, 33, 34, 35, 36, 37, 26,
    22, 16,
#endif
};

STATIC int init_8c04bf5c[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    7, 34, 35, 36, 37, 26, 18, 16,
#else
    7, 34, 35, 36, 37, 26, 19, 16,
#endif
};

STATIC int init_8c04bf7c[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    7, 34, 35, 36, 37, 26, 18, 21,
#else
    7, 34, 35, 36, 37, 26, 22, 16,
#endif
};

STATIC int init_8c04bf9c[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    7, 34, 35, 36, 37, 26, 19, 16,
#else
    4, 34, 35, 36, 37,
#endif
};

STATIC int init_8c04bfb0[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    8, 43, 50, 48, 52, 47, 26, 17,
    16,
#else
    8, 43, 50, 48, 52, 47, 26, 17,
    21,
#endif
};

STATIC int init_8c04bfd4[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    8, 43, 50, 48, 52, 47, 26, 18,
    16,
#else
    8, 43, 50, 48, 52, 47, 26, 20,
    16,
#endif
};

STATIC int init_8c04bff8[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    8, 43, 50, 48, 52, 47, 26, 19,
    16,
#else
    5, 43, 50, 48, 52, 47,
#endif
};

STATIC int init_8c04c010[] = {
    9, 48, 49, 50, 51, 52, 53, 26,
    17, 16,
};

STATIC int init_8c04c038[] = {
    9, 48, 49, 50, 51, 52, 53, 26,
    19, 16,
};

STATIC int init_8c04c060[] = {
    9, 44, 45, 32, 57, 58, 59, 26,
    17, 16,
};

STATIC int init_8c04c088[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    9, 44, 45, 32, 57, 58, 59, 26,
    18, 16,
#else
    9, 44, 45, 32, 57, 58, 59, 26,
    21, 16,
#endif
};

STATIC int init_8c04c0b0[] = {
    9, 58, 59, 32, 57, 52, 53, 26,
    17, 16,
};

STATIC int init_8c04c0d8[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    9, 58, 59, 32, 57, 52, 53, 26,
    17, 16,
#else
    9, 58, 59, 32, 57, 52, 53, 26,
    18, 16,
#endif
};

STATIC int init_8c04c100[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    8, 54, 55, 56, 46, 39, 26, 17,
    16,
#else
    7, 54, 55, 56, 46, 39, 26, 24,
#endif
};

STATIC int init_8c04c120[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    7, 60, 61, 62, 63, 26, 19, 16,
#else
    7, 60, 61, 62, 63, 26, 23, 16,
#endif
};

STATIC int init_8c04c140[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    9, 64, 65, 66, 67, 52, 53, 26,
    17, 16,
#else
    8, 64, 65, 66, 67, 52, 53, 26,
    21,
#endif
};

STATIC int init_8c04c164[] = {
    9, 32, 57, 68, 69, 52, 53, 26,
    17, 16,
};

STATIC int init_8c04c18c[] = {
    7, 70, 71, 41, 42, 26, 24, 16,
};

STATIC int init_8c04c1ac[] = {
    9, 72, 73, 74, 75, 64, 65, 26,
    19, 16,
};

STATIC int init_8c04c1d4[] = {
    8, 72, 73, 76, 64, 32, 26, 21,
    16,
};

STATIC int init_8c04c1f8[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    5, 77, 58, 26, 19, 16,
#else
    5, 77, 58, 26, 21, 16,
#endif
};

STATIC int init_8c04c210[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    6, 78, 79, 80, 26, 17, 16,
#else
    5, 78, 79, 80, 26, 21,
#endif
};

STATIC int init_8c04c228[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    8, 78, 81, 82, 50, 83, 26, 17,
    16,
#else
    7, 78, 81, 82, 50, 83, 26, 21,
#endif
};

STATIC int init_8c04c248[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    8, 78, 84, 85, 51, 86, 26, 17,
    16,
#else
    7, 78, 84, 85, 51, 86, 26, 21,
#endif
};

STATIC int init_8c04c268[] = {
    8, 87, 48, 64, 71, 88, 26, 18,
    16,
};

STATIC int init_8c04c28c[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    7, 89, 90, 91, 48, 26, 17, 16,
#else
    6, 89, 90, 91, 48, 26, 19,
#endif
};

STATIC int init_8c04c2a8[] = {
    7, 89, 90, 91, 48, 26, 17, 16,
};

STATIC int init_8c04c2c8[] = {
    4, 92, 93, 94, 95,
};

STATIC int init_8c04c2dc[] = {
    4, 10, 11, 12, 13,
};

STATIC int init_8c04c2f0[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    8, 38, 39, 40, 41, 42, 26, 19,
    16,
#else
    5, 38, 39, 40, 41, 42,
#endif
};

STATIC int init_8c04c308[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    10, 28, 29, 30, 85, 48, 91, 48,
    26, 17, 16,
#else
    9, 28, 29, 30, 85, 48, 91, 48,
    26, 21,
#endif
};

STATIC int init_8c04c330[] = {
#ifdef NAOMI_USE_ARCADE_PENALTIES
    10, 51, 28, 14, 31, 15, 105, 106,
    26, 18, 16,
#else
    10, 51, 28, 14, 31, 15, 105, 106,
    26, 17, 21,
#endif
};

/* Indexed by msgSet (0-0x21): {count, glyph id...} banner rows. Glyph ids
 * are not INSTR_* ids; init_penaltyMsgSetInstr_8c045208 maps a msgSet to
 * its INSTR_* line. */
STATIC int *init_penaltyMsgGlyphs_8c04c35c[] = {
    /* 0x00 */ init_8c04bef0, init_8c04bf0c, init_8c04bf34, init_8c04bf5c,
    /* 0x04 */ init_8c04bf7c, init_8c04bf9c, init_8c04bfb0, init_8c04bfd4,
    /* 0x08 */ init_8c04bff8, init_8c04c010, init_8c04c038, init_8c04c060,
    /* 0x0c */ init_8c04c088, init_8c04c0b0, init_8c04c0d8, init_8c04c100,
    /* 0x10 */ init_8c04c120, init_8c04c140, init_8c04c164, init_8c04c18c,
    /* 0x14 */ init_8c04c1ac, init_8c04c1d4, init_8c04c1f8, init_8c04c210,
    /* 0x18 */ init_8c04c228, init_8c04c248, init_8c04c268, init_8c04c28c,
    /* 0x1c */ init_8c04c2a8, init_8c04c2c8, init_8c04c2dc, init_8c04c2f0,
    /* 0x20 */ init_8c04c308, init_8c04c330,
};

/* =======================
 * Non-initialized Globals
 * =======================
 */

DriveMsgSlot var_driveMsgQueue_8c228564[4];

RunState var_runState_8c2285c4;

int var_wallHitBits_8c228660;

#ifdef NAOMI_DRAIN_LATE_POINTS
/* Set by each late drain, cleared on time; while set, msgSet 0x1d's banner
 * blinks. */
STATIC int var_lateBlinkOn_8c245028;
STATIC int var_lateBlinkTimer_8c24502c;
#endif

STATIC TrafficEntry *var_hitCandidate_8c228664;
STATIC TrafficEntry *var_hitVehicle_8c228668;

/* Snapshotted before the graders run, so they all see one value. */
STATIC float var_frameSpeed_8c22866c;

/* The bumped vehicle's speed before the bump, given to the player as
 * rebound speed. */
STATIC float var_bumpSpeed_8c228670;

/* One frame's driving state, snapshotted before the graders run.
 * laneA/B/C are the three road probes' lanes. offCourseBits is the larger
 * of probes A and B's ATTR_BUS_OFF_COURSE_* levels. headingVsRoad:
 * 0 = no road data, 1 = along the road, 2 = against it. */
STATIC int var_laneA_8c228674;
STATIC int var_laneB_8c228678;
STATIC int var_laneC_8c22867c;
STATIC int var_offCourseBits_8c228680;
STATIC int var_prevLane_8c228684;
STATIC int var_prevLaneFlags_8c228688;
STATIC int var_headingVsRoad_8c22868c;

/* One per offense category, in frames; negative = expired. */
STATIC int var_cooldownCollision_8c228690;
STATIC int var_cooldownOffCourse_8c228694;
STATIC int var_cooldownSignal_8c228698;
STATIC int var_cooldownLane_8c22869c;
STATIC int var_cooldownIntersection_8c2286a0;

#ifdef NAOMI_ADD_RELINE_BUS
STATIC RelineSave var_relineSave_8c245070;
#endif

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC void onFadeStopEnded_8c02c624(void);
STATIC void onFadeRunFailed_8c02c76a(void);
#ifdef NAOMI_DRAIN_LATE_POINTS
STATIC int isLateBlinkOn_8c042cfc(void);
#endif
#ifdef NAOMI_ADD_RELINE_BUS
STATIC void onFadeReline_8c044114(void);
#endif

/* ====================
 * Functions
 * ====================
 */

STATIC void drawMsgGlyphRow_8c02b2f0(float x, float y, int *ids, int count)
{
    NJS_QUAD_TEXTURE q;

    q.y1 = y;
    q.y2 = y + GLYPH_SIZE;

    for (; count > 0; count--, ids++) {
        int id = *ids;

        q.x1 = x;
        x += GLYPH_SIZE;
        q.x2 = x;

        q.u1 = (float)(id & 0xf) / ATLAS_CELLS;
        q.u2 = q.u1 + CELL_UV;

        /* Masked, not shifted, so the row still carries its factor of 16. */
        q.v1 = (float)(id & ~0xf) / (ATLAS_CELLS * ATLAS_CELLS);
        q.v2 = q.v1 + CELL_UV;

        njDrawQuadTexture(&q, GLYPH_Z);
    }
}

STATIC void driveMsgDraw_8c02b388(int unused)
{
    NJS_QUAD_TEXTURE q; /* unused; the original reserves its frame */
    int i;
    float y;

    if (var_runState_8c2285c4.runPassed_0x04 == 0) {
        njSetTexture(var_markTexlist_8c1bc418);
        njQuadTextureStart(1);
#ifdef NAOMI_SET_DRIVE_MSG_QUAD_ATTR
        njSetQuadTextureG(0x0a8f, 0xffffffff);
#else
        njSetQuadTextureG(0x0a8d, 0xffffffff);
#endif

        for (i = 0, y = FIRST_ROW_Y; i < MSG_SLOTS; i++, y -= GLYPH_SIZE) {
            DriveMsgSlot *slot = &var_driveMsgQueue_8c228564[i];
            if (slot->holdFrames != 0) {
                drawMsgGlyphRow_8c02b2f0(slot->x, y, slot->ids, slot->revealed);
            }
        }

        njQuadTextureEnd();
    } else {
#ifdef NAOMI_REPLACE_RUN_PASSED_SPRITE
        SpriteDraw_8c014f54(160.0f, 160.0f, MARK_Z_RUN_PASSED,
                            &var_menuState_8c1bc7a8.resourceGroupA_0x00, 2);
#else
        /* &var_markTexlist_8c1bc418 is the mark ResourceGroup's own address,
         * not a cast of its value -- see 1ba1c8_globals.h. */
        SpriteDraw_8c014f54(0.0f, 0.0f, MARK_Z_RUN_PASSED,
                            (ResourceGroup *)&var_markTexlist_8c1bc418,
                            MARK_RUN_PASSED);
#endif
    }

#ifdef NAOMI_DRAIN_LATE_POINTS
    if (isLateBlinkOn_8c042cfc()) {
        GradeDrawLateBlink_8c042c94();
    }
#endif
}

STATIC void adjustPoints_8c02b464(int msgSet, int delta) {
    int i;
    int *ids;

    if (var_playMode_8c1bb8d0 != PLAY_MODE_DEMO) {
        prefetch(&var_driveMsgQueue_8c228564[1]);

        if (delta < 0) {
            var_penaltyCount_8c1bb8f4 = var_penaltyCount_8c1bb8f4 + 1;
        } else if (var_progress_8c1ba1cc.difficulty_0xc4 == 2 && var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE) {
            return;
        }

#ifdef NAOMI_FREE_FIRST_SEGMENT
        if (var_currentSegment_8c228708 != 0 || var_currentCourseConfig_8c18ad18->timeOfDay_0x04 != 0)
#endif
        {
            var_runState_8c2285c4.driverPoints_0x0c += delta;
#ifdef NAOMI_TALLY_LOST_POINTS
            if (delta < 0) {
                IoSubtractTally_8c0246ea(delta);
            }
#endif
        }

        if (var_worstPenaltyDelta_8c1bb8f0 > delta) {
            var_worstPenaltyDelta_8c1bb8f0 = delta;
            var_worstPenaltyMsgSet_8c1bb8ec = msgSet;
        }

        if (var_runState_8c2285c4.driverPoints_0x0c < 0) {
            var_runState_8c2285c4.driverPoints_0x0c = 0;
        } else if (var_runState_8c2285c4.driverPoints_0x0c > var_runState_8c2285c4.driverPointsMax_0x10) {
            var_runState_8c2285c4.driverPoints_0x0c = var_runState_8c2285c4.driverPointsMax_0x10;
        }

        if (msgSet != -1) {
            if (delta > 0) {
                sdMidiPlay(var_midiHandles_8c0fcd28[5], 1, 4, 0);
            } else {
                sdMidiPlay(var_midiHandles_8c0fcd28[5], 1, 5, 0);
            }

            for (i = 3; i > 0; i--) {
                var_driveMsgQueue_8c228564[i] = var_driveMsgQueue_8c228564[i - 1];
            }

            ids = init_penaltyMsgGlyphs_8c04c35c[msgSet];
            var_driveMsgQueue_8c228564[0].count = *ids++;
            var_driveMsgQueue_8c228564[0].ids = ids;
            var_driveMsgQueue_8c228564[0].x = (640 - var_driveMsgQueue_8c228564[0].count * 32) / 2;
            var_driveMsgQueue_8c228564[0].revealed = 0;
            var_driveMsgQueue_8c228564[0].revealCounter = 0;
            var_driveMsgQueue_8c228564[0].holdFrames = 60;
        }
    }
}

#ifdef NAOMI_DRAIN_LATE_POINTS
STATIC void resetLateBlink_8c042c86(void) {
    var_lateBlinkOn_8c245028 = 0;
    var_lateBlinkTimer_8c24502c = 60;
}

void GradeDrawLateBlink_8c042c94(void) {
    int *ids;
    int count;

    if (++var_lateBlinkTimer_8c24502c >= 0 && var_lateBlinkTimer_8c24502c < 15.0f) {
        njSetTexture(var_markTexlist_8c1bc418);
        njQuadTextureStart(1);
        njSetQuadTextureG(0x0a8f, 0xffffffff);
        ids = init_penaltyMsgGlyphs_8c04c35c[0x1d];
        count = *ids++;
        drawMsgGlyphRow_8c02b2f0(50.0f, 400.0f, ids, count);
        njQuadTextureEnd();
    } else if (var_lateBlinkTimer_8c24502c > 27.0f) {
        var_lateBlinkTimer_8c24502c = 0;
    }
}

STATIC void setLateBlink_8c042cf4(void) {
    var_lateBlinkOn_8c245028 = 1;
}

STATIC int isLateBlinkOn_8c042cfc(void) {
    return var_lateBlinkOn_8c245028;
}

STATIC void clearLateBlink_8c042d02(void) {
    var_lateBlinkOn_8c245028 = 0;
}
#endif

STATIC void armCooldowns_8c02b578(int type) {
    var_cooldownCollision_8c228690 = 1;
    var_cooldownOffCourse_8c228694 = 1;
    var_cooldownSignal_8c228698 = 1;
    var_cooldownLane_8c22869c = 1;
    var_cooldownIntersection_8c2286a0 = 1;

    switch (type) {
    case 1:
        var_cooldownCollision_8c228690 = 0x96;
        var_runState_8c2285c4.signalId_0x38 = 0;
        break;
    case 2:
        var_cooldownOffCourse_8c228694 = 0xd2;
        var_runState_8c2285c4.signalId_0x38 = 0;
        break;
    case 3:
        var_cooldownSignal_8c228698 = 0x96;
        var_runState_8c2285c4.signalId_0x38 = 0;
        break;
    case 4:
        var_cooldownLane_8c22869c = 0xd2;
        break;
    case 5:
        var_cooldownIntersection_8c2286a0 = 0xd2;
        break;
    }
}

STATIC void knockBackPlayer_8c02b5d0(void) {
    BusDriveEnterKnockback_8c023bce();

    var_playerBus_8c1bbd9c->speed_0x27c = var_bumpSpeed_8c228670 + 0.3f;
    var_playerBus_8c1bbd9c->dirX_0x29c = -var_hitVehicle_8c228668->base.dirX_0x29c;
    var_playerBus_8c1bbd9c->dirZ_0x2a0 = -var_hitVehicle_8c228668->base.dirZ_0x2a0;
    var_playerBus_8c1bbd9c->dirX2_0x2ac = -var_hitVehicle_8c228668->base.dirX_0x29c;
    var_playerBus_8c1bbd9c->dirZ2_0x2b0 = -var_hitVehicle_8c228668->base.dirZ_0x2a0;

#ifdef NAOMI_ADD_CABINET_VIB_PLAYER
    if (var_frameSpeed_8c22866c < 0.1388889f) {
        IoVibStart_8c0242f4(3);
    } else if (var_frameSpeed_8c22866c < 0.2777778f) {
        IoVibStart_8c0242f4(4);
    } else {
        IoVibStart_8c0242f4(5);
    }
#else
    if (var_frameSpeed_8c22866c < 0.1388889f) {
        VibStart_8c010f7a(4);
    } else if (var_frameSpeed_8c22866c < 0.2777778f) {
        VibStart_8c010f7a(5);
    } else {
        VibStart_8c010f7a(6);
    }
#endif

    if (var_cooldownCollision_8c228690 < 0) {
        if (var_frameSpeed_8c22866c < 0.1388889f) {
            adjustPoints_8c02b464(1, PENALTY(-30, -20)); /* -> INSTR_COLLISION_CAR_MEDIUM */
        } else if (var_frameSpeed_8c22866c < 0.2777778f) {
            adjustPoints_8c02b464(2, PENALTY(-60, -25)); /* -> INSTR_COLLISION_CAR_FATAL */
        } else {
            adjustPoints_8c02b464(0, PENALTY(-200, -30)); /* -> INSTR_COLLISION_CAR_MINOR */
        }
        armCooldowns_8c02b578(1);
    }
}

STATIC void handleBump_8c02b6d4(void) {
    float dx, dz, dist;

    if (
#ifdef NAOMI_COOL_DOWN_BUMPS
        var_cooldownCollision_8c228690 < 0 &&
#endif
        CollisionQueueTest_8c02e4ac() != NULL) {
        adjustPoints_8c02b464(0x1f, PENALTY(-200, -30)); /* -> INSTR_NEAR_MISS_PEDESTRIAN */
#ifdef NAOMI_COOL_DOWN_BUMPS
        armCooldowns_8c02b578(1);
#else
        var_cooldownCollision_8c228690 = 0x7fff;
#endif
        return;
    }

    if (var_playerBus_8c1bbd9c->driveState_0x2b4 != 1) {
        return;
    }

    var_hitCandidate_8c228664 = BusCollisionFindHit_8c02e2dc();
    if (var_hitCandidate_8c228664 == NULL) {
        return;
    }

    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x13, 0);

    var_hitVehicle_8c228668 = var_hitCandidate_8c228664;
    var_bumpSpeed_8c228670 = var_hitVehicle_8c228668->base.speed_0x27c;
    dx = var_hitVehicle_8c228668->base.posX_0x0f4 - var_playerBus_8c1bbd9c->posX_0x0f4;
    dz = var_hitVehicle_8c228668->base.posZ_0x0fc - var_playerBus_8c1bbd9c->posZ_0x0fc;
    dist = njSqrt(dx * dx + dz * dz);

    if (var_hitCandidate_8c228664->isParked_0x2e4 == 0) {
        var_hitVehicle_8c228668->base.driveState_0x2b4 = 1;
        var_hitVehicle_8c228668->base.speed_0x27c = var_frameSpeed_8c22866c + 0.3f;
        var_hitVehicle_8c228668->base.dirX_0x29c = dx / dist;
        var_hitVehicle_8c228668->base.dirZ_0x2a0 = dz / dist;
        var_hitVehicle_8c228668->base.ground0_0x190.count_0x0c = 0;
        var_hitVehicle_8c228668->base.ground1_0x1a0.count_0x0c = 0;
        var_hitVehicle_8c228668->base.ground2_0x1b0.count_0x0c = 0;
    } else {
        var_hitVehicle_8c228668->base.driveState_0x2b4 = 1;
        var_hitVehicle_8c228668->base.speed_0x27c = var_frameSpeed_8c22866c + 0.3f;
        var_hitVehicle_8c228668->base.dirX_0x29c = dx / dist;
        var_hitVehicle_8c228668->base.dirZ_0x2a0 = dz / dist;
    }

    knockBackPlayer_8c02b5d0();
}

STATIC void gradeWallHit_8c02b7ea(void) {
    int flags;

    if ((flags = var_wallHitBits_8c228660 & 6) != 0) {
        switch (flags) {
        case 2:
            adjustPoints_8c02b464(3, PENALTY(-30, -20)); /* -> INSTR_COLLISION_WALL_MINOR */
            break;
        case 4:
            adjustPoints_8c02b464(4, PENALTY(-60, -25)); /* -> INSTR_COLLISION_WALL_MEDIUM */
            break;
        case 6:
            adjustPoints_8c02b464(5, PENALTY(-200, -30)); /* -> INSTR_COLLISION_WALL_SEVERE */
            break;
        }
        armCooldowns_8c02b578(1);
    }
}

STATIC void gradeOffCourseSevere_8c02b864(void) {
    if (var_offCourseBits_8c228680 == ATTR_BUS_OFF_COURSE_SEVERE) {
        adjustPoints_8c02b464(8, PENALTY(-200, -30)); /* -> INSTR_OFF_COURSE_MEDIUM */
        armCooldowns_8c02b578(2);
#ifdef NAOMI_ADD_RELINE_BUS
        var_runState_8c2285c4.runPhase_0x00 = 6;
        if (var_hudState_8c22643c.relinePoint_0x3c == 99) {
            adjustPoints_8c02b464(8, -30); /* -> INSTR_OFF_COURSE_MEDIUM */
            IoSubtractTally_8c0246ea(-30);
            if (var_runState_8c2285c4.driverPoints_0x0c < 0) {
                var_runState_8c2285c4.driverPoints_0x0c = 0;
            }
            armCooldowns_8c02b578(2);
            var_cooldownCollision_8c228690 = 0x7fff;
        }
#else
        var_cooldownCollision_8c228690 = 0x7fff;
#endif
    }
}

STATIC void gradeOffCourse_8c02b886(void) {
    if (var_offCourseBits_8c228680 != 0) {
        if (var_headingVsRoad_8c22868c != 2) {
            if (var_offCourseBits_8c228680 == ATTR_BUS_OFF_COURSE_MEDIUM) {
                adjustPoints_8c02b464(7, PENALTY(-40, -20)); /* -> INSTR_OFF_COURSE_MEDIUM */
            } else {
                adjustPoints_8c02b464(6, PENALTY(-15, -10)); /* -> INSTR_OFF_COURSE_MINOR */
            }
            armCooldowns_8c02b578(2);
        }
    }
}

/* Wrong way, running a red, and stopping past the line. */
STATIC void gradeSignals_8c02b8b8(void) {
    int signalId;

    if (var_driveMode_8c1bb8c8 == 0 && var_offCourseBits_8c228680 == 0 && var_headingVsRoad_8c22868c == 2) {
        adjustPoints_8c02b464(0x16, PENALTY(-50, -30)); /* -> INSTR_WRONG_WAY */
        armCooldowns_8c02b578(3);
    }

    if ((signalId = var_busState_8c1bb9d0.junctionARoadFlags_0x34c & ATTR_BUS_SIGNAL_MASK) != 0) {
        var_runState_8c2285c4.lastSignalId_0x3c = var_runState_8c2285c4.signalId_0x38 = (Sint16)signalId;
        if (var_runState_8c2285c4.stopLineGraded_0x34 == 0) {
            if (var_frameSpeed_8c22866c == 0.0f && SignalGetFrame_8c028900(var_runState_8c2285c4.signalId_0x38) == 0) {
                adjustPoints_8c02b464(0x11, PENALTY(-5, -10)); /* -> INSTR_BAD_STOP_LINE */
                var_runState_8c2285c4.stopLineGraded_0x34 = 1;
            }
        }
    } else {
        if (var_runState_8c2285c4.signalId_0x38 != 0) {
            if ((var_busState_8c1bb9d0.junctionARoadFlags2_0x358 & ATTR_BUS_LANE_COUNT_MASK) == 0) {
                if (SignalGetFrame_8c028900(var_runState_8c2285c4.signalId_0x38 & 0xffff) == 0) {
                    adjustPoints_8c02b464(0x10, PENALTY(-70, -30)); /* -> INSTR_SIGNAL_VIOLATION */
                }
                armCooldowns_8c02b578(3);
            }
        }
        var_runState_8c2285c4.stopLineGraded_0x34 = 0;
        var_runState_8c2285c4.signalId_0x38 = 0;
    }
}

/* Wrong lane, an illegal lane change, and straddling lanes. The straddle
 * threshold depends on the road's turn lane. */
STATIC void gradeLaneUse_8c02b986(void) {
    int n; /* straddle side (1 or 2; Rev A 0x40000000 or 0x80000000), then the frame limit */

    if (var_headingVsRoad_8c22868c != 0 && var_offCourseBits_8c228680 != 0) {
        if (var_runState_8c2285c4.wrongLaneCount_0x2c == 0) {
            adjustPoints_8c02b464(0xb, -10); /* -> INSTR_WRONG_LANE */
        } else {
            adjustPoints_8c02b464(0xc, PENALTY(-50, -20)); /* -> INSTR_WRONG_LANE */
        }
        var_runState_8c2285c4.wrongLaneCount_0x2c++;
        armCooldowns_8c02b578(4);
    } else {
        var_runState_8c2285c4.wrongLaneCount_0x2c = 0;
    }

    if (var_runState_8c2285c4.lane_0x6c != var_prevLane_8c228684 && (var_busState_8c1bb9d0.junctionARoadFlags_0x34c & ATTR_BUS_NO_LANE_CHANGE) != 0
        && (var_busState_8c1bb9d0.junctionBRoadFlags_0x368 & ATTR_BUS_NO_LANE_CHANGE) != 0 && (var_runState_8c2285c4.prevJunctionARoadFlags_0x74 & ATTR_BUS_NO_LANE_CHANGE) != 0
        && (var_runState_8c2285c4.prevJunctionBRoadFlags_0x78 & ATTR_BUS_NO_LANE_CHANGE) != 0) {
        adjustPoints_8c02b464(0x12, -10); /* -> INSTR_ILLEGAL_LANE_CHANGE */
        armCooldowns_8c02b578(4);
    } else if (var_driveMode_8c1bb8c8 == 0) {
#ifdef REV_A_REVISE_LANE_STRADDLE_RULE
        if ((var_busState_8c1bb9d0.junctionARoadFlags2_0x358 & ATTR_BUS_LANE_COUNT_MASK) != 0
            && (var_busState_8c1bb9d0.junctionBRoadFlags2_0x374 & ATTR_BUS_LANE_COUNT_MASK) != 0
            && (var_busState_8c1bb9d0.junctionCRoadFlags2_0x390 & ATTR_BUS_LANE_COUNT_MASK) != 0
            && (var_busState_8c1bb9d0.junctionARoadFlags_0x34c & ATTR_BUS_NO_LANE_CHANGE) == 0
            && (var_busState_8c1bb9d0.junctionBRoadFlags_0x368 & ATTR_BUS_NO_LANE_CHANGE) == 0) {
            if (var_laneA_8c228674 == var_laneB_8c228678) {
                if (var_laneA_8c228674 < var_laneC_8c22867c) {
                    n = 0x40000000;
                } else if (var_laneA_8c228674 > var_laneC_8c22867c) {
                    n = 0x80000000;
                } else {
                    n = 0;
                }
            } else if ((int)(var_prevLane_8c228684 & ATTR_BUS_LANE_MASK) > (int)(var_laneA_8c228674 & ATTR_BUS_LANE_MASK)) {
                n = 0x40000000;
            } else {
                n = 0x80000000;
            }
            if (n != 0) {
                if (var_runState_8c2285c4.straddleCount_0x48 == 0) {
                    if ((n == 0x40000000 && var_busState_8c1bb9d0.base.signalSide_0x25c == 1)
                        || (n == 0x80000000 && var_busState_8c1bb9d0.base.signalSide_0x25c == 2)) {
                        n = 270;
                    } else {
                        n = 180;
                    }
                } else {
                    n = 120;
                }
                if (var_runState_8c2285c4.straddleFrames_0x44 > n) {
                    var_runState_8c2285c4.straddleFrames_0x44 = 0;
                    if (var_runState_8c2285c4.straddleCount_0x48 == 0) {
                        adjustPoints_8c02b464(0xd, -10); /* -> INSTR_LANE_STRADDLE */
                    } else {
                        adjustPoints_8c02b464(0xe, PENALTY(-20, -10)); /* -> INSTR_LANE_STRADDLE */
                    }
                    var_runState_8c2285c4.straddleCount_0x48++;
                }
                if (var_frameSpeed_8c22866c != 0.0f) {
                    var_runState_8c2285c4.straddleFrames_0x44++;
                }
            } else {
                var_runState_8c2285c4.straddleFrames_0x44 = 0;
                var_runState_8c2285c4.straddleCount_0x48 = 0;
            }
        } else {
            var_runState_8c2285c4.straddleFrames_0x44 = 0;
            var_runState_8c2285c4.straddleCount_0x48 = 0;
        }
    }
#else
        if ((var_laneA_8c228674 != var_laneC_8c22867c && (n = (var_laneA_8c228674 < var_laneC_8c22867c) + 1))
            || (var_laneB_8c228678 != var_laneC_8c22867c && (n = (var_laneB_8c228678 < var_laneC_8c22867c) + 1))) {
            if (var_runState_8c2285c4.straddleCount_0x48 == 0) {
                if ((n == 2 && (var_busState_8c1bb9d0.junctionARoadFlags_0x34c & ATTR_BUS_TURN_MASK) == ATTR_BUS_TURN_LEFT)
                    || (n == 1 && (var_busState_8c1bb9d0.junctionARoadFlags_0x34c & ATTR_BUS_TURN_MASK) == ATTR_BUS_TURN_RIGHT)) {
                    n = 0xd2;
                } else {
                    n = 0x3c;
                }
            } else {
                n = 0x78;
            }
            if (var_runState_8c2285c4.straddleFrames_0x44 > n) {
                var_runState_8c2285c4.straddleFrames_0x44 = 0;
                if (var_runState_8c2285c4.straddleCount_0x48 == 0) {
                    adjustPoints_8c02b464(0xd, -10); /* -> INSTR_LANE_STRADDLE */
                } else {
                    adjustPoints_8c02b464(0xe, PENALTY(-20, -10)); /* -> INSTR_LANE_STRADDLE */
                }
                var_runState_8c2285c4.straddleCount_0x48++;
            }
        } else {
            var_runState_8c2285c4.straddleFrames_0x44 = 0;
            var_runState_8c2285c4.straddleCount_0x48 = 0;
        }
    }

    if (var_frameSpeed_8c22866c != 0.0f) {
        var_runState_8c2285c4.straddleFrames_0x44++;
    }
#endif
}

/* Blocking an intersection, speeding, and changing lanes or turning at a
 * junction without the matching signal. */
STATIC void gradeIntersection_8c02bb1c(void) {
    int laneDelta;
    int prevLaneCount;
    Vehicle *player;
    float speedLimit;

#ifndef NAOMI_DROP_BLOCKING_PENALTIES
    if ((var_busState_8c1bb9d0.junctionARoadFlags2_0x358 & ATTR_BUS_LANE_COUNT_MASK) == 0
        && (var_busState_8c1bb9d0.markCueByte_0x3b4 & ATTR_MARK_SIGNAL_MASK) != 0) {
        if (SignalGetFrame_8c028900(var_runState_8c2285c4.lastSignalId_0x3c & 0xffff) == 0) {
            if (var_frameSpeed_8c22866c == 0.0f) {
                adjustPoints_8c02b464(0x13, -80); /* -> INSTR_BLOCK_INTERSECTION */
                armCooldowns_8c02b578(5);
            }
        }
    }
#endif

    speedLimit = (float)(((var_busState_8c1bb9d0.junctionARoadFlags_0x34c & ATTR_BUS_SPEED_LIMIT_MASK) >> ATTR_BUS_SPEED_LIMIT_SHIFT) * 10) * 1000.0f / 108000.0f;
    if (var_frameSpeed_8c22866c > speedLimit + 0.055555556f) {
        if (--var_runState_8c2285c4.speedingCountdown_0x30 < 0) {
            var_runState_8c2285c4.speedingCountdown_0x30 = 0x78;
            if (var_frameSpeed_8c22866c < speedLimit + 0.18518518f) {
                adjustPoints_8c02b464(9, -10); /* -> INSTR_SPEEDING_MINOR */
            } else {
                adjustPoints_8c02b464(10, -30); /* -> INSTR_SPEEDING_MAJOR */
            }
        }
    } else {
        var_runState_8c2285c4.speedingCountdown_0x30 = 0;
    }

    if (var_driveMode_8c1bb8c8 == 0) {
        laneDelta = (var_runState_8c2285c4.lane_0x6c & ~1) - (var_prevLane_8c228684 & ~1);
        player = var_playerBus_8c1bbd9c;
        prevLaneCount = var_prevLaneFlags_8c228688 & ATTR_BUS_LANE_COUNT_MASK;
        if (laneDelta < 0) {
            if (player->signalSide_0x25c != 1 && prevLaneCount != 0
                && (var_runState_8c2285c4.laneFlags_0x70 & ATTR_BUS_LANE_COUNT_MASK) != 0) {
                adjustPoints_8c02b464(0xf, PENALTY(-8, -10)); /* -> INSTR_NO_SIGNAL */
            }
        } else if (laneDelta > 0) {
            if (player->signalSide_0x25c != 2 && prevLaneCount != 0
                && (var_runState_8c2285c4.laneFlags_0x70 & ATTR_BUS_LANE_COUNT_MASK) != 0) {
                adjustPoints_8c02b464(0xf, PENALTY(-8, -10)); /* -> INSTR_NO_SIGNAL */
            }
        }
    }

    switch (var_runState_8c2285c4.junctionLatch_0x50) {
    case 0:
        if (var_busState_8c1bb9d0.junctionARoadFlags2_0x358 & ATTR_BUS_LANE_COUNT_MASK) {
            var_runState_8c2285c4.junctionLatch_0x50 = 1;
        }
        break;
    case 1:
        if (!(var_busState_8c1bb9d0.junctionARoadFlags2_0x358 & ATTR_BUS_LANE_COUNT_MASK)) {
            switch (var_busState_8c1bb9d0.junctionARoadFlags_0x34c & ATTR_BUS_TURN_MASK) {
            case ATTR_BUS_TURN_LEFT:
                if (var_busState_8c1bb9d0.base.signalSide_0x25c != 1) {
                    adjustPoints_8c02b464(0xf, PENALTY(-8, -10)); /* -> INSTR_NO_SIGNAL */
                }
                break;
            case ATTR_BUS_TURN_RIGHT:
                if (var_busState_8c1bb9d0.base.signalSide_0x25c != 2) {
                    adjustPoints_8c02b464(0xf, PENALTY(-8, -10)); /* -> INSTR_NO_SIGNAL */
                }
                break;
            }
            var_runState_8c2285c4.junctionLatch_0x50 = 0;
        }
        break;
    }
}

/* The checks outside the cooldown chain. Also cancels the turn signal once
 * a lane change or turn lane is done, and advances the run clock. */
STATIC void gradeFrame_8c02bcd8(void) {
    int laneDelta;
    unsigned int turn;
    unsigned int crossingZone;
#ifdef NAOMI_DRAIN_LATE_POINTS
    Sint16 drain = IoGetLateDrain_8c0249ac();
#endif

    laneDelta = (var_runState_8c2285c4.lane_0x6c & ~1) - (var_prevLane_8c228684 & ~1);
    if (laneDelta < 0) {
        if (var_playerBus_8c1bbd9c->signalSide_0x25c == 1) {
            var_playerBus_8c1bbd9c->signalSide_0x25c = 0;
            var_playerBus_8c1bbd9c->mirror_0x268 = 0;
        }
    } else if (laneDelta > 0) {
        if (var_playerBus_8c1bbd9c->signalSide_0x25c == 2) {
            var_playerBus_8c1bbd9c->signalSide_0x25c = 0;
            var_playerBus_8c1bbd9c->mirror_0x268 = 0;
        }
    }

    turn = var_busState_8c1bb9d0.junctionARoadFlags_0x34c & ATTR_BUS_TURN_MASK;
    if (var_runState_8c2285c4.turnLaneLatch_0x4c != 0) {
        if (turn == 0) {
            var_busState_8c1bb9d0.base.signalSide_0x25c = 0;
            var_busState_8c1bb9d0.base.mirror_0x268 = 0;
            var_runState_8c2285c4.turnLaneLatch_0x4c = 0;
        }
    } else if (turn != 0) {
        var_runState_8c2285c4.turnLaneLatch_0x4c = 1;
    }

    /* junctionA is sampled beside the bus's position (its front), junctionC
     * 4.9m behind it. */
    crossingZone = var_busState_8c1bb9d0.junctionARoadFlags_0x34c & ATTR_BUS_CROSSING_MASK;
    switch (var_runState_8c2285c4.crossingState_0x64) {
    case CROSSING_IDLE:
        if (crossingZone != ATTR_BUS_CROSSING_APPROACH) {
            break;
        } else {
            var_runState_8c2285c4.crossingState_0x64 = CROSSING_ARMED;
        }
        /* fall through */
    case CROSSING_ARMED:
        if (crossingZone == ATTR_BUS_CROSSING_APPROACH) {
            if (var_frameSpeed_8c22866c == 0.0f) {
                var_runState_8c2285c4.crossingState_0x64 = CROSSING_STOPPED;
            }
        } else {
            adjustPoints_8c02b464(0x14, -30); /* -> INSTR_BLANK; banner: no stop before crossing */
            var_runState_8c2285c4.crossingState_0x64 = CROSSING_IDLE;
        }
        break;
    case CROSSING_STOPPED:
        if (crossingZone != ATTR_BUS_CROSSING_APPROACH) {
            var_runState_8c2285c4.crossingState_0x64 = CROSSING_IDLE;
        }
        break;
    }

    /* Starts at 0, so the first stationary frame on the tracks is already
     * penalised; 0x78 frames between repeats. */
    if (var_frameSpeed_8c22866c == 0.0f
        && ((var_busState_8c1bb9d0.junctionARoadFlags_0x34c & ATTR_BUS_CROSSING_MASK) == ATTR_BUS_CROSSING_TRACKS
            || (var_busState_8c1bb9d0.junctionCRoadFlags_0x384 & ATTR_BUS_CROSSING_MASK) == ATTR_BUS_CROSSING_TRACKS)) {
        if (--var_runState_8c2285c4.crossingStopTimer_0x68 < 0) {
            var_runState_8c2285c4.crossingStopTimer_0x68 = 0x78;
            adjustPoints_8c02b464(0x15, -50); /* -> INSTR_BLANK; banner: stopped in crossing */
        }
    } else {
        var_runState_8c2285c4.crossingStopTimer_0x68 = 0;
    }

    switch (var_runState_8c2285c4.fullThrottleLatch_0x84) {
    case 0:
        if (var_runState_8c2285c4.firstUpshift_0x88 != 0) {
            if (FULL_THROTTLE()) {
                var_runState_8c2285c4.fullThrottleLatch_0x84 = 1;
                var_runState_8c2285c4.fullThrottleFrames_0x8c = 0;
            }
            var_runState_8c2285c4.firstUpshift_0x88 = 0;
        }
        break;
    case 1:
        if (FULL_THROTTLE()) {
            if (++var_runState_8c2285c4.fullThrottleFrames_0x8c >= 0xf) {
                var_runState_8c2285c4.fullThrottleLatch_0x84 = 0;
                adjustPoints_8c02b464(0x17, PENALTY(-5, -10)); /* -> INSTR_RAPID_ACCEL */
            }
        } else {
            var_runState_8c2285c4.fullThrottleLatch_0x84 = 0;
        }
        break;
    }

    if (var_runState_8c2285c4.hardBrakeCooldown_0x94 != 0) {
        var_runState_8c2285c4.hardBrakeCooldown_0x94--;
    }
    if (var_runState_8c2285c4.brakeAverage_0x90 > 0.01f && var_runState_8c2285c4.hardBrakeCooldown_0x94 == 0) {
        adjustPoints_8c02b464(0x18, PENALTY(-5, -10)); /* -> INSTR_HARD_BRAKE */
        var_runState_8c2285c4.brakeAverage_0x90 = 0.0f;
        var_runState_8c2285c4.hardBrakeCooldown_0x94 = 0x3c;
#ifdef NAOMI_ADD_CABINET_VIB_PLAYER
        IoVibStart_8c0242f4(2);
#else
        VibStart_8c010f7a(3);
#endif
    }

    if (var_driveMode_8c1bb8c8 == 0) {
        if (var_busState_8c1bb9d0.base.driveState_0x2b4 == 1) {
            float t = var_busState_8c1bb9d0.base.speed_0x27c * (float)var_busState_8c1bb9d0.base.steering_0x258;
            if (t < -2000.0f || t > 2000.0f) {
                if (--var_runState_8c2285c4.swerveCountdown_0x98 < 0) {
                    adjustPoints_8c02b464(0x19, PENALTY(-5, -10)); /* -> INSTR_SWERVING */
                    var_runState_8c2285c4.swerveCountdown_0x98 = 0x3c;
                }
            } else {
                var_runState_8c2285c4.swerveCountdown_0x98 = 0;
            }
        }
    }

    if (var_runState_8c2285c4.heldSignalSide_0x54 != var_busState_8c1bb9d0.base.signalSide_0x25c) {
        var_runState_8c2285c4.heldSignalSide_0x54 = var_busState_8c1bb9d0.base.signalSide_0x25c;
        var_runState_8c2285c4.signalHeldFrames_0x58 = 0;
    } else {
        var_runState_8c2285c4.signalHeldFrames_0x58++;
    }

#ifdef NAOMI_DROP_BLOCKING_PENALTIES
    var_runState_8c2285c4.hasMoved_0x5c = 1;
#else
    if (var_runState_8c2285c4.hasMoved_0x5c == 0) {
        if (var_frameSpeed_8c22866c != 0.0f) {
            var_runState_8c2285c4.hasMoved_0x5c = 1;
        } else if (++var_runState_8c2285c4.startIdleFrames_0x60 > 0x708) {
            adjustPoints_8c02b464(0x13, -80); /* -> INSTR_BLOCK_INTERSECTION */
            var_runState_8c2285c4.startIdleFrames_0x60 = 0;
        }
    }
#endif

    StopUpdateArrival_8c02ce48();

    if (
#ifndef NAOMI_ENFORCE_ANNOUNCE_RULE_ALWAYS
        (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE || (var_practiceRules_8c226410 & 1) == 1) &&
#endif
        var_runState_8c2285c4.stopPhase_0x20 != 0
        && var_driveCueState_8c2264b8.announceRequested_0x0c == 0) {
        adjustPoints_8c02b464(0x20, PENALTY(-5, -10)); /* -> INSTR_ANNOUNCEMENT */
        var_driveCueState_8c2264b8.announceRequested_0x0c = 1;
    } else if (var_runState_8c2285c4.instructionBonusPending_0x7c != 0) {
#ifdef NAOMI_READ_SEGMENT_REFUND_SETTING
        adjustPoints_8c02b464(0x1e, IoGetSegmentRefund_8c0249b8()); /* -> INSTR_BLANK */
#else
        adjustPoints_8c02b464(0x1e, 20); /* -> INSTR_BLANK */
#endif
        var_runState_8c2285c4.instructionBonusPending_0x7c = 0;
    }

    if (var_busState_8c1bb9d0.doorState_0x3c0 == 2 && var_busState_8c1bb9d0.base.speed_0x27c != 0.0f) {
        adjustPoints_8c02b464(0x21, PENALTY(-15, -20)); /* -> INSTR_DOOR_OPERATION */
        var_busState_8c1bb9d0.doorRequest_0x3c4 = 1;
    }

    if (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE || (var_practiceRules_8c226410 & 2) == 2) {
        var_runState_8c2285c4.runClock_0x18++;
#ifdef NAOMI_DRAIN_LATE_POINTS
        if (var_runState_8c2285c4.runClock_0x18 > var_runState_8c2285c4.scheduleTime_0x14) {
            if (var_runState_8c2285c4.runClock_0x18 % 30 == 0) {
                setLateBlink_8c042cf4();
                adjustPoints_8c02b464(-1, -drain);
                IoSubtractTally_8c0246ea(-drain);
            }
        } else {
            clearLateBlink_8c042d02();
        }
#else
        if (var_hudState_8c22643c.driveMarkIcon_0x14 != -1
            && var_runState_8c2285c4.runClock_0x18 > var_runState_8c2285c4.scheduleTime_0x14) {
            if (var_runState_8c2285c4.runClock_0x18 % 30 == 0) {
                adjustPoints_8c02b464(-1, -1);
            }
        }
#endif
    } else {
        var_runState_8c2285c4.runClock_0x18--;
        if (var_runState_8c2285c4.runClock_0x18 < 0) {
            var_runState_8c2285c4.runClock_0x18 = 0;
            adjustPoints_8c02b464(0x1d, -200); /* -> INSTR_TIME_MANAGEMENT */
        }
    }
}

/* Grades each frame of run phase 2 and the stop arrival in phase 3; both
 * end in phase 4 with a fade-complete callback picked. Ticks the banners in
 * every phase. */
#if defined(NAOMI_ADD_ARCADE_RUN_END_SCREEN) || defined(NAOMI_ADD_RELINE_BUS)
STATIC void runPhaseTask_8c02c072(Task *task) {
#else
STATIC void runPhaseTask_8c02c072() {
#endif
    int i;
    int flags;
    int offCourseA;
    int offCourseB;

    switch (var_runState_8c2285c4.runPhase_0x00) {
    case 0:
        break;
    case 2:
        var_frameSpeed_8c22866c = var_busState_8c1bb9d0.base.speed_0x27c;
        offCourseA = var_busState_8c1bb9d0.junctionARoadFlags_0x34c & ATTR_BUS_OFF_COURSE_MASK;
        offCourseB = var_busState_8c1bb9d0.junctionBRoadFlags_0x368 & ATTR_BUS_OFF_COURSE_MASK;
        var_offCourseBits_8c228680 = (offCourseA > offCourseB) ? offCourseA : offCourseB;

        if ((var_busState_8c1bb9d0.junctionBAttr1_0x36c & ATTR_BUS_NO_HEADING) == 0) {
            int roadAng = (var_busState_8c1bb9d0.junctionBAttr1_0x36c & ATTR_BUS_HEADING_MASK) * 0x1000;
            int ang = var_busState_8c1bb9d0.base.heading_0x250 - roadAng;
            if (var_busState_8c1bb9d0.base.heading_0x250 < 0) {
                ang += 0x10000;
            }
            if ((ang > 0x4000 && ang < 0xc000) || (ang < -0x4000 && ang > -0xc000)) {
                var_headingVsRoad_8c22868c = 2;
            } else {
                var_headingVsRoad_8c22868c = 1;
            }
        } else {
            var_headingVsRoad_8c22868c = 0;
        }

        var_prevLane_8c228684 = var_runState_8c2285c4.lane_0x6c;
        var_prevLaneFlags_8c228688 = var_runState_8c2285c4.laneFlags_0x70;
        var_laneA_8c228674 = var_busState_8c1bb9d0.junctionARoadFlags2_0x358 & (ATTR_BUS_LANE_MASK | 1);
        var_laneB_8c228678 = var_busState_8c1bb9d0.junctionBRoadFlags2_0x374 & (ATTR_BUS_LANE_MASK | 1);
        var_laneC_8c22867c = var_busState_8c1bb9d0.junctionCRoadFlags2_0x390 & (ATTR_BUS_LANE_MASK | 1);
        if (var_laneA_8c228674 == var_laneB_8c228678) {
            var_runState_8c2285c4.lane_0x6c = var_laneA_8c228674;
            var_runState_8c2285c4.laneFlags_0x70 = var_busState_8c1bb9d0.junctionARoadFlags2_0x358 & ATTR_BUS_LANE_COUNT_MASK;
#ifdef NAOMI_ADD_ARCADE_RUN_END_SCREEN
            /* Placeholder for an unknown NAOMI reference to laneB (docs/naomi_decisions.md). */
            if (0) {
                var_laneB_8c228678 = i;
            }
#endif
        }

        handleBump_8c02b6d4();

        if ((flags = var_wallHitBits_8c228660 & 6) != 0) {
            switch (flags) {
#ifdef NAOMI_ADD_CABINET_VIB_PLAYER
            case 2:
                IoVibStart_8c0242f4(3);
                break;
            case 4:
                IoVibStart_8c0242f4(4);
                break;
            case 6:
                IoVibStart_8c0242f4(5);
                break;
#else
            case 2:
                VibStart_8c010f7a(4);
                break;
            case 4:
                VibStart_8c010f7a(5);
                break;
            case 6:
                VibStart_8c010f7a(6);
                break;
#endif
            }
        }

        /* A priority chain: an offense's cooldown silences every lesser
         * category too. */
        gradeOffCourseSevere_8c02b864();
        if (--var_cooldownCollision_8c228690 < 0) {
            gradeWallHit_8c02b7ea();
            if (--var_cooldownOffCourse_8c228694 < 0) {
                gradeOffCourse_8c02b886();
                if (--var_cooldownSignal_8c228698 < 0) {
                    gradeSignals_8c02b8b8();
                    if (--var_cooldownLane_8c22869c < 0) {
                        gradeLaneUse_8c02b986();
                        if (--var_cooldownIntersection_8c2286a0 < 0) {
                            gradeIntersection_8c02bb1c();
                        }
                    }
                }
            }
        }

        gradeFrame_8c02bcd8();
        var_runState_8c2285c4.prevJunctionARoadFlags_0x74 = var_busState_8c1bb9d0.junctionARoadFlags_0x34c;
        var_runState_8c2285c4.prevJunctionBRoadFlags_0x78 = var_busState_8c1bb9d0.junctionBRoadFlags_0x368;

        if (var_runState_8c2285c4.driverPoints_0x0c == 0) {
            var_busState_8c1bb9d0.base.driveState_0x2b4 = 4;
            var_runState_8c2285c4.runPhase_0x00 = 4;
            var_runState_8c2285c4.driveEndHold_0x08 = 0x1e;
            var_messageBoxActive_8c22847c = 1;
#ifdef NAOMI_ADD_ARCADE_RUN_END_SCREEN
            var_fadeCompleteCallback_8c22656c = FADE_NO_CALLBACK;
#else
            if (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE) {
                var_fadeCompleteCallback_8c22656c = onFadeRunFailed_8c02c76a;
            } else {
                var_fadeCompleteCallback_8c22656c = GradeOnFadePracticeEnd_8c02c784;
            }
#endif

            SND_FADE_OUT_ADX();
        }
        break;
    case 3:
        switch (var_runState_8c2285c4.stopArrivalGrade_0x24) {
        case 0:
            if (var_driveMode_8c1bb8c8 == 0) {
                int diff = var_nextStopHeading_8c228714 - var_busState_8c1bb9d0.base.heading_0x250;
                if ((diff < -0x71c && diff > -0xf8e3) || (diff > 0x71c && diff < 0xf8e3)) {
                    adjustPoints_8c02b464(0x1b, PENALTY(-3, -10)); /* -> INSTR_BAD_STOP_POSITION_1 */
                }
            }
            if (var_busState_8c1bb9d0.base.signalSide_0x25c != 1 || var_runState_8c2285c4.signalHeldFrames_0x58 < 0x3c) {
                adjustPoints_8c02b464(0xf, PENALTY(-8, -10)); /* -> INSTR_NO_SIGNAL */
            }
            break;
        case 1:
            adjustPoints_8c02b464(0x1c, -10); /* -> INSTR_BAD_STOP_POSITION_1 */
            break;
        case 2:
            adjustPoints_8c02b464(0x1a, -20); /* -> INSTR_MISSED_STOP */
        }

        var_runState_8c2285c4.runPhase_0x00 = 4;
        var_runState_8c2285c4.driveEndHold_0x08 = 0x1e;
        var_messageBoxActive_8c22847c = 1;
#ifdef NAOMI_ADD_ARCADE_RUN_END_SCREEN
        /* Case 2's block: NAOMI repeats its stores. The second runPhase store
         * is folded away but needed for the register choice. */
        if (var_runState_8c2285c4.driverPoints_0x0c == 0) {
            var_busState_8c1bb9d0.base.driveState_0x2b4 = 4;
            var_runState_8c2285c4.runPhase_0x00 = 4;
            var_runState_8c2285c4.runPhase_0x00 = 4;
            var_runState_8c2285c4.driveEndHold_0x08 = 0x1e;
            var_messageBoxActive_8c22847c = 1;
        } else {
            var_fadeCompleteCallback_8c22656c = onFadeStopEnded_8c02c624;
        }
#else
        if (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE) {
            if (var_runState_8c2285c4.driverPoints_0x0c == 0) {
                var_fadeCompleteCallback_8c22656c = onFadeRunFailed_8c02c76a;
            } else {
                var_fadeCompleteCallback_8c22656c = onFadeStopEnded_8c02c624;
            }
        } else {
            var_fadeCompleteCallback_8c22656c = GradeOnFadePracticeEnd_8c02c784;
        }
#endif

        if (var_runState_8c2285c4.driverPoints_0x0c > 0 && GradeRunComplete_8c02c586() != 0) {
            var_runState_8c2285c4.runPassed_0x04 = 1;
        }

        SND_FADE_OUT_ADX();
        break;
    case 4:
        if (--var_runState_8c2285c4.driveEndHold_0x08 < 0 && init_adxPlaying_8c03bd80 == 0) {
            sdMidiStopAll();
#ifdef NAOMI_DROP_PAD_VIB_PORT
            /* NAOMI's compare is left without a branch and the stop is
             * unconditional. (An if/else with the same call in both arms
             * compiles to the same code, but its tail merge moves
             * runState's load out of the loop's registers.) */
            if (var_vibport_8c1ba354 != -1) {
            }
            pdVibMxStop(var_vibport_8c1ba354);
#else
            if (var_vibport_8c1ba354 != -1) {
                pdVibMxStop(var_vibport_8c1ba354);
            }
#endif
            var_runState_8c2285c4.runPhase_0x00 = 5;
            var_fadeRequest_8c226564 = FADE_REQUEST_OUT;
#ifdef NAOMI_ADD_ARCADE_RUN_END_SCREEN
            TaskUninstall_8c014b66(task);
#endif
            BusCameraSaveState_8c024b4c();
#ifdef NAOMI_ADD_ARCADE_RUN_END_SCREEN
            if (var_fadeCompleteCallback_8c22656c == FADE_NO_CALLBACK) {
                ResultsShowRunEndScreen_8c034580(0);
            }
#endif
        } else {
            SndUpdateAdxVolFade_8c010a40();
        }
        break;
    case 5:
        break;
#ifdef NAOMI_ADD_RELINE_BUS
    case 6:
        var_busState_8c1bb9d0.base.driveState_0x2b4 = 4;
        var_runState_8c2285c4.runPhase_0x00 = 7;
        var_runState_8c2285c4.driveEndHold_0x08 = 0x1e;
        SND_FADE_OUT_ADX();
        break;
    case 7:
        if (--var_runState_8c2285c4.driveEndHold_0x08 < 0 && init_adxPlaying_8c03bd80 == 0) {
            sdMidiStopAll();
            if (var_vibport_8c1ba354 != -1) {
            }
            pdVibMxStop(var_vibport_8c1ba354);
            var_runState_8c2285c4.runPhase_0x00 = 5;
            var_fadeRequest_8c226564 = FADE_REQUEST_OUT;
            TaskUninstall_8c014b66(task);
            var_relining_8c1d8d1c = 1;
            var_fadeCompleteCallback_8c22656c = onFadeReline_8c044114;
            return;
        } else {
            SndUpdateAdxVolFade_8c010a40();
        }
        break;
#endif
    }

    for (i = 0; i < 4; i++) {
        if (var_driveMsgQueue_8c228564[i].holdFrames != 0) {
            if (var_driveMsgQueue_8c228564[i].revealed < var_driveMsgQueue_8c228564[i].count) {
                var_driveMsgQueue_8c228564[i].revealed = ++var_driveMsgQueue_8c228564[i].revealCounter >> 1;
            } else {
                var_driveMsgQueue_8c228564[i].holdFrames--;
            }
        }
    }

    RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, driveMsgDraw_8c02b388, 0);
}

void GradeInstall_8c02c46a(void) {
    Task *installed_task;
    void *installed_state;
    int i;

    TaskInstall_8c014ae8(var_tasks_8c1ba5e8, (void *)runPhaseTask_8c02c072, &installed_task, &installed_state, 0);

    var_runState_8c2285c4.runPhase_0x00 = 0;
    var_runState_8c2285c4.runPassed_0x04 = 0;

    if (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE || (var_practiceRules_8c226410 & 4) == 4) {
        var_runState_8c2285c4.stopPhase_0x20 = 1;
    } else {
        var_runState_8c2285c4.stopPhase_0x20 = 4;
    }

    var_runState_8c2285c4.wrongLaneCount_0x2c = 0;
    var_runState_8c2285c4.speedingCountdown_0x30 = 0;
    var_runState_8c2285c4.stopLineGraded_0x34 = 0;
    var_runState_8c2285c4.signalId_0x38 = 0;
    var_runState_8c2285c4.field_0x40 = 0;
    var_runState_8c2285c4.straddleFrames_0x44 = 0;
    var_runState_8c2285c4.straddleCount_0x48 = 0;
    var_runState_8c2285c4.turnLaneLatch_0x4c = 0;
    var_runState_8c2285c4.junctionLatch_0x50 = 0;
    var_runState_8c2285c4.heldSignalSide_0x54 = -1;
    var_runState_8c2285c4.hasMoved_0x5c = 0;
    var_runState_8c2285c4.startIdleFrames_0x60 = 0;
    var_runState_8c2285c4.crossingState_0x64 = CROSSING_IDLE;
    var_runState_8c2285c4.crossingStopTimer_0x68 = 0;
    var_runState_8c2285c4.lane_0x6c = var_busState_8c1bb9d0.junctionARoadFlags2_0x358 & ATTR_BUS_LANE_MASK;
    var_runState_8c2285c4.laneFlags_0x70 = var_busState_8c1bb9d0.junctionARoadFlags2_0x358 & ATTR_BUS_LANE_COUNT_MASK;
    var_runState_8c2285c4.prevJunctionARoadFlags_0x74 = var_busState_8c1bb9d0.junctionARoadFlags_0x34c;
    var_runState_8c2285c4.prevJunctionBRoadFlags_0x78 = var_busState_8c1bb9d0.junctionBRoadFlags_0x368;
    var_runState_8c2285c4.instructionBonusPending_0x7c = 0;
    var_runState_8c2285c4.firstUpshift_0x88 = 0;
    var_runState_8c2285c4.brakeAverage_0x90 = 0.0f;
    var_runState_8c2285c4.hardBrakeCooldown_0x94 = 0;
    var_runState_8c2285c4.swerveCountdown_0x98 = 0;
    var_cooldownCollision_8c228690 = 0;
    var_cooldownOffCourse_8c228694 = 0;
    var_cooldownSignal_8c228698 = 0;
    var_cooldownLane_8c22869c = 0;
    var_cooldownIntersection_8c2286a0 = 0;
#ifdef NAOMI_DRAIN_LATE_POINTS
    resetLateBlink_8c042c86();
#endif

    for (i = 0; i < 4; i++) {
        var_driveMsgQueue_8c228564[i].holdFrames = 0;
    }
}

int GradeRunComplete_8c02c586(void) {
    /* Left unset for other routes and lessons, as in the original. */
    int threshold;

    if (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE) {
        switch (var_route_8c18ad1c) {
        case 1:
            threshold = 0xf;
            break;
        case 0:
        case 2:
            threshold = 0x16;
            break;
        }
    } else {
        if ((var_practiceRules_8c226410 & 4) == 4) {
            switch (var_practiceLesson_8c22640c) {
            case 7:
                threshold = 2;
                break;
            case 8:
                threshold = 1;
                break;
            case 9:
            case 10:
                threshold = 4;
                break;
            }
        } else {
            return 1;
        }
    }

    if (var_nextStopSegment_8c228710 < threshold) {
        return 0;
    }
    return 1;
}

/* Fade-complete callback for a non-practice stop reached with points left:
 * loads the next segment while a stop is owed, otherwise the run passed. */
STATIC void onFadeStopEnded_8c02c624(void) {
    if (GradeRunComplete_8c02c586() == 0) {
        PedestriansUninstallGroups_8c0297da();
        SignalFree_8c0288be();
        TaskUninstallGroup_8c014ab4(var_tasks_8c1bb448);
        TaskUninstallGroup_8c014ab4(var_tasks_8c1bac28);
        TaskUninstallGroup_8c014ab4(var_tasks_8c1ba5e8);
        TaskUninstallGroup_8c014ab4(var_tasks_8c1ba3c8);
        StopAdvance_8c02ccc6();
        RouteInstallSegmentReload_8c01468e();
    } else {
        var_runReportPending_8c1bb8b8 = 1;
        var_runWasPractice_8c1bb8bc = 0;
        ReplayMenuFreeSessionAssets_8c016182();

        if (var_gameMode_8c1bb8fc == 0) {
            var_progress_8c1ba1cc.days_0x00++;
            var_runSucceeded_8c1bb8dc = 1;
#ifndef NAOMI_ADD_ARCADE_RUN_END_SCREEN
            ResultsShowPassedRun_8c01e0b4();
#endif
        } else {
#ifdef NAOMI_ADD_ARCADE_RUN_END_SCREEN
            TitleShowStopMap_8c02ad5c(2);
#else
            CourseMenuReturn_8c017ef2();
#endif
        }
    }
}

STATIC void driveEndFadeTask_8c02c69a(DriveEndFadeTask *task, void *state) {
    switch (task->phase_0x08) {
    case 0:
        if (var_isFading_8c226568 == 0) {
            task->frames_0x0c = 0;
            task->phase_0x08 = 1;
        }
        break;
    case 1:
        if (++task->frames_0x0c > 0x1e) {
            task->phase_0x08 = 2;
            RenderStartFadeOut_8c022b60(10);
        }
        break;
    case 2:
        if (var_isFading_8c226568 == 0) {
            ReplayMenuFreeSessionAssets_8c016182();
            if (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE) {
#ifdef NAOMI_ADD_ARCADE_RUN_END_SCREEN
                if (var_gameMode_8c1bb8fc != 0) {
                    var_shouldShowFreeRunIntro_8c1bb8c0 = 0;
                    var_runWasPractice_8c1bb8bc = 0;
                }
                ResultsShowRunEndScreen_8c034580();
#else
                if (var_gameMode_8c1bb8fc == 0) {
                    ResultsShowPassedRun_8c01e0b4();
                } else {
                    var_shouldShowFreeRunIntro_8c1bb8c0 = 0;
                    var_runWasPractice_8c1bb8bc = 0;
                    CourseMenuReturn_8c017ef2();
                }
#endif
            } else {
                PracticeMenuReturn_8c01f21c();
            }
            return;
        }
        break;
    }

    SpriteDraw_8c014f54(0.0f, 0.0f, -3.0f, (ResourceGroup *)&var_markTexlist_8c1bc418, 0x79);
}

STATIC void enterDriveEnd_8c02c738(void) {
    Task *installed_task;
    void *installed_state;

    ReplayMenuUninstallDrive_8c01614c();
    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, (void *)driveEndFadeTask_8c02c69a, &installed_task, &installed_state, 0);
    installed_task->field_0x08 = 0;
    RenderStartFadeIn_8c022a9c(10);
}

/* Fade-complete callback for a non-practice run that ran out of points. */
STATIC void onFadeRunFailed_8c02c76a(void) {
#ifdef REV_A_FIX_FAILED_RUN_DAY_GAME_MODE
    if (var_gameMode_8c1bb8fc == 0) {
        var_progress_8c1ba1cc.days_0x00++;
    }
#else
    var_progress_8c1ba1cc.days_0x00++;
#endif
    var_runSucceeded_8c1bb8dc = 0;
    var_runReportPending_8c1bb8b8 = 1;
    var_runWasPractice_8c1bb8bc = 0;
    enterDriveEnd_8c02c738();
}

void GradeOnFadePracticeEnd_8c02c784(void) {
    if (GradeRunComplete_8c02c586() == 0 && var_runState_8c2285c4.driverPoints_0x0c > 0) {
        PedestriansUninstallGroups_8c0297da();
        SignalFree_8c0288be();
        TaskUninstallGroup_8c014ab4(var_tasks_8c1bb448);
        TaskUninstallGroup_8c014ab4(var_tasks_8c1bac28);
        TaskUninstallGroup_8c014ab4(var_tasks_8c1ba5e8);
        TaskUninstallGroup_8c014ab4(var_tasks_8c1ba3c8);
        StopAdvance_8c02ccc6();
        RouteInstallSegmentReload_8c01468e();
    } else {
        var_menuState_8c1bc7a8.selected_0x38 = var_practiceLesson_8c22640c;
        var_runReportPending_8c1bb8b8 = 1;
        var_runWasPractice_8c1bb8bc = 1;

        if (var_runState_8c2285c4.driverPoints_0x0c <= 0) {
            var_runSucceeded_8c1bb8dc = 0;
            enterDriveEnd_8c02c738();
        } else {
            var_runSucceeded_8c1bb8dc = 1;
            ReplayMenuFreeSessionAssets_8c016182();
            PracticeMenuReturn_8c01f21c();
        }
    }
}

#ifdef NAOMI_ADD_RELINE_BUS
void GradeRestoreReline_8c044042(void) {
    var_hudState_8c22643c.driveMarkIcon_0x14 = var_relineSave_8c245070.driveMarkIcon_0x00;
    var_runState_8c2285c4.stopPhase_0x20 = var_relineSave_8c245070.stopPhase_0x04;
    var_driveCueState_8c2264b8.announceRequested_0x0c = var_relineSave_8c245070.announceRequested_0x08;
}

STATIC void saveReline_8c044058(void) {
    memset(&var_relineSave_8c245070, 0, sizeof(RelineSave));
    var_relineSave_8c245070.driveMarkIcon_0x00 = var_hudState_8c22643c.driveMarkIcon_0x14;
    var_relineSave_8c245070.stopPhase_0x04 = var_runState_8c2285c4.stopPhase_0x20;
    var_relineSave_8c245070.announceRequested_0x08 = var_driveCueState_8c2264b8.announceRequested_0x0c;
}

/* Fade-complete callback for an off-course run: re-enters the drive at the
 * reline point. */
STATIC void onFadeReline_8c044114(void) {
    BusCameraSaveState_8c024b4c();
    saveReline_8c044058();
    PedestriansUninstallGroups_8c0297da();
    SignalFree_8c0288be();
    TaskUninstallGroup_8c014ab4(var_tasks_8c1bb448);
    TaskUninstallGroup_8c014ab4(var_tasks_8c1bac28);
    TaskUninstallGroup_8c014ab4(var_tasks_8c1ba5e8);
    TaskUninstallGroup_8c014ab4(var_tasks_8c1ba3c8);
    GameEnterDrive_8c01306e();
}
#endif
