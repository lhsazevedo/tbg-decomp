/* @unit TrafficDrive */
#include <shinobi.h>

#include "025b98_traffic_drive.h"
#include "014a9c_tasks.h"
#include "026710_traffic.h"
#include "02786c_bus_draw.h"
#include "02e400_collision.h"
#include "02e51c_attr_query.h"
#include "02df3c_traffic_lookahead.h"
#include "02f0c8_traffic_path_scan.h"
#include "0207d4_vec_xz.h"
#include "02081c_geom.h"
#include "028258_signal.h"
#include "013ae8_route.h"
#include "020214_drive_cue.h"
#include "1ba1c8_globals.h"

/* ====================
 * Functions
 * ====================
 */

void TrafficDriveVehicleTask_8c025b98(Task *task, TrafficEntry *e)
{
    Vehicle *v = &e->base;
    float speed;
    Sint32 signalId;
    /* The original reuses one float for the obstacle distance, the stop
     * limit, the knockback dz and the accel-history slot. */
    float tmp;
    float limit;

    v->blinker_0x080 = 0;
    speed = v->speed_0x27c;

    switch (v->driveState_0x2b4) {
    case 0:
    case 2:
        if (speed != 0.0f) {
            Sint32 *hit;
            if ((hit = v->convexQueryFn_0x2cc(
                     &e->junction_0x404, v->posX_0x0f4, v->posY_0x0f8, v->posZ_0x0fc))) {
                signalId = *hit++;
                v->lightFadeTrigger_0x2dc = *hit;
            } else {
                signalId = -1;
                v->lightFadeTrigger_0x2dc = 0;
            }
        }
        /* Uninitialized when stopped, as in the original. */
        e->signalId_0x410 = signalId;
        e->atGroundJunction_0x50c = 0;
        limit = 9999.0f;

        {
            float lookahead = speed * 108000.0f / 1000.0f / 3.0f + e->lookaheadMargin_0x41c;
            TrafficEntry *ahead;
            /* Widened while braking, so the obstacle doesn't flap in and
             * out of range. */
            if (e->obstacleLimitActive_0x424 == 0) {
                ahead = TrafficLookaheadScan_8c02dfca(task, e, lookahead);
            } else {
                ahead = TrafficLookaheadScan_8c02dfca(task, e, lookahead + 5.0f);
            }
            if (ahead != NULL) {
                tmp = GeomDistanceXZ_8c02081c(
                    &ahead->base.probe1_0x10c, (PointXZ *)&v->pathPointX_0x0ec);
                if (ahead == (TrafficEntry *)var_playerBus_8c1bbd9c) {
                    float busDist = GeomDistanceXZ_8c02081c(
                        (NJS_POINT3 *)&ahead->base.posX_0x0f4, (PointXZ *)&v->pathPointX_0x0ec);
                    if (busDist < tmp) {
                        tmp = busDist;
                    }
                    tmp -= 5.0f;
                }
                tmp -= e->lookaheadMargin_0x41c;
                if (tmp < 0.0f) {
                    tmp = 0.0f;
                }
                if ((v->busAheadFlag_0x2d4 = ahead->base.busAheadFlag_0x2d4) != 0) {
                    void *junction;
                    var_activeAttrGrid_8c228b3c = var_currentCourse_8c1bb868.attrBus_0x10;
                    if ((junction = AttrQueryFindConvexPolygon_8c02e51c(
                             &e->junction2_0x500, v->posX_0x0f4, v->posY_0x0f8, v->posZ_0x0fc))) {
                        if ((*(Uint32 *)((Uint8 *)junction + 0xc) & ATTR_BUS_LANE_COUNT_MASK) == 0) {
                            e->atGroundJunction_0x50c = 1;
                            if (speed == 0.0f && e->mergeWaitState_0x468 != 2) {
                                var_driveCueState_8c2264b8.trafficChimeArmed_0x18 = 1;
                            }
                        }
                    }
                    var_activeAttrGrid_8c228b3c = var_currentCourse_8c1bb868.attrCpu_0x20;
                }
            } else {
                e->obstacleLimitActive_0x424 = 0;
                tmp = 9999.0f;
                v->busAheadFlag_0x2d4 = 0;
            }
        }

        /* ---- turn ---- */
        switch (e->turnState_0x42c) {
        case 1:
            if (signalId == (Sint32)e->turnStartSignalId_0x434) {
                e->turnState_0x42c = 2;
                v->blinkCounter_0x260 = 0;
            }
            break;
        case 2:
            if (signalId == (Sint32)e->turnEndSignalId_0x438) {
                e->turnState_0x42c = 0;
            } else if ((v->blinkCounter_0x260++ & 0x10) == 0) {
                if (e->turnDir_0x430 == 0) {
                    v->blinker_0x080 |= 2;
                } else {
                    v->blinker_0x080 |= 4;
                }
            }
            break;
        }

        /* ---- signal and crossing waits ---- */
        {
            Sint32 stopFlag = 0;

            switch (e->signalWaitState_0x448) {
            case 2:
                if (e->signalWaitArmedBlock_0x454 == e->blockIndex_0x300) {
                    if (SignalGetFrame_8c028900(e->signalWaitId_0x450) != 1 ||
                        TrafficPathScanJunctionOccupied_8c02f28a(e->signalWaitId_0x450) != 0) {
                        stopFlag = 1;
                    }
                } else {
                    e->signalWaitState_0x448 = 0;
                }
                break;
            }

            switch (e->crossingWaitState_0x458) {
            case 2:
                if (e->crossingArmedBlock_0x464 == e->blockIndex_0x300) {
                    if (SignalIsPedCrossing_8c028998(e->crossingId_0x45c) != 0) {
                        stopFlag = 1;
                    }
                    break;
                } else {
                    e->crossingWaitState_0x458 = 3;
                }
                /* fall through */
            case 3:
                if (signalId != (Sint32)e->crossingExitSignalId_0x460) {
                    SignalMarkCrossingOccupied_8c028984(e->crossingId_0x45c);
                } else {
                    e->crossingWaitState_0x458 = 0;
                }
                break;
            default:
                break;
            }

            if (e->heldCrossingId_0x498 != 0) {
                if (e->crossingArmedBlock_0x464 == e->blockIndex_0x300) {
                    SignalMarkCrossingOccupied_8c028984(e->heldCrossingId_0x498);
                } else {
                    e->heldCrossingId_0x498 = 0;
                }
            }

            switch (e->mergeWaitState_0x468) {
            case 2:
                if (e->mergeWaitArmedBlock_0x470 == e->blockIndex_0x300) {
                    if (AttrQueryRegionOccupied_8c02f08a(task, e->mergeWaitSignalId_0x46c) != 0) {
                        stopFlag = 1;
                    }
                } else {
                    e->mergeWaitState_0x468 = 0;
                }
                break;
            }

            /* ---- lane change ---- */
            {
                float halfWindow;
                float waitAdvance = speed * 30.0f;
                PathRecord *rec;

                switch (e->laneChangeState_0x474) {
                case 1:
                    if (signalId == (Sint32)e->laneChangeSignalId_0x478) {
                        e->laneChangeState_0x474 = 2;
                        e->laneChangeTimer_0x488 = 30;
                        v->blinkCounter_0x260 = 30;
                    }
                    break;
                case 2:
                    if (e->laneChangeTimer_0x488-- <= 0) {
                        e->laneChangeState_0x474 = 3;
                        e->laneChangeStep_0x420 = speed / 30.0f;
                        /* Guess, to revisit: compiled-out code read waitAdvance
                         * three more times. An immediate lane switch, from
                         * before case 3's clearance scan? */
                        if (0) {
                            e->laneChangeState_0x474 = 4;
                            v->recordDistance_0x2bc += waitAdvance;
                            v->blockDistance_0x2c0 += waitAdvance;
                            e->lookaheadCacheLen_0x4ec -= waitAdvance;
                        }
                    }
                    TrafficBlinkTurnSignal_8c026f7e(v);
                    break;
                case 3:
                    if (e->laneChangeArmedBlock_0x480 == e->blockIndex_0x300) {
                        void *hitBox;
                        halfWindow = v->width_0x23c + 8.0f;
                        if ((hitBox = TrafficPathScanFirst_8c02f0c8(task, e, e->laneChangePath_0x484,
                                                     e->blockIndex_0x300,
                                                     v->blockDistance_0x2c0 - halfWindow,
                                                     halfWindow + waitAdvance))) {
                            limit = TrafficComputeBlockedSpeed_8c026eaa(v, (TrafficEntry *)hitBox);
                        } else {
                            e->laneChangeState_0x474 = 4;
                            TrafficSeekPathRecord_8c026fcc(v, e->laneChangePath_0x484);
                            rec = v->pathRecord_0x2b8;
                            v->recordDistance_0x2bc += waitAdvance;
                            v->blockDistance_0x2c0 += waitAdvance;
                            /* Original bug: z goes into .y. */
                            var_groundQueryPoint_8c1bc460.x = v->recordDistance_0x2bc * rec->dirX_0x0c + rec->x_0x04;
                            var_groundQueryPoint_8c1bc460.y = v->recordDistance_0x2bc * rec->dirZ_0x10 + rec->z_0x08;
                            v->pathOffset_0x2c4 = GeomDistanceXZ_8c02081c(
                                &var_groundQueryPoint_8c1bc460, (PointXZ *)&v->pathPointX_0x0ec);
                        }
                        TrafficBlinkTurnSignal_8c026f7e(v);
                    } else {
                        /* Original bug: rec is uninitialized here (SHC gives it
                         * r15, so this reads the stack frame). No blink. */
                        var_groundQueryPoint_8c1bc460.x = v->recordDistance_0x2bc * rec->dirX_0x0c + rec->x_0x04;
                        var_groundQueryPoint_8c1bc460.z = v->recordDistance_0x2bc * rec->dirZ_0x10 + rec->z_0x08;
                        v->pathOffset_0x2c4 = GeomDistanceXZ_8c02081c(
                            &var_groundQueryPoint_8c1bc460, (PointXZ *)&v->pathPointX_0x0ec);
                    }
                    break;
                case 4:
                    if (v->pathOffset_0x2c4 == 2.0f) {
                        e->laneChangeState_0x474 = 0;
                    } else {
                        void *hitBox;
                        halfWindow = v->width_0x23c + 8.0f;
                        if ((hitBox = TrafficPathScanFirst_8c02f0c8(task, e, e->laneChangePath_0x484,
                                                     e->blockIndex_0x300,
                                                     v->blockDistance_0x2c0 - halfWindow,
                                                     halfWindow + waitAdvance))) {
                            limit = TrafficComputeBlockedSpeed_8c026eaa(v, (TrafficEntry *)hitBox);
                        }
                        TrafficBlinkTurnSignal_8c026f7e(v);
                    }
                    break;
                default:
                    break;
                }
            }

            /* ---- pick the frame's speed limit ---- */
            {
                float stopDist;
                float cap;
                float obstacleLimit;

                if (stopFlag != 0) {
                    stopDist = TrafficRemainingPathDistance_8c026fb0(v);
                    if (e->stopLimitActive_0x428 == 0) {
                        float slack = speed * 18.0f - stopDist + 2.409f;
                        if (slack > 0.5f || slack < 0.0f) {
                            stopDist = 9999.0f;
                        }
                    }
                } else {
                    stopDist = 9999.0f;
                    e->stopLimitActive_0x428 = 0;
                }

                if (e->cruiseSpeed_0x414 < e->followSpeedCap_0x418) {
                    cap = e->cruiseSpeed_0x414;
                } else {
                    cap = e->followSpeedCap_0x418;
                }
                if (limit > cap) {
                    limit = cap;
                }

                if (tmp != 9999.0f) {
                    tmp *= 3000.0f;
                    obstacleLimit = tmp / 108000.0f;
                    if (obstacleLimit <= 0.003f) {
                        obstacleLimit = 0.0f;
                    }
                } else {
                    obstacleLimit = 9999.0f;
                }

                if (stopDist != 9999.0f) {
                    if (speed > 0.09259259f) {
                        tmp = speed / 18.0f * 17.0f;
                    } else {
                        tmp = speed - 0.003f;
                        if (tmp < 0.0f) {
                            tmp = 0.0f;
                        }
                    }
                } else {
                    tmp = 9999.0f;
                }

                if (obstacleLimit != 9999.0f || tmp != 9999.0f) {
                    if (obstacleLimit < tmp) {
                        if (obstacleLimit < limit) {
                            limit = obstacleLimit;
                            e->obstacleLimitActive_0x424 = 1;
                        } else if (limit < speed) {
                            limit = speed - 0.003f;
                            if (limit < 0.0f) {
                                limit = 0.0f;
                            }
                        }
                    } else {
                        if (tmp < limit) {
                            limit = tmp;
                            e->stopLimitActive_0x428 = 1;
                        } else if (limit < speed) {
                            limit = speed - 0.003f;
                            if (limit < 0.0f) {
                                limit = 0.0f;
                            }
                        }
                    }
                } else if (limit < speed) {
                    limit = speed - 0.003f;
                    if (limit < 0.0f) {
                        limit = 0.0f;
                    }
                }

                /* ---- integrate speed towards limit ---- */
                if (e->obstacleLimitActive_0x424 != 0 || e->stopLimitActive_0x428 != 0 || limit < speed) {
                    if (speed - limit > 0.02f) {
                        speed -= 0.02f;
                    } else {
                        speed = limit;
                    }
                } else if (speed < limit) {
                    speed += v->accelRate_0x290;
                    if (speed > limit) {
                        speed = limit;
                    }
                }
            }
        }

        e->followSpeedCap_0x418 = 9999.0f;

        if (speed != 0.0f) {
            v->recordDistance_0x2bc += speed;
            v->blockDistance_0x2c0 += speed;
            e->lookaheadCacheLen_0x4ec -= speed;

            if (v->driveState_0x2b4 == 2) {
                if (VecXZDot_8c0207d4((NJS_POINT3 *)&v->posX_0x0f4, &v->probe0_0x100,
                                      (PointXZ *)&v->pathPointX_0x0ec) < 0.0f) {
                    if (v->pathOffset_0x2c4 > 2.0f) {
                        v->pathOffset_0x2c4 -= speed;
                        if (v->pathOffset_0x2c4 <= 2.0f) {
                            v->pathOffset_0x2c4 = 2.0f;
                            v->driveState_0x2b4 = 0;
                        }
                    } else {
                        if ((v->pathOffset_0x2c4 = GeomDistanceXZ_8c02081c(
                                 (NJS_POINT3 *)&v->posX_0x0f4, (PointXZ *)&v->pathPointX_0x0ec)) >= 2.0f) {
                            v->pathOffset_0x2c4 = 2.0f;
                            v->driveState_0x2b4 = 0;
                        }
                    }
                }
            }

            if (TrafficAdvanceOnPath_8c026ca2(v) == 0) {
                if (e->crossingWaitState_0x458 == 2) {
                    e->heldCrossingId_0x498 = e->crossingId_0x45c;
                }
                if (TrafficRunEntryScript_8c027012(e) != 0) {
                    TrafficAdvanceOnPath_8c026ca2(v);
                } else {
                    if (e->spawnPresetId_0x2f4 == var_activeTrafficPreset_8c227e14 &&
                        e->animKind_0x48c == 3) {
                        e->scriptCursor_0x2fc = e->scriptBase_0x2f8;
                        TrafficResolvePathBlocks_8c026710(e, e->scriptCursor_0x2fc);
                        v->driveState_0x2b4 = 3;
                        return;
                    } else {
                        /* Despawns at once, whatever the distance to the bus. */
                        TaskUninstall_8c014b66(task);
                        return;
                    }
                }
            }
        }
        break;
    case 1:
        /* ---- knockback ---- */
        if (v->ground0_0x190.attr_0x00 == 0 ||
            v->ground1_0x1a0.attr_0x00 == 0 ||
            v->ground2_0x1b0.attr_0x00 == 0 ||
            CollisionFindTaskHit_8c02e400(task, v) != 0) {
            speed = 0.0f;
        } else {
            float dx = speed * v->dirX_0x29c;
            tmp = speed * v->dirZ_0x2a0;
            v->posX_0x0f4 += dx;
            v->posZ_0x0fc += tmp;
            v->probe0_0x100.x += dx;
            v->probe0_0x100.z += tmp;
            speed -= 0.1f;
        }

        if (speed <= 0.0f) {
            v->driveState_0x2b4 = 2;
            v->pathOffset_0x2c4 = GeomDistanceXZ_8c02081c(
                (NJS_POINT3 *)&v->posX_0x0f4, (PointXZ *)&v->pathPointX_0x0ec);
            speed = 0.0f;
            v->ground0_0x190.count_0x0c = 0;
            v->ground1_0x1a0.count_0x0c = 0;
            v->ground2_0x1b0.count_0x0c = 0;
        }
        break;
    case 3:
        /* ---- wait for the spawn box to clear after a script reload ---- */
        if (TrafficPathScanFirst_8c02f0c8(task, e, e->pathBlocks_0x304[0], 0, 0.0f, 8.0f)) {
            return;
        }
        TrafficRunEntryScript_8c027012(e);
        return;
    }

    if (speed != 0.0f) {
        TrafficUpdateHeading_8c026bc4(v);
    }

    {
        float accel = 0.0f;
        float delta;
        Sint32 i;

        for (i = 0; i < 3; i++) {
            tmp = v->accelHistory_0x280[i + 1];
            accel += tmp;
            v->accelHistory_0x280[i] = tmp;
        }
        delta = speed - v->speed_0x27c;
        /* Original bug: slot 3 gets tmp, not delta (BusTask_8c022bdc stores
         * delta), so the history stays zero. */
        v->accelHistory_0x280[3] = tmp;
        accel += delta;

        if (speed == 0.0f || v->pitchAngle_0x078 < 0) {
            v->blinker_0x080 |= 1;
        }
        v->blinker_0x080 |= e->extraLightFlags_0x510;

        switch (var_timeOfDay_8c18ad20) {
        case TIME_OF_DAY_EVENING:
            v->blinker_0x080 |= 0x10;
            break;
        case TIME_OF_DAY_NIGHT:
            BusDrawFadeLights_8c028022(v);
            break;
        }

        v->speed_0x27c = speed;

        if ((e->busDistance_0x490 = njSqrt(
                 (var_busState_8c1bb9d0.base.posX_0x0f4 - v->posX_0x0f4) *
                     (var_busState_8c1bb9d0.base.posX_0x0f4 - v->posX_0x0f4) +
                 (var_busState_8c1bb9d0.base.posZ_0x0fc - v->posZ_0x0fc) *
                     (var_busState_8c1bb9d0.base.posZ_0x0fc - v->posZ_0x0fc))) > 200.0f &&
            e->spawnPresetId_0x2f4 != var_activeTrafficPreset_8c227e14) {
            TaskUninstall_8c014b66(task);
            return;
        }
        v->mirror_0x268 = 0;
        BusDrawPlaceEntity_8c027c3c(v, accel);
    }
}


/* A blocked frame ends the knockback outright instead of ramping it down
 * (original behavior). */
void TrafficDriveParkedTask_8c02656a(Task *task, TrafficEntry *e)
{
    Vehicle *v = &e->base;
    float dx, dz;

    if (v->driveState_0x2b4 == 1) {
        float speed = v->speed_0x27c;

        if (v->ground0_0x190.attr_0x00 == 0 ||
            v->ground1_0x1a0.attr_0x00 == 0 ||
            v->ground2_0x1b0.attr_0x00 == 0 ||
            CollisionFindTaskHit_8c02e400(task, v) != 0) {
            speed += 0.1f;
            dx = speed * v->dirX_0x29c;
            dz = speed * v->dirZ_0x2a0;
            v->posX_0x0f4 -= dx;
            v->posZ_0x0fc -= dz;
            v->probe0_0x100.x -= dx;
            v->probe0_0x100.z -= dz;
            speed = 0.0f;
        } else {
            dx = speed * v->dirX_0x29c;
            dz = speed * v->dirZ_0x2a0;
            v->posX_0x0f4 += dx;
            v->posZ_0x0fc += dz;
            v->probe0_0x100.x += dx;
            v->probe0_0x100.z += dz;
            speed -= 0.1f;
        }

        if (speed <= 0.0f) {
            v->driveState_0x2b4 = 0;
            v->ground0_0x190.count_0x0c = 0;
            v->ground1_0x1a0.count_0x0c = 0;
            v->ground2_0x1b0.count_0x0c = 0;
            speed = 0.0f;
        }
        v->speed_0x27c = speed;
        TrafficUpdateHeading_8c026bc4(v);
    }

    if ((e->busDistance_0x490 = njSqrt(
             (var_busState_8c1bb9d0.base.posX_0x0f4 - v->posX_0x0f4) *
                 (var_busState_8c1bb9d0.base.posX_0x0f4 - v->posX_0x0f4) +
             (var_busState_8c1bb9d0.base.posZ_0x0fc - v->posZ_0x0fc) *
                 (var_busState_8c1bb9d0.base.posZ_0x0fc - v->posZ_0x0fc))) > 200.0f &&
        e->spawnPresetId_0x2f4 != var_activeTrafficPreset_8c227e14) {
        TaskUninstall_8c014b66(task);
        return;
    }

    BusDrawPlaceEntity_8c027c3c(v, 0.0f);
}
