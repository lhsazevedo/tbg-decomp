/* @unit Attract */
/* 8c01594c */
#include <shinobi.h>
#include "011120_asset_queues.h"
#include "013ae8_route.h"
#include "014a9c_tasks.h"
#include "01614c_replay_menu.h"
#include "01594c_attract.h"
#include "026710_traffic.h"
#include "0289ac_pedestrians.h" /* var_activePedPreset_8c22822c */
#include "02f320_replay_codec.h"
#include "1ba1c8_globals.h"
#include "includes.h" /* STATIC */

/* ====================
 * Type Declarations
 * ====================
 */

typedef struct {
    const char *filename;
    int trafficPresetId_0x04;
    int pedPresetId_0x08;
} DemoEntry;

/* ====================
 * Initialized Globals
 * ====================
 */

/* Five demos, listed four times over. The attract loop steps one entry per
 * timeout but wraps at 10, so only the first two listings ever play. */
STATIC DemoEntry init_demos_8c044154[20] = {
    { "demo2.bin", 0x1E, 0x15 },
    { "demo6.bin", 0x0F, 0x06 },
    { "demo1.bin", 0x0E, 0x09 },
    { "demo0.bin", 0x08, 0x04 },
    { "demo5.bin", 0x0B, 0x04 },

    { "demo2.bin", 0x1E, 0x15 },
    { "demo6.bin", 0x0F, 0x06 },
    { "demo1.bin", 0x0E, 0x09 },
    { "demo0.bin", 0x08, 0x04 },
    { "demo5.bin", 0x0B, 0x04 },

    { "demo2.bin", 0x1E, 0x15 },
    { "demo6.bin", 0x0F, 0x06 },
    { "demo1.bin", 0x0E, 0x09 },
    { "demo0.bin", 0x08, 0x04 },
    { "demo5.bin", 0x0B, 0x04 },

    { "demo2.bin", 0x1E, 0x15 },
    { "demo6.bin", 0x0F, 0x06 },
    { "demo1.bin", 0x0E, 0x09 },
    { "demo0.bin", 0x08, 0x04 },
    { "demo5.bin", 0x0B, 0x04 },
};

/* ====================
 * Functions
 * ====================
 */

STATIC void demoLoadTask_8c01594c(Task *task)
{
    int *data;
    int *header;
    int size;
    void *local;

    if (!RouteGetLatch_8c01432a()) {
        return;
    }

    data = &var_demoBuf_8c1ba3c4[4];
reread:
    header = var_demoBuf_8c1ba3c4;
    size = header[0];
    var_currentCourse_8c1bb868.courseId_0x00 = header[1];
    var_driveMode_8c1bb8c8 = header[2];
    var_seed_8c157a64 = header[3];
    local = var_demoBuffer_8c1bc828;
    ReplayCodecInit_8c02f320();
    if (0) goto reread; /* Compiled out in the original; the retry is a guess. */
    ReplayCodecUnpack_8c02fa14(data, &local, size);
    syFree(var_demoBuf_8c1ba3c4);
    var_demoBuf_8c1ba3c4 = (int *) -1;
    TaskUninstall_8c014b66(task);
    GameStartSelectedCourse_8c01328c();
}

void AttractStart_8c0159ac()
{
    Task *installed_task;
    void *installed_state;
    TaskInstall_8c014ae8(
        var_tasks_8c1ba3c8, demoLoadTask_8c01594c, &installed_task, &installed_state, 0
    );
    installed_task->field_0x08 = 0;
    var_playMode_8c1bb8d0 = 2;
    var_isAttractDemo_8c1bb8d4 = 1;
    if (++var_demoIndex_8c1bb8d8 >= 10) {
        var_demoIndex_8c1bb8d8 = 0;
    }
    AsqInitQueues_8c011f36(1,0,0,0);
    AsqResetQueues_8c011f6c();
    AsqRequestDat_8c011182(
        "\\SYSTEM",
        init_demos_8c044154[var_demoIndex_8c1bb8d8].filename,
        &var_demoBuf_8c1ba3c4
    );
    var_activeTrafficPreset_8c227e14 =
        init_demos_8c044154[var_demoIndex_8c1bb8d8].trafficPresetId_0x04;
    var_activePedPreset_8c22822c =
        init_demos_8c044154[var_demoIndex_8c1bb8d8].pedPresetId_0x08;
    RouteClearLatch_8c014322();
    AsqProcessQueues_8c011fe0(AsqNop_8c011120, 0, 0, 0, RouteSetLatch_8c014330);
    return;
}
