#include "0289ac_pedestrians.h"

extern PedGroupSpawnSpec g0[];

PedGroupDef table[] = {
    {   /* [0] */
        /* id_0x00     */ 1,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g0,
    },
    {   /* [1] */
        /* id_0x00     */ 2,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g0,
    },
    {   /* [2] */
        /* id_0x00     */ 145,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g0,
    },
    {   /* [3] */
        /* id_0x00     */ 146,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g0,
    },
    {   /* [4] */
        /* id_0x00     */ 147,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g0,
    },
    {   /* [5] */
        /* id_0x00     */ 148,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g0,
    },
    {   /* [6] */
        /* id_0x00     */ -1,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ 0,
    },
};

PedGroupSpawnSpec g0[] = {
    {   /* [0] */
        /* nKindId_0x00  */ 0,
        /* nKind_0x02    */ 0,
        /* nReverse_0x03 */ 0,
        /* flX_0x04      */ 0.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00  */ 2,
        /* nKind_0x02    */ 0,
        /* nReverse_0x03 */ 1,
        /* flX_0x04      */ 0.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00  */ 3,
        /* nKind_0x02    */ 0,
        /* nReverse_0x03 */ 0,
        /* flX_0x04      */ 20.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00  */ 4,
        /* nKind_0x02    */ 0,
        /* nReverse_0x03 */ 1,
        /* flX_0x04      */ 20.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00  */ 6,
        /* nKind_0x02    */ 0,
        /* nReverse_0x03 */ 0,
        /* flX_0x04      */ 40.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00  */ 7,
        /* nKind_0x02    */ 0,
        /* nReverse_0x03 */ 1,
        /* flX_0x04      */ 40.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00  */ 8,
        /* nKind_0x02    */ 0,
        /* nReverse_0x03 */ 0,
        /* flX_0x04      */ 41.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00  */ 0xffff,
        /* nKind_0x02    */ 0,
        /* nReverse_0x03 */ 0,
        /* flX_0x04      */ 0.0f,
        /* flZ_0x08      */ 0.0f,
    },
};
