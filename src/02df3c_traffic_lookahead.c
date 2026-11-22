/* @unit TrafficLookahead */

#include <shinobi.h>

#include "014a9c_tasks.h"       /* Task, TaskAction */
#include "026710_traffic.h"     /* TrafficEntry, PathRecord */
#include "02df3c_traffic_lookahead.h"
#include "1ba1c8_globals.h"
#include "02e400_collision.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

#define SAMPLE_STEP 5.0f
#define CACHE_END 9999.0f       /* terminates lookaheadPoints_0x49c */
#define SEED_RANGE 25.0f
#define REFILL_RANGE 20.0f

#define NEAR_XZ(bx, bz, px, pz, r) \
    (fabsf((bx) - (px)) < (r) && fabsf((bz) - (pz)) < (r))

/* Where the player's bus blocks a sample point: its position and probe0
 * within 2.5 units, its tail corners (probe10/11) and nose points
 * (probe8/9) within 2.0. */
#define RETURN_IF_BUS_BLOCKS(b, px, pz)                                      \
    if (NEAR_XZ((b)->probe10_0x178.x, (b)->probe10_0x178.z, px, pz, 2.0f)) { \
        return var_playerBus_8c1bbd9c;                                       \
    }                                                                        \
    if (NEAR_XZ((b)->probe11_0x184.x, (b)->probe11_0x184.z, px, pz, 2.0f)) { \
        return var_playerBus_8c1bbd9c;                                       \
    }                                                                        \
    if (NEAR_XZ((b)->probe8_0x160.x, (b)->probe8_0x160.z, px, pz, 2.0f)) {   \
        return var_playerBus_8c1bbd9c;                                       \
    }                                                                        \
    if (NEAR_XZ((b)->probe9_0x16c.x, (b)->probe9_0x16c.z, px, pz, 2.0f)) {   \
        return var_playerBus_8c1bbd9c;                                       \
    }                                                                        \
    if (NEAR_XZ((b)->posX_0x0f4, (b)->posZ_0x0fc, px, pz, 2.5f)) {           \
        return var_playerBus_8c1bbd9c;                                       \
    }                                                                        \
    if (NEAR_XZ((b)->probe0_0x100.x, (b)->probe0_0x100.z, px, pz, 2.5f)) {   \
        return var_playerBus_8c1bbd9c;                                       \
    }

/* ====================
 * Functions
 * ====================
 */

/* A -1 path cursor means the path blocks ran out. */
void TrafficLookaheadInit_8c02df3c(TrafficEntry *entry)
{
    float *out = (float *)entry->lookaheadPoints_0x49c;
    PathRecord *cursor = entry->lookaheadCursor_0x4f4;
    float dist;

    /* Optimised out; the original's content is unknown. Two field stores
     * of these constants reproduce its trace: 0x4fc loaded on its own. */
    if (0) {
        entry->lookaheadCacheLen_0x4ec = SEED_RANGE;
        entry->lookaheadCacheLen_0x4ec += SAMPLE_STEP;
    }
    dist = entry->lookaheadCursorDist_0x4fc;

    while (entry->lookaheadCacheLen_0x4ec < SEED_RANGE) {
        for (;;) {
            if (cursor == (PathRecord *)-1) {
                entry->lookaheadCacheLen_0x4ec += SAMPLE_STEP;
                *out = CACHE_END;
                entry->lookaheadCursor_0x4f4 = cursor;
                entry->lookaheadCursorDist_0x4fc = dist;
                return;
            }
            if (dist < cursor->length_0x00) {
                break;
            }
            dist -= cursor->length_0x00;
            cursor++;
            if (cursor->length_0x00 == 0.0f) {
                cursor = entry->pathBlocks_0x304[++entry->lookaheadCursorBlock_0x4f8];
            }
        }

        *out++ = dist * cursor->dirX_0x0c + cursor->x_0x04;
        *out++ = dist * cursor->dirZ_0x10 + cursor->z_0x08;
        entry->lookaheadCacheLen_0x4ec += SAMPLE_STEP;
        dist += SAMPLE_STEP;
    }

    *out = CACHE_END;
    entry->lookaheadCursor_0x4f4 = cursor;
    entry->lookaheadCursorDist_0x4fc = dist;
}

void *TrafficLookaheadScan_8c02dfca(Task *self, TrafficEntry *entry, float lookahead)
{
    float cacheDist = entry->lookaheadCacheLen_0x4ec;
    float *out;
    float remain;
    float px, pz;

    if (cacheDist < REFILL_RANGE) {
        float *src;
        PathRecord *cursor;
        float dist;
        float *base;

        out = (float *)entry->lookaheadPoints_0x49c;
        base = (float *)entry->lookaheadPoints_0x49c;
        src = out + 2;

        for (remain = cacheDist; remain > 0.0f; remain -= SAMPLE_STEP) {
            *out++ = *src++;
            *out++ = *src++;
            prefetch(src);
        }

        cursor = entry->lookaheadCursor_0x4f4;
        /* The original has dead code here that uses the cache base (it still
         * leaves a store of base in the frame); this statement is a guess. */
        if (0) {
            out = base;
        }
        dist = entry->lookaheadCursorDist_0x4fc;

        while (cacheDist < REFILL_RANGE) {
            for (;;) {
                if (cursor == (PathRecord *)-1) {
                    cacheDist += SAMPLE_STEP;
                    goto refilled;
                }
                if (dist < cursor->length_0x00) {
                    break;
                }
                dist -= cursor->length_0x00;
                cursor++;
                if (cursor->length_0x00 == 0.0f) {
                    cursor = entry->pathBlocks_0x304[++entry->lookaheadCursorBlock_0x4f8];
                }
            }

            *out++ = dist * cursor->dirX_0x0c + cursor->x_0x04;
            *out++ = dist * cursor->dirZ_0x10 + cursor->z_0x08;
            cacheDist += SAMPLE_STEP;
            dist += SAMPLE_STEP;
        }

    refilled:
        if (out == (float *)entry->lookaheadPoints_0x49c) {
            return NULL;
        }
        *out = CACHE_END;
        entry->lookaheadCursor_0x4f4 = cursor;
        entry->lookaheadCursorDist_0x4fc = dist;
        entry->lookaheadCacheLen_0x4ec = cacheDist;
    }

    lookahead += SAMPLE_STEP;
    for (out = (float *)entry->lookaheadPoints_0x49c; lookahead > 0.0f; lookahead -= SAMPLE_STEP) {
        px = *out++;
        pz = *out++;
        prefetch(out);
        if (px == CACHE_END) {
            return NULL;
        }

        RETURN_IF_BUS_BLOCKS(&var_busState_8c1bb9d0.base, px, pz)

        var_collisionScanCursor_8c228974 = var_tasks_8c1bac28;
        for (; var_collisionScanCursor_8c228974->action != NULL;
             var_collisionScanCursor_8c228974++) {
            TrafficEntry *candidate;

            if (var_collisionScanCursor_8c228974->action == (TaskAction)-1
                || var_collisionScanCursor_8c228974 == self) {
                continue;
            }

            candidate = (TrafficEntry *)var_collisionScanCursor_8c228974->state;
            if (NEAR_XZ(candidate->base.probe1_0x10c.x, candidate->base.probe1_0x10c.z,
                        px, pz, 2.5f) ||
                NEAR_XZ(candidate->base.posX_0x0f4, candidate->base.posZ_0x0fc, px, pz, 2.5f)) {
                return candidate;
            }
        }
    }

    /* One point past the lookahead is still tested against the bus, but not
     * against traffic. */
    px = *out++;
    pz = *out++;
    if (px != CACHE_END) {
        RETURN_IF_BUS_BLOCKS(&var_busState_8c1bb9d0.base, px, pz)
    }
    return NULL;
}
