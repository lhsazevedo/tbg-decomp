#include "0289ac_pedestrians.h"

extern PedGroupSpawnSpec g0[];
extern PedGroupSpawnSpec g1[];

PedGroupDef table[] = {
    {   /* [0] */
        /* id_0x00     */ 0,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [1] */
        /* id_0x00     */ 2,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [2] */
        /* id_0x00     */ 4,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [3] */
        /* id_0x00     */ 6,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [4] */
        /* id_0x00     */ 8,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [5] */
        /* id_0x00     */ 10,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [6] */
        /* id_0x00     */ 12,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [7] */
        /* id_0x00     */ 14,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [8] */
        /* id_0x00     */ 16,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [9] */
        /* id_0x00     */ 18,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [10] */
        /* id_0x00     */ 20,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [11] */
        /* id_0x00     */ 22,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [12] */
        /* id_0x00     */ 24,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [13] */
        /* id_0x00     */ 26,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [14] */
        /* id_0x00     */ 28,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [15] */
        /* id_0x00     */ 30,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [16] */
        /* id_0x00     */ 31,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [17] */
        /* id_0x00     */ 32,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [18] */
        /* id_0x00     */ 36,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [19] */
        /* id_0x00     */ 37,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [20] */
        /* id_0x00     */ 38,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [21] */
        /* id_0x00     */ 40,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [22] */
        /* id_0x00     */ 42,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g1,
    },
    {   /* [23] */
        /* id_0x00     */ 43,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [24] */
        /* id_0x00     */ 44,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [25] */
        /* id_0x00     */ 49,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [26] */
        /* id_0x00     */ 59,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [27] */
        /* id_0x00     */ 60,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [28] */
        /* id_0x00     */ 70,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [29] */
        /* id_0x00     */ 71,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [30] */
        /* id_0x00     */ 72,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [31] */
        /* id_0x00     */ 75,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [32] */
        /* id_0x00     */ 78,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [33] */
        /* id_0x00     */ 79,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [34] */
        /* id_0x00     */ 80,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [35] */
        /* id_0x00     */ 81,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [36] */
        /* id_0x00     */ 82,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [37] */
        /* id_0x00     */ 83,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [38] */
        /* id_0x00     */ 84,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [39] */
        /* id_0x00     */ 85,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [40] */
        /* id_0x00     */ 86,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [41] */
        /* id_0x00     */ 88,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g1,
    },
    {   /* [42] */
        /* id_0x00     */ 89,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [43] */
        /* id_0x00     */ 90,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [44] */
        /* id_0x00     */ -1,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ 0,
    },
};

PedGroupSpawnSpec g0[] = {
    {   /* [0] */
        /* nKindId_0x00  */ 7,
        /* nKind_0x02    */ 1,
        /* nReverse_0x03 */ 0,
        /* flX_0x04      */ 0.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00  */ 5,
        /* nKind_0x02    */ 1,
        /* nReverse_0x03 */ 0,
        /* flX_0x04      */ 1.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00  */ 3,
        /* nKind_0x02    */ 1,
        /* nReverse_0x03 */ 1,
        /* flX_0x04      */ 20.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00  */ 2,
        /* nKind_0x02    */ 1,
        /* nReverse_0x03 */ 0,
        /* flX_0x04      */ 50.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00  */ 0,
        /* nKind_0x02    */ 1,
        /* nReverse_0x03 */ 1,
        /* flX_0x04      */ 50.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00  */ 8,
        /* nKind_0x02    */ 1,
        /* nReverse_0x03 */ 1,
        /* flX_0x04      */ 100.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00  */ 0xffff,
        /* nKind_0x02    */ 0,
        /* nReverse_0x03 */ 0,
        /* flX_0x04      */ 0.0f,
        /* flZ_0x08      */ 0.0f,
    },
};

PedGroupSpawnSpec g1[] = {
    {   /* [0] */
        /* nKindId_0x00  */ 8,
        /* nKind_0x02    */ 1,
        /* nReverse_0x03 */ 0,
        /* flX_0x04      */ 0.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00  */ 5,
        /* nKind_0x02    */ 1,
        /* nReverse_0x03 */ 1,
        /* flX_0x04      */ 0.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00  */ 7,
        /* nKind_0x02    */ 1,
        /* nReverse_0x03 */ 0,
        /* flX_0x04      */ 60.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00  */ 43,
        /* nKind_0x02    */ 1,
        /* nReverse_0x03 */ 1,
        /* flX_0x04      */ 60.0f,
        /* flZ_0x08      */ 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00  */ 0xffff,
        /* nKind_0x02    */ 0,
        /* nReverse_0x03 */ 0,
        /* flX_0x04      */ 0.0f,
        /* flZ_0x08      */ 0.0f,
    },
};
