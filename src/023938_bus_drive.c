/* @unit BusDrive */
#include <shinobi.h>
#include "includes.h" /* STATIC */
#include "serial_debug.h"

#include <sg_sd.h>
#include "1ba1c8_globals.h"
#include "0100bc_sound.h" /* var_midiHandles_8c0fcd28 */
#include "0206f0_intersect.h" /* IntersectSegments_8c0206f0 */
#include "020b6c_ground_probe.h" /* GroundProbeInterpolateHeight_8c020f7e */
#include "0207d4_vec_xz.h" /* VecXZCross_8c0207fa, PointXZ */
#include "02081c_geom.h" /* GeomDistanceXZ_8c02081c */
#include "023938_bus_drive.h"
#include "023310_bus_init.h"
#include "02b464_grading.h"

/* ====================
 * Type Declarations
 * ====================
 */

/* groundProbeFn_0x2c8's real signature. */
typedef void (*GroundQueryFn)(GroundQueryResult *out, float x, float y, float z);

/* ====================
 * Functions
 * ====================
 */

void BusDriveSampleGround_8c023938(void)
{
    GroundQueryFn query = (GroundQueryFn)var_busState_8c1bb9d0.groundProbeFn_0x2c8;
    NJS_POINT3 *hist = var_busState_8c1bb9d0.posHistory_0x100;
    GroundQueryResult *gs = var_busState_8c1bb9d0.groundSamples_0x190;
    float origX = var_busState_8c1bb9d0.posX_0x0f4;
    float origZ = var_busState_8c1bb9d0.posZ_0x0fc;
    float dx = hist[0].x - origX;
    float dz = hist[0].z - origZ;
    float dist = njSqrt(dx * dx + dz * dz);
    float ndx = dx / dist;
    float ndz = dz / dist;
    float lat, lon;
    float baseX, baseZ;

    var_busState_8c1bb9d0.headingDirX_0x274 = ndx;
    var_busState_8c1bb9d0.headingDirZ_0x278 = ndz;
    var_busState_8c1bb9d0.headingX_0x230 = ndx * 4.9f;
    var_busState_8c1bb9d0.headingZ_0x238 = ndz * 4.9f;

    hist[0].x = origX + var_busState_8c1bb9d0.headingX_0x230;
    hist[0].z = origZ + var_busState_8c1bb9d0.headingZ_0x238;
    hist[1].x = origX + ndx * 8.0f;
    hist[1].z = origZ + ndz * 8.0f;

    lat = ndz * 1.25f;
    lon = ndx * 1.25f;

    hist[2].x = origX - lat;
    hist[2].z = origZ + lon;
    query(&gs[0], hist[2].x, hist[2].y, hist[2].z);

    hist[3].x = origX + lat;
    hist[3].z = origZ - lon;
    query(&gs[1], hist[3].x, hist[3].y, hist[3].z);

    hist[4].x = hist[1].x - lat;
    hist[4].z = hist[1].z + lon;
    query(&gs[2], hist[4].x, hist[4].y, hist[4].z);

    hist[5].x = origX + lat;
    hist[5].z = origZ - lon;
    query(&gs[3], hist[5].x, hist[5].y, hist[5].z);

    /* Original quirks: hist[10] repeats hist[4]'s point, and hist[5], built
     * from origX/origZ instead of hist[1], lands on hist[3]'s, so gs[3]
     * duplicates gs[1]. hist[11] is what hist[5] should have been. */
    hist[10].x = hist[1].x - lat;
    hist[10].z = hist[1].z + lon;
    query(&gs[8], hist[10].x, hist[10].y, hist[10].z);

    hist[11].x = hist[1].x + lat;
    hist[11].z = hist[1].z - lon;
    query(&gs[9], hist[11].x, hist[11].y, hist[11].z);

    baseX = origX - ndx * 2.6f;
    baseZ = origZ - ndz * 2.6f;

    hist[6].x = baseX - lat;
    hist[6].z = baseZ + lon;
    query(&gs[4], hist[6].x, var_busState_8c1bb9d0.posY_0x0f8, hist[6].z);

    hist[7].x = baseX + lat;
    hist[7].z = baseZ - lon;
    query(&gs[5], hist[7].x, var_busState_8c1bb9d0.posY_0x0f8, hist[7].z);

    lat /= 2.0f;
    lon /= 2.0f;

    hist[8].x = baseX - lat;
    hist[8].z = baseZ + lon;
    query(&gs[6], hist[8].x, hist[0].y, hist[8].z);

    hist[9].x = baseX + lat;
    hist[9].z = baseZ - lon;
    query(&gs[7], hist[9].x, hist[0].y, hist[9].z);
}

void BusDriveEnterKnockback_8c023bce(void)
{
    var_busState_8c1bb9d0.rpmRampAngle_0x2e4 = 0;
    if (var_busState_8c1bb9d0.gear_0x2f4 != 5) {
        var_busState_8c1bb9d0.gear_0x2f4 = 0;
    }
    var_busState_8c1bb9d0.driveState_0x2b4 = 2;
}

STATIC void hitWall_8c023bea(void)
{
    if (var_busState_8c1bb9d0.speed_0x27c < 0.1388889f) {
        sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x13, 0);
        var_busState_8c1bb9d0.speed_0x27c = 0.3f;
        var_wallHitBits_8c228660 |= 2;
    } else if (var_busState_8c1bb9d0.speed_0x27c < 0.2777778f) {
        sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x14, 0);
        var_busState_8c1bb9d0.speed_0x27c = var_busState_8c1bb9d0.speed_0x27c / 2.0f + 0.3f;
        var_wallHitBits_8c228660 |= 4;
    } else {
        sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x15, 0);
        var_busState_8c1bb9d0.speed_0x27c = var_busState_8c1bb9d0.speed_0x27c / 2.0f + 0.3f;
        var_wallHitBits_8c228660 |= 6;
    }

    BusDriveEnterKnockback_8c023bce();
}

void BusDriveApplyGround_8c023cba(void)
{
    if (var_busState_8c1bb9d0.groundSamples_0x190[6].attr_0x00 == 0 || var_busState_8c1bb9d0.groundSamples_0x190[7].attr_0x00 == 0) {
        hitWall_8c023bea();
        var_busState_8c1bb9d0.dir_x_0x29c = var_busState_8c1bb9d0.dir_x2_0x2ac = var_busState_8c1bb9d0.headingX_0x230;
        var_busState_8c1bb9d0.dir_z_0x2a0 = var_busState_8c1bb9d0.dir_z2_0x2b0 = var_busState_8c1bb9d0.headingZ_0x238;
    } else {
        float sign = 1.0f;

        if (var_busState_8c1bb9d0.groundSamples_0x190[4].attr_0x00 == 0 || var_busState_8c1bb9d0.groundSamples_0x190[0].attr_0x00 == 0) {
            hitWall_8c023bea();
            var_groundQueryPoint_8c1bc460.x = sign;
            var_groundQueryPoint_8c1bc460.z = 0.0f;
            njUnitMatrix(&var_scratchMatrix_8c1bc46c);
            njRotateY(&var_scratchMatrix_8c1bc46c, var_busState_8c1bb9d0.ang_0x250);
            njCalcPoint(&var_scratchMatrix_8c1bc46c, &var_groundQueryPoint_8c1bc460, &var_groundQueryPoint_8c1bc460);
            var_busState_8c1bb9d0.dir_x_0x29c = var_groundQueryPoint_8c1bc460.x;
            var_busState_8c1bb9d0.dir_z_0x2a0 = var_groundQueryPoint_8c1bc460.z;
            var_busState_8c1bb9d0.dir_x2_0x2ac = var_busState_8c1bb9d0.dir_x_0x29c / 2.0f;
            var_busState_8c1bb9d0.dir_z2_0x2b0 = var_busState_8c1bb9d0.dir_z_0x2a0 / 2.0f;
        } else if (var_busState_8c1bb9d0.groundSamples_0x190[2].attr_0x00 == 0 || var_busState_8c1bb9d0.groundSamples_0x190[8].attr_0x00 == 0) {
            hitWall_8c023bea();
            var_groundQueryPoint_8c1bc460.x = sign;
            var_groundQueryPoint_8c1bc460.z = 0.0f;
            njUnitMatrix(&var_scratchMatrix_8c1bc46c);
            njRotateY(&var_scratchMatrix_8c1bc46c, var_busState_8c1bb9d0.ang_0x250);
            njCalcPoint(&var_scratchMatrix_8c1bc46c, &var_groundQueryPoint_8c1bc460, &var_groundQueryPoint_8c1bc460);
            var_busState_8c1bb9d0.dir_x_0x29c = var_groundQueryPoint_8c1bc460.x;
            var_busState_8c1bb9d0.dir_z_0x2a0 = var_groundQueryPoint_8c1bc460.z;
            var_busState_8c1bb9d0.dir_x2_0x2ac = var_busState_8c1bb9d0.dir_x_0x29c * 2.0f;
            var_busState_8c1bb9d0.dir_z2_0x2b0 = var_busState_8c1bb9d0.dir_z_0x2a0 * 2.0f;
        } else {
            sign = -1.0f;
            if (var_busState_8c1bb9d0.groundSamples_0x190[5].attr_0x00 == 0 || var_busState_8c1bb9d0.groundSamples_0x190[1].attr_0x00 == 0) {
                hitWall_8c023bea();
                var_groundQueryPoint_8c1bc460.x = sign;
                var_groundQueryPoint_8c1bc460.z = 0.0f;
                njUnitMatrix(&var_scratchMatrix_8c1bc46c);
                njRotateY(&var_scratchMatrix_8c1bc46c, var_busState_8c1bb9d0.ang_0x250);
                njCalcPoint(&var_scratchMatrix_8c1bc46c, &var_groundQueryPoint_8c1bc460, &var_groundQueryPoint_8c1bc460);
                var_busState_8c1bb9d0.dir_x_0x29c = var_groundQueryPoint_8c1bc460.x;
                var_busState_8c1bb9d0.dir_z_0x2a0 = var_groundQueryPoint_8c1bc460.z;
                var_busState_8c1bb9d0.dir_x2_0x2ac = var_busState_8c1bb9d0.dir_x_0x29c / 2.0f;
                var_busState_8c1bb9d0.dir_z2_0x2b0 = var_busState_8c1bb9d0.dir_z_0x2a0 / 2.0f;
            } else if (var_busState_8c1bb9d0.groundSamples_0x190[3].attr_0x00 == 0 || var_busState_8c1bb9d0.groundSamples_0x190[9].attr_0x00 == 0) {
                hitWall_8c023bea();
                var_groundQueryPoint_8c1bc460.x = sign;
                var_groundQueryPoint_8c1bc460.z = 0.0f;
                njUnitMatrix(&var_scratchMatrix_8c1bc46c);
                njRotateY(&var_scratchMatrix_8c1bc46c, var_busState_8c1bb9d0.ang_0x250);
                njCalcPoint(&var_scratchMatrix_8c1bc46c, &var_groundQueryPoint_8c1bc460, &var_groundQueryPoint_8c1bc460);
                var_busState_8c1bb9d0.dir_x_0x29c = var_groundQueryPoint_8c1bc460.x;
                var_busState_8c1bb9d0.dir_z_0x2a0 = var_groundQueryPoint_8c1bc460.z;
                var_busState_8c1bb9d0.dir_x2_0x2ac = var_busState_8c1bb9d0.dir_x_0x29c * 2.0f;
                var_busState_8c1bb9d0.dir_z2_0x2b0 = var_busState_8c1bb9d0.dir_z_0x2a0 * 2.0f;
            }
        }
    }

    GroundProbeInterpolateHeight_8c020f7e(&var_busState_8c1bb9d0.groundSamples_0x190[0], (float *)&var_busState_8c1bb9d0.posHistory_0x100[2]);
    GroundProbeInterpolateHeight_8c020f7e(&var_busState_8c1bb9d0.groundSamples_0x190[1], (float *)&var_busState_8c1bb9d0.posHistory_0x100[3]);
    var_busState_8c1bb9d0.posY_0x0f8 = (var_busState_8c1bb9d0.posHistory_0x100[2].y + var_busState_8c1bb9d0.posHistory_0x100[3].y) / 2.0f;

    GroundProbeInterpolateHeight_8c020f7e(&var_busState_8c1bb9d0.groundSamples_0x190[2], (float *)&var_busState_8c1bb9d0.posHistory_0x100[4]);
    GroundProbeInterpolateHeight_8c020f7e(&var_busState_8c1bb9d0.groundSamples_0x190[3], (float *)&var_busState_8c1bb9d0.posHistory_0x100[5]);
    var_busState_8c1bb9d0.posHistory_0x100[0].y = (var_busState_8c1bb9d0.posHistory_0x100[4].y + var_busState_8c1bb9d0.posHistory_0x100[5].y) / 2.0f;

    var_busState_8c1bb9d0.posHistory_0x100[6].y = var_busState_8c1bb9d0.posHistory_0x100[7].y = var_busState_8c1bb9d0.posY_0x0f8;
    var_busState_8c1bb9d0.posHistory_0x100[8].y = var_busState_8c1bb9d0.posHistory_0x100[9].y = var_busState_8c1bb9d0.posY_0x0f8;
    var_busState_8c1bb9d0.posHistory_0x100[10].y = var_busState_8c1bb9d0.posHistory_0x100[11].y = var_busState_8c1bb9d0.posHistory_0x100[0].y;
}

void BusDriveFindLaneTarget_8c023e7e(void)
{
    Uint16 idx;
    Uint16 crossIdx;
    LinePoint *seg;
    LinePoint *segEnd;
    float remaining;
    float traveled;
    PointXZ cand;
    float side;

    if (var_busState_8c1bb9d0.laneTargetSearchDone_0x334 == 0) {
        if (var_busState_8c1bb9d0.laneTargetSearchSide_0x338 == 2) {
            return;
        }

        switch (var_busState_8c1bb9d0.laneTargetSearchSide_0x338) {
        case 0:
            idx = var_lineNodes_8c227d88[var_busState_8c1bb9d0.currentLineNodeIdx_0x33c].leftLane_0x00;
            break;
        case 1:
            idx = var_lineNodes_8c227d88[var_busState_8c1bb9d0.currentLineNodeIdx_0x33c].rightLane_0x02;
            break;
        /* The original leaves idx unset for any other side. */
        }

        if (idx != LINE_NODE_NONE) {
            crossIdx = idx;
            seg = var_lineSegments_8c227d84[idx].points_0x00;
            remaining = var_lineSegments_8c227d84[idx].length_0x04 * var_busState_8c1bb9d0.lineSegmentProgress_0x2c0
                      / var_lineSegments_8c227d84[var_busState_8c1bb9d0.currentLineNodeIdx_0x33c].length_0x04
                      + var_busState_8c1bb9d0.speed_0x27c * 128.0f;
            segEnd = seg;
            traveled = remaining;
            while (1) {
                if (segEnd->len_0x00 > remaining) {
                    break;
                }
                remaining -= segEnd->len_0x00;
                segEnd++;
                if (segEnd->len_0x00 == 0.0f) {
                    idx = var_lineNodes_8c227d88[idx].fallbackNext_0x0a;
                    if (idx == LINE_NODE_NONE) {
                        var_busState_8c1bb9d0.laneTargetSearchSide_0x338 = 2;
                        return;
                    }
                    segEnd = var_lineSegments_8c227d84[idx].points_0x00;
                    traveled = remaining;
                }
            }

            cand.x = remaining * segEnd->dx_0x0c + segEnd->x_0x04;
            cand.z = remaining * segEnd->dz_0x10 + segEnd->z_0x08;

            side = VecXZCross_8c0207fa((NJS_POINT3 *)&var_busState_8c1bb9d0.posX_0x0f4,
                                       (PointXZ *)&var_busState_8c1bb9d0.laneTargetX_0x0ec,
                                       &cand);

            switch (var_busState_8c1bb9d0.laneTargetSearchSide_0x338) {
            case 0:
                if (side > 0.0f) {
                    var_busState_8c1bb9d0.laneTargetSearchSide_0x338 = 2;
                    return;
                }
                break;
            case 1:
                if (side < 0.0f) {
                    var_busState_8c1bb9d0.laneTargetSearchSide_0x338 = 2;
                    return;
                }
                break;
            }

            while (seg != segEnd) {
                LinePoint *prev = seg;

                seg++;
                if (seg->len_0x00 == 0.0f) {
                    crossIdx = var_lineNodes_8c227d88[crossIdx].fallbackNext_0x0a;
                    seg = var_lineSegments_8c227d84[crossIdx].points_0x00;
                }
                var_crossingIntersectPoint_8c1bc458 = var_busState_8c1bb9d0.posX_0x0f4;
                var_crossingIntersectPointZ_8c1bc45c = var_busState_8c1bb9d0.posZ_0x0fc;
                /* The hit lands in cand, which is then dropped. */
                if (IntersectSegments_8c0206f0((NJS_POINT2 *)&var_crossingIntersectPoint_8c1bc458, (NJS_POINT2 *)&cand,
                                               (NJS_POINT2 *)&prev->x_0x04, (NJS_POINT2 *)&seg->x_0x04,
                                               (float *)&cand)) {
                    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 2, 0);
                    var_busState_8c1bb9d0.laneTargetSearchSide_0x338 = 2;
                    return;
                }
            }

            var_busState_8c1bb9d0.laneTargetX_0x0ec = cand.x;
            var_busState_8c1bb9d0.laneTargetZ_0x0f0 = cand.z;
            var_busState_8c1bb9d0.laneOffset_0x2c4 =
                GeomDistanceXZ_8c02081c((NJS_POINT3 *)&var_busState_8c1bb9d0.posX_0x0f4, &cand);
            var_busState_8c1bb9d0.laneTargetSearchDone_0x334 = 1;
            var_busState_8c1bb9d0.currentLineNodeIdx_0x33c = idx;
            var_busState_8c1bb9d0.lineSegmentRemaining_0x2bc = remaining;
            var_busState_8c1bb9d0.lineSegmentProgress_0x2c0 = traveled;
            var_busState_8c1bb9d0.currentLinePointPtr_0x2b8 = (int)segEnd;
            return;
        }

        var_busState_8c1bb9d0.laneTargetSearchSide_0x338 = 2;
    } else if (var_busState_8c1bb9d0.laneOffset_0x2c4 == 2.0f) {
        var_busState_8c1bb9d0.signalSide_0x25c = 0;
        var_busState_8c1bb9d0.mirror_0x268 = 0;
        var_busState_8c1bb9d0.laneTargetSearchDone_0x334 = 0;
    }
}
