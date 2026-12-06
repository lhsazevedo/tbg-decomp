#include "0289ac_pedestrians.h"

extern PedGroupSpawnSpec g0[];
extern PedGroupSpawnSpec g1[];
extern PedGroupSpawnSpec g2[];
extern PedGroupSpawnSpec g3[];
extern PedGroupSpawnSpec g4[];
extern PedGroupSpawnSpec g5[];

PedGroupDef table[] = {
    {   /* [0] */
        /* id_0x00     */ 0,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [1] */
        /* id_0x00     */ 1,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [2] */
        /* id_0x00     */ 5,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [3] */
        /* id_0x00     */ 6,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [4] */
        /* id_0x00     */ 7,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [5] */
        /* id_0x00     */ 8,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [6] */
        /* id_0x00     */ 9,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [7] */
        /* id_0x00     */ 10,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [8] */
        /* id_0x00     */ 11,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [9] */
        /* id_0x00     */ 13,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [10] */
        /* id_0x00     */ 14,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g1,
    },
    {   /* [11] */
        /* id_0x00     */ 15,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g1,
    },
    {   /* [12] */
        /* id_0x00     */ 16,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g2,
    },
    {   /* [13] */
        /* id_0x00     */ 17,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g2,
    },
    {   /* [14] */
        /* id_0x00     */ 20,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [15] */
        /* id_0x00     */ 21,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [16] */
        /* id_0x00     */ 23,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [17] */
        /* id_0x00     */ 24,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [18] */
        /* id_0x00     */ 92,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g1,
    },
    {   /* [19] */
        /* id_0x00     */ 93,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g1,
    },
    {   /* [20] */
        /* id_0x00     */ 96,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g3,
    },
    {   /* [21] */
        /* id_0x00     */ 97,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g3,
    },
    {   /* [22] */
        /* id_0x00     */ 98,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [23] */
        /* id_0x00     */ 100,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [24] */
        /* id_0x00     */ 101,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [25] */
        /* id_0x00     */ 102,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [26] */
        /* id_0x00     */ 103,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [27] */
        /* id_0x00     */ 104,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [28] */
        /* id_0x00     */ 105,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [29] */
        /* id_0x00     */ 106,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [30] */
        /* id_0x00     */ 107,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [31] */
        /* id_0x00     */ 108,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [32] */
        /* id_0x00     */ 109,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [33] */
        /* id_0x00     */ 116,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [34] */
        /* id_0x00     */ 118,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [35] */
        /* id_0x00     */ 120,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [36] */
        /* id_0x00     */ 122,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [37] */
        /* id_0x00     */ 123,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [38] */
        /* id_0x00     */ 124,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g1,
    },
    {   /* [39] */
        /* id_0x00     */ 126,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g1,
    },
    {   /* [40] */
        /* id_0x00     */ 127,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [41] */
        /* id_0x00     */ 128,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [42] */
        /* id_0x00     */ 129,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [43] */
        /* id_0x00     */ 130,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [44] */
        /* id_0x00     */ 131,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [45] */
        /* id_0x00     */ 132,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [46] */
        /* id_0x00     */ 133,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [47] */
        /* id_0x00     */ 134,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [48] */
        /* id_0x00     */ 135,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [49] */
        /* id_0x00     */ 136,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [50] */
        /* id_0x00     */ 137,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [51] */
        /* id_0x00     */ 138,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [52] */
        /* id_0x00     */ 139,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [53] */
        /* id_0x00     */ 140,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [54] */
        /* id_0x00     */ 141,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [55] */
        /* id_0x00     */ 142,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [56] */
        /* id_0x00     */ 143,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [57] */
        /* id_0x00     */ 144,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [58] */
        /* id_0x00     */ 147,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [59] */
        /* id_0x00     */ 148,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [60] */
        /* id_0x00     */ 149,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [61] */
        /* id_0x00     */ 150,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [62] */
        /* id_0x00     */ 151,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [63] */
        /* id_0x00     */ 155,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [64] */
        /* id_0x00     */ 157,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [65] */
        /* id_0x00     */ 158,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [66] */
        /* id_0x00     */ 159,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [67] */
        /* id_0x00     */ 160,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [68] */
        /* id_0x00     */ 161,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [69] */
        /* id_0x00     */ 162,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [70] */
        /* id_0x00     */ 163,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g4,
    },
    {   /* [71] */
        /* id_0x00     */ 165,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [72] */
        /* id_0x00     */ 166,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [73] */
        /* id_0x00     */ 167,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [74] */
        /* id_0x00     */ 168,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [75] */
        /* id_0x00     */ 169,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [76] */
        /* id_0x00     */ 170,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [77] */
        /* id_0x00     */ 171,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [78] */
        /* id_0x00     */ 172,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [79] */
        /* id_0x00     */ 173,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [80] */
        /* id_0x00     */ 189,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g2,
    },
    {   /* [81] */
        /* id_0x00     */ 190,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g2,
    },
    {   /* [82] */
        /* id_0x00     */ 191,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g5,
    },
    {   /* [83] */
        /* id_0x00     */ 192,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g5,
    },
    {   /* [84] */
        /* id_0x00     */ -1,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ 0,
    },
};

PedGroupSpawnSpec g0[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 40.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 40.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 60.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 60.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 80.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 80.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g1[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  60.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  60.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  90.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  90.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 120.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 120.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 150.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 150.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 180.0f, 0.0f,
    },
    {   /* [13] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 180.0f, 0.0f,
    },
    {   /* [14] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [16] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g2[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  70.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  70.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 140.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 140.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 280.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 280.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 350.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 350.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 420.0f, 0.0f,
    },
    {   /* [13] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 420.0f, 0.0f,
    },
    {   /* [14] */
        /* nKindId_0x00       */ 20,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 490.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 21,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 490.0f, 0.0f,
    },
    {   /* [16] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g3[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 200.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  50.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 190.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  40.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 180.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 170.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  20.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 160.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  10.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 14,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 150.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 19,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g4[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  15.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  15.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  45.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  45.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  60.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  60.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  75.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  75.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  90.0f, 0.0f,
    },
    {   /* [13] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  90.0f, 0.0f,
    },
    {   /* [14] */
        /* nKindId_0x00       */ 51,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 52,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [16] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g5[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  60.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  60.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  90.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  90.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 120.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 120.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 150.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 150.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 180.0f, 0.0f,
    },
    {   /* [13] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 180.0f, 0.0f,
    },
    {   /* [14] */
        /* nKindId_0x00       */ 51,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 52,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [16] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
};
