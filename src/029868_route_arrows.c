/* @unit RouteArrows */
/* 8c029868 */
#include <shinobi.h>

#include "029868_route_arrows.h"
#include "013ae8_route.h"
#include "014a9c_tasks.h"
#include "020914_ground_query.h"
#include "020b6c_ground_probe.h"
#include "02239c_render_queue.h"
#include "022464_render.h"
#include "1ba1c8_globals.h"
#include "includes.h"

/* ====================
 * Type Declarations
 * ====================
 */

typedef struct {
    NJS_OBJECT *root;
    NJS_OBJECT *chevron0;
    NJS_OBJECT *chevron1;
    NJS_OBJECT *chevron2;
} RouteArrowNodes;

/* Tables end with an all-zero entry. */
typedef struct {
    float x_0x00;
    float z_0x04;
    int angleDeg_0x08;
} RouteArrowPoint;

typedef struct {
    TaskAction action;
    void *state;            /* NJS_MATRIX[count_0x08] */
    int count_0x08;
    int frameCounter_0x0c;
    int field_0x10;
    int field_0x14;
    void *queuedItem_0x18;
    int field_0x1c;
} RouteArrowTask;

/* ====================
 * Non-initialized Globals
 * ====================
 */

/* The arrow model (yaji.njd) and its three chevron children. */
STATIC RouteArrowNodes var_routeArrowNodes_8c228278;

/* ====================
 * Initialized Globals
 * ====================
 */

STATIC RouteArrowPoint init_shinjukuArrowPoints_8c046524[] = {
    {   /* [0] */
        /* x_0x00, z_0x04 */ 4301.0f, 4493.0f,
        /* angleDeg_0x08  */ 68,
    },
    {   /* [1] */
        /* x_0x00, z_0x04 */ 3898.0f, 4387.0f,
        /* angleDeg_0x08  */ 6,
    },
    {   /* [2] */
        /* x_0x00, z_0x04 */ 3867.0f, 3877.0f,
        /* angleDeg_0x08  */ -18,
    },
    {   /* [3] */
        /* x_0x00, z_0x04 */ 3979.0f, 3709.0f,
        /* angleDeg_0x08  */ 70,
    },
    {   /* [4] */
        /* x_0x00, z_0x04 */ 3022.0f, 3051.0f,
        /* angleDeg_0x08  */ 18,
    },
    {   /* [5] */
        /* x_0x00, z_0x04 */ 2905.0f, 2484.0f,
        /* angleDeg_0x08  */ 109,
    },
    {   /* [6] */
        /* x_0x00, z_0x04 */ 2788.0f, 2552.0f,
        /* angleDeg_0x08  */ 20,
    },
    {   /* [7] */
        /* x_0x00, z_0x04 */ 2311.0f, 1604.0f,
        /* angleDeg_0x08  */ 30,
    },
    {   /* [8] */
        /* x_0x00, z_0x04 */ 2426.0f, 772.0f,
        /* angleDeg_0x08  */ 89,
    },
    {   /* [9] */
        /* x_0x00, z_0x04 */ 2406.0f, 850.0f,
        /* angleDeg_0x08  */ -3,
    },
    {   /* [10] */
        /* x_0x00, z_0x04 */ 1999.0f, 848.0f,
        /* angleDeg_0x08  */ 20,
    },
    {   /* [11] */
        /* x_0x00, z_0x04 */ 640.0f, 154.0f,
        /* angleDeg_0x08  */ 90,
    },
    {   /* [12] */
        /* x_0x00, z_0x04 */ 500.0f, 154.0f,
        /* angleDeg_0x08  */ 180,
    },
    {   /* [13] */
        /* x_0x00, z_0x04 */ 537.0f, 349.0f,
        /* angleDeg_0x08  */ 90,
    },
    {   /* [14] */
        /* x_0x00, z_0x04 */ 0.0f, 0.0f,
        /* angleDeg_0x08  */ 0,
    },
};

STATIC RouteArrowPoint init_wanganArrowPoints_8c0465d8[] = {
    {   /* [0] */
        /* x_0x00, z_0x04 */ 3948.0f, 2871.0f,
        /* angleDeg_0x08  */ -90,
    },
    {   /* [1] */
        /* x_0x00, z_0x04 */ 4024.0f, 2825.0f,
        /* angleDeg_0x08  */ -90,
    },
    {   /* [2] */
        /* x_0x00, z_0x04 */ 4171.0f, 3055.0f,
        /* angleDeg_0x08  */ 122,
    },
    {   /* [3] */
        /* x_0x00, z_0x04 */ 2938.0f, 3860.0f,
        /* angleDeg_0x08  */ 135,
    },
    {   /* [4] */
        /* x_0x00, z_0x04 */ 2823.0f, 3169.0f,
        /* angleDeg_0x08  */ 10,
    },
    {   /* [5] */
        /* x_0x00, z_0x04 */ 2630.0f, 4066.0f,
        /* angleDeg_0x08  */ -160,
    },
    {   /* [6] */
        /* x_0x00, z_0x04 */ 2894.0f, 4580.0f,
        /* angleDeg_0x08  */ 124,
    },
    {   /* [7] */
        /* x_0x00, z_0x04 */ 2195.0f, 4344.0f,
        /* angleDeg_0x08  */ 14,
    },
    {   /* [8] */
        /* x_0x00, z_0x04 */ 2603.0f, 2848.0f,
        /* angleDeg_0x08  */ 15,
    },
    {   /* [9] */
        /* x_0x00, z_0x04 */ 748.0f, 1974.0f,
        /* angleDeg_0x08  */ -23,
    },
    {   /* [10] */
        /* x_0x00, z_0x04 */ 741.0f, 1824.0f,
        /* angleDeg_0x08  */ -14,
    },
    {   /* [11] */
        /* x_0x00, z_0x04 */ 764.0f, 1601.0f,
        /* angleDeg_0x08  */ 90,
    },
    {   /* [12] */
        /* x_0x00, z_0x04 */ 604.0f, 1610.0f,
        /* angleDeg_0x08  */ 25,
    },
    {   /* [13] */
        /* x_0x00, z_0x04 */ 728.0f, 1302.0f,
        /* angleDeg_0x08  */ -112,
    },
    {   /* [14] */
        /* x_0x00, z_0x04 */ 796.0f, 1335.0f,
        /* angleDeg_0x08  */ -20,
    },
    {   /* [15] */
        /* x_0x00, z_0x04 */ 1174.0f, 486.0f,
        /* angleDeg_0x08  */ 70,
    },
    {   /* [16] */
        /* x_0x00, z_0x04 */ 0.0f, 0.0f,
        /* angleDeg_0x08  */ 0,
    },
};

STATIC RouteArrowPoint init_omeArrowPoints_8c0466a4[] = {
    {   /* [0] */
        /* x_0x00, z_0x04 */ 6992.0f, 6229.0f,
        /* angleDeg_0x08  */ -123,
    },
    {   /* [1] */
        /* x_0x00, z_0x04 */ 7179.0f, 6394.0f,
        /* angleDeg_0x08  */ -48,
    },
    {   /* [2] */
        /* x_0x00, z_0x04 */ 7307.0f, 6233.0f,
        /* angleDeg_0x08  */ 7,
    },
    {   /* [3] */
        /* x_0x00, z_0x04 */ 7282.0f, 6159.0f,
        /* angleDeg_0x08  */ 104,
    },
    {   /* [4] */
        /* x_0x00, z_0x04 */ 7189.0f, 6189.0f,
        /* angleDeg_0x08  */ 63,
    },
    {   /* [5] */
        /* x_0x00, z_0x04 */ 6871.0f, 6076.0f,
        /* angleDeg_0x08  */ 5,
    },
    {   /* [6] */
        /* x_0x00, z_0x04 */ 6781.0f, 5526.0f,
        /* angleDeg_0x08  */ 45,
    },
    {   /* [7] */
        /* x_0x00, z_0x04 */ 6492.0f, 5214.0f,
        /* angleDeg_0x08  */ 38,
    },
    {   /* [8] */
        /* x_0x00, z_0x04 */ 5486.0f, 3643.0f,
        /* angleDeg_0x08  */ 55,
    },
    {   /* [9] */
        /* x_0x00, z_0x04 */ 4581.0f, 3102.0f,
        /* angleDeg_0x08  */ 7,
    },
    {   /* [10] */
        /* x_0x00, z_0x04 */ 4915.0f, 2539.0f,
        /* angleDeg_0x08  */ 17,
    },
    {   /* [11] */
        /* x_0x00, z_0x04 */ 794.0f, 1025.0f,
        /* angleDeg_0x08  */ 29,
    },
    {   /* [12] */
        /* x_0x00, z_0x04 */ 746.0f, 979.0f,
        /* angleDeg_0x08  */ 160,
    },
    {   /* [13] */
        /* x_0x00, z_0x04 */ 5902.0f, 4057.0f,
        /* angleDeg_0x08  */ 50,
    },
    {   /* [14] */
        /* x_0x00, z_0x04 */ 0.0f, 0.0f,
        /* angleDeg_0x08  */ 0,
    },
};

/* ====================
 * Functions
 * ====================
 */

STATIC void resolveObjectChildren_8c029868(RouteArrowNodes *nodes)
{
    NJS_OBJECT *child = nodes->root->child;
    nodes->chevron0 = child;
    child = child->sibling;
    nodes->chevron1 = child;
    child = child->sibling;
    nodes->chevron2 = child;
}

/* The three chevrons light in turn, 4 frames each. */
STATIC void drawRouteArrows_8c029878(RouteArrowTask *task, NJS_MATRIX *matrix)
{
    int count = task->count_0x08;
    int i;

    switch ((task->frameCounter_0x0c >> 2) % 3) {
    case 0:
        var_routeArrowNodes_8c228278.chevron0->evalflags = 0x3f;
        var_routeArrowNodes_8c228278.chevron1->evalflags = 0x3f;
        var_routeArrowNodes_8c228278.chevron2->evalflags = 0x37;
        break;
    case 1:
        var_routeArrowNodes_8c228278.chevron0->evalflags = 0x3f;
        var_routeArrowNodes_8c228278.chevron1->evalflags = 0x37;
        var_routeArrowNodes_8c228278.chevron2->evalflags = 0x3f;
        break;
    case 2:
        var_routeArrowNodes_8c228278.chevron0->evalflags = 0x37;
        var_routeArrowNodes_8c228278.chevron1->evalflags = 0x3f;
        var_routeArrowNodes_8c228278.chevron2->evalflags = 0x3f;
        break;
    }

    for (i = 0; i < count; i++) {
        njSetCamera(var_drawCamera_8c226558);
        njMultiMatrix(0, matrix);
        njCnkSimpleDrawObject((NJS_CNK_OBJECT *)var_routeArrowNodes_8c228278.root);
        matrix++;
    }
}

STATIC void routeArrowTask_8c029904(RouteArrowTask *task, NJS_MATRIX *state)
{
    task->frameCounter_0x0c++;
    RenderQueueDraw2_8c022420(RENDER_LAYER_MAIN, (DrawFn2)drawRouteArrows_8c029878, (int)task, (int)state);
}

/* Original quirk: a hit on the pedestrian ground grid leaves the point's height
 * unset (stale from the previous point); only the bus-grid fallback
 * interpolates one. */
void RouteArrowsInstall_8c029920(void)
{
    const RouteArrowPoint *p, *points;
    int count;
    RouteArrowTask *task;
    NJS_MATRIX *matrices;

    var_routeArrowNodes_8c228278.root = (NJS_OBJECT *)var_routeModels_8c1bc3ec[4].njDest;
    resolveObjectChildren_8c029868(&var_routeArrowNodes_8c228278);

    switch (var_route_8c18ad1c) {
    case ROUTE_WANGAN:
        points = init_wanganArrowPoints_8c0465d8;
        break;
    case ROUTE_SHINJUKU:
        points = init_shinjukuArrowPoints_8c046524;
        break;
    case ROUTE_OME:
        points = init_omeArrowPoints_8c0466a4;
        break;
    }

    count = 0;
    for (p = points; p->x_0x00 != 0.0f; p++) {
        count++;
    }

    if (count == 0) {
        return;
    }

    TaskInstall_8c014ae8(var_tasks_8c1ba5e8, &routeArrowTask_8c029904, (Task **)&task,
                       (void **)&matrices, count * sizeof(NJS_MATRIX));
    task->count_0x08 = count;
    task->frameCounter_0x0c = 0;

    for (; points->x_0x00 != 0.0f; points++) {
        GroundQueryResult result;

        var_groundQueryPoint_8c1bc460.x = points->x_0x00;
        var_groundQueryPoint_8c1bc460.z = points->z_0x04;

        var_activeGroundGrid_8c2264d4 = var_currentCourse_8c1bb868.atariHum_0x28;
        GroundQueryFindPolygon_8c020914(&result, var_groundQueryPoint_8c1bc460.x, var_groundQueryPoint_8c1bc460.y, var_groundQueryPoint_8c1bc460.z);
        if (result.count_0x0c == 0) {
            var_activeGroundGrid_8c2264d4 = var_currentCourse_8c1bb868.atariBus_0x04;
            GroundQueryFindPolygon_8c020914(&result, var_groundQueryPoint_8c1bc460.x, var_groundQueryPoint_8c1bc460.y, var_groundQueryPoint_8c1bc460.z);
            if (result.count_0x0c != 0) {
                GroundProbeInterpolateHeight_8c020f7e(&result, &var_groundQueryPoint_8c1bc460);
            } else {
                var_groundQueryPoint_8c1bc460.y = var_busState_8c1bb9d0.base.posY_0x0f8;
            }
        }

        njUnitMatrix(matrices);
        njTranslate(matrices, var_groundQueryPoint_8c1bc460.x, var_groundQueryPoint_8c1bc460.y, var_groundQueryPoint_8c1bc460.z);
        njRotateY(matrices, (int)((float)points->angleDeg_0x08 * 65536.0f / 360.0f));
        matrices++;
    }
}
