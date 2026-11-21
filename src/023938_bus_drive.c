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
 * Functions
 * ====================
 */

void BusDriveSampleGround_8c023938(void)
{
    float ndx, ndz;
    float lat, lon;
    float origX, origZ, dx, dz, dist;

    origX = var_busState_8c1bb9d0.base.posX_0x0f4;
    origZ = var_busState_8c1bb9d0.base.posZ_0x0fc;
    dx = var_busState_8c1bb9d0.base.probe0_0x100.x - origX;
    dz = var_busState_8c1bb9d0.base.probe0_0x100.z - origZ;
    dist = njSqrt(dx * dx + dz * dz);

    var_busState_8c1bb9d0.base.headingDirX_0x274 = ndx = dx / dist;
    var_busState_8c1bb9d0.base.headingDirZ_0x278 = ndz = dz / dist;
    var_busState_8c1bb9d0.base.headingX_0x230 = ndx * 4.9f;
    var_busState_8c1bb9d0.base.headingZ_0x238 = ndz * 4.9f;

    var_busState_8c1bb9d0.base.probe0_0x100.x = origX + var_busState_8c1bb9d0.base.headingX_0x230;
    var_busState_8c1bb9d0.base.probe0_0x100.z = origZ + var_busState_8c1bb9d0.base.headingZ_0x238;
    var_busState_8c1bb9d0.base.probe1_0x10c.x = origX + ndx * 8.0f;
    var_busState_8c1bb9d0.base.probe1_0x10c.z = origZ + ndz * 8.0f;

    lat = ndz * 1.25f;
    lon = ndx * 1.25f;

    var_busState_8c1bb9d0.base.probe2_0x118.x = origX - lat;
    var_busState_8c1bb9d0.base.probe2_0x118.z = origZ + lon;
    var_busState_8c1bb9d0.base.groundProbeFn_0x2c8(&var_busState_8c1bb9d0.base.ground0_0x190,
        var_busState_8c1bb9d0.base.probe2_0x118.x, var_busState_8c1bb9d0.base.probe2_0x118.y, var_busState_8c1bb9d0.base.probe2_0x118.z);

    var_busState_8c1bb9d0.base.probe3_0x124.x = origX + lat;
    var_busState_8c1bb9d0.base.probe3_0x124.z = origZ - lon;
    var_busState_8c1bb9d0.base.groundProbeFn_0x2c8(&var_busState_8c1bb9d0.base.ground1_0x1a0,
        var_busState_8c1bb9d0.base.probe3_0x124.x, var_busState_8c1bb9d0.base.probe3_0x124.y, var_busState_8c1bb9d0.base.probe3_0x124.z);

    var_busState_8c1bb9d0.base.probe4_0x130.x = var_busState_8c1bb9d0.base.probe1_0x10c.x - lat;
    var_busState_8c1bb9d0.base.probe4_0x130.z = var_busState_8c1bb9d0.base.probe1_0x10c.z + lon;
    var_busState_8c1bb9d0.base.groundProbeFn_0x2c8(&var_busState_8c1bb9d0.base.ground2_0x1b0,
        var_busState_8c1bb9d0.base.probe4_0x130.x, var_busState_8c1bb9d0.base.probe4_0x130.y, var_busState_8c1bb9d0.base.probe4_0x130.z);

    var_busState_8c1bb9d0.base.probe5_0x13c.x = var_busState_8c1bb9d0.base.posX_0x0f4 + lat;
    var_busState_8c1bb9d0.base.probe5_0x13c.z = var_busState_8c1bb9d0.base.posZ_0x0fc - lon;
    var_busState_8c1bb9d0.base.groundProbeFn_0x2c8(&var_busState_8c1bb9d0.base.ground3_0x1c0,
        var_busState_8c1bb9d0.base.probe5_0x13c.x, var_busState_8c1bb9d0.base.probe5_0x13c.y, var_busState_8c1bb9d0.base.probe5_0x13c.z);

    /* Original quirks: probe10_0x178 repeats probe4_0x130's point,
     * and probe5_0x13c, built from posX_0x0f4 instead of
     * probe1_0x10c, lands on probe3_0x124's, so ground3_0x1c0
     * duplicates ground1_0x1a0. probe11_0x184 is what
     * probe5_0x13c should have been. */
    var_busState_8c1bb9d0.base.probe10_0x178.x = var_busState_8c1bb9d0.base.probe1_0x10c.x - lat;
    var_busState_8c1bb9d0.base.probe10_0x178.z = var_busState_8c1bb9d0.base.probe1_0x10c.z + lon;
    var_busState_8c1bb9d0.base.groundProbeFn_0x2c8(&var_busState_8c1bb9d0.base.ground8_0x210,
        var_busState_8c1bb9d0.base.probe10_0x178.x, var_busState_8c1bb9d0.base.probe10_0x178.y, var_busState_8c1bb9d0.base.probe10_0x178.z);

    var_busState_8c1bb9d0.base.probe11_0x184.x = var_busState_8c1bb9d0.base.probe1_0x10c.x + lat;
    var_busState_8c1bb9d0.base.probe11_0x184.z = var_busState_8c1bb9d0.base.probe1_0x10c.z - lon;
    var_busState_8c1bb9d0.base.groundProbeFn_0x2c8(&var_busState_8c1bb9d0.base.ground9_0x220,
        var_busState_8c1bb9d0.base.probe11_0x184.x, var_busState_8c1bb9d0.base.probe11_0x184.y, var_busState_8c1bb9d0.base.probe11_0x184.z);

    origX -= ndx * 2.6f;
    origZ -= ndz * 2.6f;

    var_busState_8c1bb9d0.base.probe6_0x148.x = origX - lat;
    var_busState_8c1bb9d0.base.probe6_0x148.z = origZ + lon;
    var_busState_8c1bb9d0.base.groundProbeFn_0x2c8(&var_busState_8c1bb9d0.base.ground4_0x1d0,
        var_busState_8c1bb9d0.base.probe6_0x148.x, var_busState_8c1bb9d0.base.posY_0x0f8, var_busState_8c1bb9d0.base.probe6_0x148.z);

    var_busState_8c1bb9d0.base.probe7_0x154.x = origX + lat;
    var_busState_8c1bb9d0.base.probe7_0x154.z = origZ - lon;
    var_busState_8c1bb9d0.base.groundProbeFn_0x2c8(&var_busState_8c1bb9d0.base.ground5_0x1e0,
        var_busState_8c1bb9d0.base.probe7_0x154.x, var_busState_8c1bb9d0.base.posY_0x0f8, var_busState_8c1bb9d0.base.probe7_0x154.z);

    lat /= 2.0f;
    lon /= 2.0f;

    var_busState_8c1bb9d0.base.probe8_0x160.x = origX - lat;
    var_busState_8c1bb9d0.base.probe8_0x160.z = origZ + lon;
    var_busState_8c1bb9d0.base.groundProbeFn_0x2c8(&var_busState_8c1bb9d0.base.ground6_0x1f0,
        var_busState_8c1bb9d0.base.probe8_0x160.x, var_busState_8c1bb9d0.base.probe0_0x100.y, var_busState_8c1bb9d0.base.probe8_0x160.z);

    var_busState_8c1bb9d0.base.probe9_0x16c.x = origX + lat;
    var_busState_8c1bb9d0.base.probe9_0x16c.z = origZ - lon;
    var_busState_8c1bb9d0.base.groundProbeFn_0x2c8(&var_busState_8c1bb9d0.base.ground7_0x200,
        var_busState_8c1bb9d0.base.probe9_0x16c.x, var_busState_8c1bb9d0.base.probe0_0x100.y, var_busState_8c1bb9d0.base.probe9_0x16c.z);
}

void BusDriveEnterKnockback_8c023bce(void)
{
    var_busState_8c1bb9d0.rpmRampAngle_0x2e4 = 0;
    if (var_busState_8c1bb9d0.gear_0x2f4 != 5) {
        var_busState_8c1bb9d0.gear_0x2f4 = 0;
    }
    var_busState_8c1bb9d0.base.driveState_0x2b4 = 2;
}

STATIC void hitWall_8c023bea(void)
{
    if (var_busState_8c1bb9d0.base.speed_0x27c < 0.1388889f) {
        sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x13, 0);
        var_busState_8c1bb9d0.base.speed_0x27c = 0.3f;
        var_wallHitBits_8c228660 |= 2;
    } else if (var_busState_8c1bb9d0.base.speed_0x27c < 0.2777778f) {
        sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x14, 0);
        var_busState_8c1bb9d0.base.speed_0x27c = var_busState_8c1bb9d0.base.speed_0x27c / 2.0f + 0.3f;
        var_wallHitBits_8c228660 |= 4;
    } else {
        sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x15, 0);
        var_busState_8c1bb9d0.base.speed_0x27c = var_busState_8c1bb9d0.base.speed_0x27c / 2.0f + 0.3f;
        var_wallHitBits_8c228660 |= 6;
    }

    BusDriveEnterKnockback_8c023bce();
}

void BusDriveApplyGround_8c023cba(void)
{
    if (var_busState_8c1bb9d0.base.ground6_0x1f0.attr_0x00 == 0 || var_busState_8c1bb9d0.base.ground7_0x200.attr_0x00 == 0) {
        hitWall_8c023bea();
        var_busState_8c1bb9d0.base.dirX_0x29c = var_busState_8c1bb9d0.base.dirX2_0x2ac = var_busState_8c1bb9d0.base.headingX_0x230;
        var_busState_8c1bb9d0.base.dirZ_0x2a0 = var_busState_8c1bb9d0.base.dirZ2_0x2b0 = var_busState_8c1bb9d0.base.headingZ_0x238;
    } else {
        float sign = 1.0f;

        if (var_busState_8c1bb9d0.base.ground4_0x1d0.attr_0x00 == 0 || var_busState_8c1bb9d0.base.ground0_0x190.attr_0x00 == 0) {
            hitWall_8c023bea();
            var_groundQueryPoint_8c1bc460.x = sign;
            var_groundQueryPoint_8c1bc460.z = 0.0f;
            njUnitMatrix(&var_scratchMatrix_8c1bc46c);
            njRotateY(&var_scratchMatrix_8c1bc46c, var_busState_8c1bb9d0.base.heading_0x250);
            njCalcPoint(&var_scratchMatrix_8c1bc46c, &var_groundQueryPoint_8c1bc460, &var_groundQueryPoint_8c1bc460);
            var_busState_8c1bb9d0.base.dirX_0x29c = var_groundQueryPoint_8c1bc460.x;
            var_busState_8c1bb9d0.base.dirZ_0x2a0 = var_groundQueryPoint_8c1bc460.z;
            var_busState_8c1bb9d0.base.dirX2_0x2ac = var_busState_8c1bb9d0.base.dirX_0x29c / 2.0f;
            var_busState_8c1bb9d0.base.dirZ2_0x2b0 = var_busState_8c1bb9d0.base.dirZ_0x2a0 / 2.0f;
        } else if (var_busState_8c1bb9d0.base.ground2_0x1b0.attr_0x00 == 0 || var_busState_8c1bb9d0.base.ground8_0x210.attr_0x00 == 0) {
            hitWall_8c023bea();
            var_groundQueryPoint_8c1bc460.x = sign;
            var_groundQueryPoint_8c1bc460.z = 0.0f;
            njUnitMatrix(&var_scratchMatrix_8c1bc46c);
            njRotateY(&var_scratchMatrix_8c1bc46c, var_busState_8c1bb9d0.base.heading_0x250);
            njCalcPoint(&var_scratchMatrix_8c1bc46c, &var_groundQueryPoint_8c1bc460, &var_groundQueryPoint_8c1bc460);
            var_busState_8c1bb9d0.base.dirX_0x29c = var_groundQueryPoint_8c1bc460.x;
            var_busState_8c1bb9d0.base.dirZ_0x2a0 = var_groundQueryPoint_8c1bc460.z;
            var_busState_8c1bb9d0.base.dirX2_0x2ac = var_busState_8c1bb9d0.base.dirX_0x29c * 2.0f;
            var_busState_8c1bb9d0.base.dirZ2_0x2b0 = var_busState_8c1bb9d0.base.dirZ_0x2a0 * 2.0f;
        } else {
            sign = -1.0f;
            if (var_busState_8c1bb9d0.base.ground5_0x1e0.attr_0x00 == 0 || var_busState_8c1bb9d0.base.ground1_0x1a0.attr_0x00 == 0) {
                hitWall_8c023bea();
                var_groundQueryPoint_8c1bc460.x = sign;
                var_groundQueryPoint_8c1bc460.z = 0.0f;
                njUnitMatrix(&var_scratchMatrix_8c1bc46c);
                njRotateY(&var_scratchMatrix_8c1bc46c, var_busState_8c1bb9d0.base.heading_0x250);
                njCalcPoint(&var_scratchMatrix_8c1bc46c, &var_groundQueryPoint_8c1bc460, &var_groundQueryPoint_8c1bc460);
                var_busState_8c1bb9d0.base.dirX_0x29c = var_groundQueryPoint_8c1bc460.x;
                var_busState_8c1bb9d0.base.dirZ_0x2a0 = var_groundQueryPoint_8c1bc460.z;
                var_busState_8c1bb9d0.base.dirX2_0x2ac = var_busState_8c1bb9d0.base.dirX_0x29c / 2.0f;
                var_busState_8c1bb9d0.base.dirZ2_0x2b0 = var_busState_8c1bb9d0.base.dirZ_0x2a0 / 2.0f;
            } else if (var_busState_8c1bb9d0.base.ground3_0x1c0.attr_0x00 == 0 || var_busState_8c1bb9d0.base.ground9_0x220.attr_0x00 == 0) {
                hitWall_8c023bea();
                var_groundQueryPoint_8c1bc460.x = sign;
                var_groundQueryPoint_8c1bc460.z = 0.0f;
                njUnitMatrix(&var_scratchMatrix_8c1bc46c);
                njRotateY(&var_scratchMatrix_8c1bc46c, var_busState_8c1bb9d0.base.heading_0x250);
                njCalcPoint(&var_scratchMatrix_8c1bc46c, &var_groundQueryPoint_8c1bc460, &var_groundQueryPoint_8c1bc460);
                var_busState_8c1bb9d0.base.dirX_0x29c = var_groundQueryPoint_8c1bc460.x;
                var_busState_8c1bb9d0.base.dirZ_0x2a0 = var_groundQueryPoint_8c1bc460.z;
                var_busState_8c1bb9d0.base.dirX2_0x2ac = var_busState_8c1bb9d0.base.dirX_0x29c * 2.0f;
                var_busState_8c1bb9d0.base.dirZ2_0x2b0 = var_busState_8c1bb9d0.base.dirZ_0x2a0 * 2.0f;
            }
        }
    }

    GroundProbeInterpolateHeight_8c020f7e(&var_busState_8c1bb9d0.base.ground0_0x190, (float *)&var_busState_8c1bb9d0.base.probe2_0x118);
    GroundProbeInterpolateHeight_8c020f7e(&var_busState_8c1bb9d0.base.ground1_0x1a0, (float *)&var_busState_8c1bb9d0.base.probe3_0x124);
    var_busState_8c1bb9d0.base.posY_0x0f8 = (var_busState_8c1bb9d0.base.probe2_0x118.y + var_busState_8c1bb9d0.base.probe3_0x124.y) / 2.0f;

    GroundProbeInterpolateHeight_8c020f7e(&var_busState_8c1bb9d0.base.ground2_0x1b0, (float *)&var_busState_8c1bb9d0.base.probe4_0x130);
    GroundProbeInterpolateHeight_8c020f7e(&var_busState_8c1bb9d0.base.ground3_0x1c0, (float *)&var_busState_8c1bb9d0.base.probe5_0x13c);
    var_busState_8c1bb9d0.base.probe0_0x100.y = (var_busState_8c1bb9d0.base.probe4_0x130.y + var_busState_8c1bb9d0.base.probe5_0x13c.y) / 2.0f;

    var_busState_8c1bb9d0.base.probe6_0x148.y = var_busState_8c1bb9d0.base.probe7_0x154.y = var_busState_8c1bb9d0.base.posY_0x0f8;
    var_busState_8c1bb9d0.base.probe8_0x160.y = var_busState_8c1bb9d0.base.probe9_0x16c.y = var_busState_8c1bb9d0.base.posY_0x0f8;
    var_busState_8c1bb9d0.base.probe10_0x178.y = var_busState_8c1bb9d0.base.probe11_0x184.y = var_busState_8c1bb9d0.base.probe0_0x100.y;
}

void BusDriveFindLaneTarget_8c023e7e(void)
{
    Uint16 idx;
    Uint16 crossIdx;
    PathRecord *seg;
    PathRecord *segEnd;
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
            remaining = var_lineSegments_8c227d84[idx].length_0x04 * var_busState_8c1bb9d0.base.blockDistance_0x2c0
                      / var_lineSegments_8c227d84[var_busState_8c1bb9d0.currentLineNodeIdx_0x33c].length_0x04
                      + var_busState_8c1bb9d0.base.speed_0x27c * 128.0f;
            segEnd = seg;
            traveled = remaining;
            while (1) {
                if (segEnd->length_0x00 > remaining) {
                    break;
                }
                remaining -= segEnd->length_0x00;
                segEnd++;
                if (segEnd->length_0x00 == 0.0f) {
                    idx = var_lineNodes_8c227d88[idx].fallbackNext_0x0a;
                    if (idx == LINE_NODE_NONE) {
                        var_busState_8c1bb9d0.laneTargetSearchSide_0x338 = 2;
                        return;
                    }
                    segEnd = var_lineSegments_8c227d84[idx].points_0x00;
                    traveled = remaining;
                }
            }

            cand.x = remaining * segEnd->dirX_0x0c + segEnd->x_0x04;
            cand.z = remaining * segEnd->dirZ_0x10 + segEnd->z_0x08;

            side = VecXZCross_8c0207fa((NJS_POINT3 *)&var_busState_8c1bb9d0.base.posX_0x0f4,
                                       (PointXZ *)&var_busState_8c1bb9d0.base.pathPointX_0x0ec,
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
                PathRecord *prev = seg;

                seg++;
                if (seg->length_0x00 == 0.0f) {
                    crossIdx = var_lineNodes_8c227d88[crossIdx].fallbackNext_0x0a;
                    seg = var_lineSegments_8c227d84[crossIdx].points_0x00;
                }
                var_crossingIntersectPoint_8c1bc458 = var_busState_8c1bb9d0.base.posX_0x0f4;
                var_crossingIntersectPointZ_8c1bc45c = var_busState_8c1bb9d0.base.posZ_0x0fc;
                /* The hit lands in cand, which is then dropped. */
                if (IntersectSegments_8c0206f0((NJS_POINT2 *)&var_crossingIntersectPoint_8c1bc458, (NJS_POINT2 *)&cand,
                                               (NJS_POINT2 *)&prev->x_0x04, (NJS_POINT2 *)&seg->x_0x04,
                                               (float *)&cand)) {
                    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 2, 0);
                    var_busState_8c1bb9d0.laneTargetSearchSide_0x338 = 2;
                    return;
                }
            }

            var_busState_8c1bb9d0.base.pathPointX_0x0ec = cand.x;
            var_busState_8c1bb9d0.base.pathPointZ_0x0f0 = cand.z;
            var_busState_8c1bb9d0.base.pathOffset_0x2c4 =
                GeomDistanceXZ_8c02081c((NJS_POINT3 *)&var_busState_8c1bb9d0.base.posX_0x0f4, &cand);
            var_busState_8c1bb9d0.laneTargetSearchDone_0x334 = 1;
            var_busState_8c1bb9d0.currentLineNodeIdx_0x33c = idx;
            var_busState_8c1bb9d0.base.recordDistance_0x2bc = remaining;
            var_busState_8c1bb9d0.base.blockDistance_0x2c0 = traveled;
            var_busState_8c1bb9d0.base.pathRecord_0x2b8 = (PathRecord *)segEnd;
            return;
        }

        var_busState_8c1bb9d0.laneTargetSearchSide_0x338 = 2;
    } else if (var_busState_8c1bb9d0.base.pathOffset_0x2c4 == 2.0f) {
        var_busState_8c1bb9d0.base.signalSide_0x25c = 0;
        var_busState_8c1bb9d0.base.mirror_0x268 = 0;
        var_busState_8c1bb9d0.laneTargetSearchDone_0x334 = 0;
    }
}
