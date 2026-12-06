#include "0289ac_pedestrians.h"

extern PedGroupSpawnSpec g0[];
extern PedGroupSpawnSpec g1[];
extern PedGroupSpawnSpec g2[];
extern PedGroupSpawnSpec g3[];
extern PedGroupSpawnSpec g4[];
extern PedGroupSpawnSpec g5[];
extern PedGroupSpawnSpec g6[];
extern PedGroupSpawnSpec g7[];
extern PedGroupSpawnSpec g8[];
extern PedGroupSpawnSpec g9[];
extern PedGroupSpawnSpec g10[];
extern PedGroupSpawnSpec g11[];
extern PedGroupSpawnSpec g12[];
extern PedGroupSpawnSpec g13[];
extern PedGroupSpawnSpec g14[];
extern PedGroupSpawnSpec g15[];
extern PedGroupSpawnSpec g16[];
extern PedGroupSpawnSpec g17[];
extern PedGroupSpawnSpec g18[];

PedGroupDef table[] = {
    {   /* [0] */
        /* id_0x00     */ 0,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [1] */
        /* id_0x00     */ 1,
        /* radius_0x04 */ 0.6f,
        /* specs_0x08  */ g1,
    },
    {   /* [2] */
        /* id_0x00     */ 2,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g1,
    },
    {   /* [3] */
        /* id_0x00     */ 3,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g1,
    },
    {   /* [4] */
        /* id_0x00     */ 4,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g0,
    },
    {   /* [5] */
        /* id_0x00     */ 5,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g2,
    },
    {   /* [6] */
        /* id_0x00     */ 6,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g1,
    },
    {   /* [7] */
        /* id_0x00     */ 7,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g1,
    },
    {   /* [8] */
        /* id_0x00     */ 8,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g0,
    },
    {   /* [9] */
        /* id_0x00     */ 9,
        /* radius_0x04 */ 0.9f,
        /* specs_0x08  */ g1,
    },
    {   /* [10] */
        /* id_0x00     */ 10,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g1,
    },
    {   /* [11] */
        /* id_0x00     */ 11,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g1,
    },
    {   /* [12] */
        /* id_0x00     */ 12,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g3,
    },
    {   /* [13] */
        /* id_0x00     */ 13,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g3,
    },
    {   /* [14] */
        /* id_0x00     */ 14,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g3,
    },
    {   /* [15] */
        /* id_0x00     */ 15,
        /* radius_0x04 */ 0.6f,
        /* specs_0x08  */ g4,
    },
    {   /* [16] */
        /* id_0x00     */ 16,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g4,
    },
    {   /* [17] */
        /* id_0x00     */ 17,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g1,
    },
    {   /* [18] */
        /* id_0x00     */ 18,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g1,
    },
    {   /* [19] */
        /* id_0x00     */ 19,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g1,
    },
    {   /* [20] */
        /* id_0x00     */ 20,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g0,
    },
    {   /* [21] */
        /* id_0x00     */ 21,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g0,
    },
    {   /* [22] */
        /* id_0x00     */ 22,
        /* radius_0x04 */ 0.7f,
        /* specs_0x08  */ g0,
    },
    {   /* [23] */
        /* id_0x00     */ 23,
        /* radius_0x04 */ 0.7f,
        /* specs_0x08  */ g0,
    },
    {   /* [24] */
        /* id_0x00     */ 24,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g5,
    },
    {   /* [25] */
        /* id_0x00     */ 25,
        /* radius_0x04 */ 0.6f,
        /* specs_0x08  */ g5,
    },
    {   /* [26] */
        /* id_0x00     */ 26,
        /* radius_0x04 */ 0.6f,
        /* specs_0x08  */ g5,
    },
    {   /* [27] */
        /* id_0x00     */ 27,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g5,
    },
    {   /* [28] */
        /* id_0x00     */ 28,
        /* radius_0x04 */ 0.6f,
        /* specs_0x08  */ g5,
    },
    {   /* [29] */
        /* id_0x00     */ 29,
        /* radius_0x04 */ 0.6f,
        /* specs_0x08  */ g5,
    },
    {   /* [30] */
        /* id_0x00     */ 30,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g6,
    },
    {   /* [31] */
        /* id_0x00     */ 31,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g6,
    },
    {   /* [32] */
        /* id_0x00     */ 32,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g6,
    },
    {   /* [33] */
        /* id_0x00     */ 33,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g6,
    },
    {   /* [34] */
        /* id_0x00     */ 34,
        /* radius_0x04 */ 0.6f,
        /* specs_0x08  */ g6,
    },
    {   /* [35] */
        /* id_0x00     */ 35,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g6,
    },
    {   /* [36] */
        /* id_0x00     */ 36,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g7,
    },
    {   /* [37] */
        /* id_0x00     */ 37,
        /* radius_0x04 */ 0.8f,
        /* specs_0x08  */ g7,
    },
    {   /* [38] */
        /* id_0x00     */ 38,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g7,
    },
    {   /* [39] */
        /* id_0x00     */ 39,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g7,
    },
    {   /* [40] */
        /* id_0x00     */ 40,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g7,
    },
    {   /* [41] */
        /* id_0x00     */ 41,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g7,
    },
    {   /* [42] */
        /* id_0x00     */ 42,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g6,
    },
    {   /* [43] */
        /* id_0x00     */ 43,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g6,
    },
    {   /* [44] */
        /* id_0x00     */ 44,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g6,
    },
    {   /* [45] */
        /* id_0x00     */ 45,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g6,
    },
    {   /* [46] */
        /* id_0x00     */ 46,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g6,
    },
    {   /* [47] */
        /* id_0x00     */ 47,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g6,
    },
    {   /* [48] */
        /* id_0x00     */ 48,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g7,
    },
    {   /* [49] */
        /* id_0x00     */ 49,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g8,
    },
    {   /* [50] */
        /* id_0x00     */ 50,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g6,
    },
    {   /* [51] */
        /* id_0x00     */ 51,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g7,
    },
    {   /* [52] */
        /* id_0x00     */ 52,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g6,
    },
    {   /* [53] */
        /* id_0x00     */ 53,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g8,
    },
    {   /* [54] */
        /* id_0x00     */ 54,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g9,
    },
    {   /* [55] */
        /* id_0x00     */ 55,
        /* radius_0x04 */ 0.7f,
        /* specs_0x08  */ g9,
    },
    {   /* [56] */
        /* id_0x00     */ 56,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g0,
    },
    {   /* [57] */
        /* id_0x00     */ 57,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g2,
    },
    {   /* [58] */
        /* id_0x00     */ 58,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g2,
    },
    {   /* [59] */
        /* id_0x00     */ 59,
        /* radius_0x04 */ 0.9f,
        /* specs_0x08  */ g2,
    },
    {   /* [60] */
        /* id_0x00     */ 60,
        /* radius_0x04 */ 0.1f,
        /* specs_0x08  */ g1,
    },
    {   /* [61] */
        /* id_0x00     */ 61,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g1,
    },
    {   /* [62] */
        /* id_0x00     */ 62,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g1,
    },
    {   /* [63] */
        /* id_0x00     */ 63,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g9,
    },
    {   /* [64] */
        /* id_0x00     */ 64,
        /* radius_0x04 */ 0.6f,
        /* specs_0x08  */ g9,
    },
    {   /* [65] */
        /* id_0x00     */ 65,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g9,
    },
    {   /* [66] */
        /* id_0x00     */ 66,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g10,
    },
    {   /* [67] */
        /* id_0x00     */ 67,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g10,
    },
    {   /* [68] */
        /* id_0x00     */ 68,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g10,
    },
    {   /* [69] */
        /* id_0x00     */ 69,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g10,
    },
    {   /* [70] */
        /* id_0x00     */ 70,
        /* radius_0x04 */ 0.6f,
        /* specs_0x08  */ g10,
    },
    {   /* [71] */
        /* id_0x00     */ 71,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g10,
    },
    {   /* [72] */
        /* id_0x00     */ 72,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g10,
    },
    {   /* [73] */
        /* id_0x00     */ 73,
        /* radius_0x04 */ 0.8f,
        /* specs_0x08  */ g10,
    },
    {   /* [74] */
        /* id_0x00     */ 74,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g10,
    },
    {   /* [75] */
        /* id_0x00     */ 75,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g2,
    },
    {   /* [76] */
        /* id_0x00     */ 76,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g9,
    },
    {   /* [77] */
        /* id_0x00     */ 77,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g9,
    },
    {   /* [78] */
        /* id_0x00     */ 78,
        /* radius_0x04 */ 0.7f,
        /* specs_0x08  */ g0,
    },
    {   /* [79] */
        /* id_0x00     */ 79,
        /* radius_0x04 */ 0.9f,
        /* specs_0x08  */ g0,
    },
    {   /* [80] */
        /* id_0x00     */ 80,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g2,
    },
    {   /* [81] */
        /* id_0x00     */ 81,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g10,
    },
    {   /* [82] */
        /* id_0x00     */ 82,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g9,
    },
    {   /* [83] */
        /* id_0x00     */ 83,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g9,
    },
    {   /* [84] */
        /* id_0x00     */ 84,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g10,
    },
    {   /* [85] */
        /* id_0x00     */ 85,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g10,
    },
    {   /* [86] */
        /* id_0x00     */ 86,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g10,
    },
    {   /* [87] */
        /* id_0x00     */ 87,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g10,
    },
    {   /* [88] */
        /* id_0x00     */ 88,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g2,
    },
    {   /* [89] */
        /* id_0x00     */ 89,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g11,
    },
    {   /* [90] */
        /* id_0x00     */ 90,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g2,
    },
    {   /* [91] */
        /* id_0x00     */ 91,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [92] */
        /* id_0x00     */ 92,
        /* radius_0x04 */ 1.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [93] */
        /* id_0x00     */ 93,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g0,
    },
    {   /* [94] */
        /* id_0x00     */ 94,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g10,
    },
    {   /* [95] */
        /* id_0x00     */ 95,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g10,
    },
    {   /* [96] */
        /* id_0x00     */ 96,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g10,
    },
    {   /* [97] */
        /* id_0x00     */ 97,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g10,
    },
    {   /* [98] */
        /* id_0x00     */ 98,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g2,
    },
    {   /* [99] */
        /* id_0x00     */ 99,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g2,
    },
    {   /* [100] */
        /* id_0x00     */ 100,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g2,
    },
    {   /* [101] */
        /* id_0x00     */ 101,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g2,
    },
    {   /* [102] */
        /* id_0x00     */ 102,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g2,
    },
    {   /* [103] */
        /* id_0x00     */ 103,
        /* radius_0x04 */ 1.5f,
        /* specs_0x08  */ g0,
    },
    {   /* [104] */
        /* id_0x00     */ 104,
        /* radius_0x04 */ 1.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [105] */
        /* id_0x00     */ 105,
        /* radius_0x04 */ 0.8f,
        /* specs_0x08  */ g0,
    },
    {   /* [106] */
        /* id_0x00     */ 106,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g0,
    },
    {   /* [107] */
        /* id_0x00     */ 107,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g0,
    },
    {   /* [108] */
        /* id_0x00     */ 108,
        /* radius_0x04 */ 0.1f,
        /* specs_0x08  */ g0,
    },
    {   /* [109] */
        /* id_0x00     */ 109,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g0,
    },
    {   /* [110] */
        /* id_0x00     */ 110,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g0,
    },
    {   /* [111] */
        /* id_0x00     */ 111,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [112] */
        /* id_0x00     */ 112,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [113] */
        /* id_0x00     */ 113,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [114] */
        /* id_0x00     */ 114,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g0,
    },
    {   /* [115] */
        /* id_0x00     */ 115,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g11,
    },
    {   /* [116] */
        /* id_0x00     */ 116,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g11,
    },
    {   /* [117] */
        /* id_0x00     */ 117,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g10,
    },
    {   /* [118] */
        /* id_0x00     */ 118,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g11,
    },
    {   /* [119] */
        /* id_0x00     */ 119,
        /* radius_0x04 */ 1.0f,
        /* specs_0x08  */ g12,
    },
    {   /* [120] */
        /* id_0x00     */ 120,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g12,
    },
    {   /* [121] */
        /* id_0x00     */ 121,
        /* radius_0x04 */ 1.0f,
        /* specs_0x08  */ g12,
    },
    {   /* [122] */
        /* id_0x00     */ 122,
        /* radius_0x04 */ 1.0f,
        /* specs_0x08  */ g12,
    },
    {   /* [123] */
        /* id_0x00     */ 123,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [124] */
        /* id_0x00     */ 124,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [125] */
        /* id_0x00     */ 125,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [126] */
        /* id_0x00     */ 126,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [127] */
        /* id_0x00     */ 127,
        /* radius_0x04 */ 0.1f,
        /* specs_0x08  */ g13,
    },
    {   /* [128] */
        /* id_0x00     */ 128,
        /* radius_0x04 */ 0.2f,
        /* specs_0x08  */ g13,
    },
    {   /* [129] */
        /* id_0x00     */ 129,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [130] */
        /* id_0x00     */ 130,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g13,
    },
    {   /* [131] */
        /* id_0x00     */ 131,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g12,
    },
    {   /* [132] */
        /* id_0x00     */ 132,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g12,
    },
    {   /* [133] */
        /* id_0x00     */ 133,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [134] */
        /* id_0x00     */ 134,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g14,
    },
    {   /* [135] */
        /* id_0x00     */ 135,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [136] */
        /* id_0x00     */ 136,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [137] */
        /* id_0x00     */ 137,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g12,
    },
    {   /* [138] */
        /* id_0x00     */ 138,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g12,
    },
    {   /* [139] */
        /* id_0x00     */ 139,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g14,
    },
    {   /* [140] */
        /* id_0x00     */ 140,
        /* radius_0x04 */ 1.0f,
        /* specs_0x08  */ g12,
    },
    {   /* [141] */
        /* id_0x00     */ 141,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g15,
    },
    {   /* [142] */
        /* id_0x00     */ 142,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g14,
    },
    {   /* [143] */
        /* id_0x00     */ 143,
        /* radius_0x04 */ 0.6f,
        /* specs_0x08  */ g12,
    },
    {   /* [144] */
        /* id_0x00     */ 144,
        /* radius_0x04 */ 1.0f,
        /* specs_0x08  */ g14,
    },
    {   /* [145] */
        /* id_0x00     */ 145,
        /* radius_0x04 */ 1.5f,
        /* specs_0x08  */ g14,
    },
    {   /* [146] */
        /* id_0x00     */ 146,
        /* radius_0x04 */ 0.8f,
        /* specs_0x08  */ g14,
    },
    {   /* [147] */
        /* id_0x00     */ 170,
        /* radius_0x04 */ 0.7f,
        /* specs_0x08  */ g16,
    },
    {   /* [148] */
        /* id_0x00     */ 171,
        /* radius_0x04 */ 0.7f,
        /* specs_0x08  */ g17,
    },
    {   /* [149] */
        /* id_0x00     */ 172,
        /* radius_0x04 */ 2.0f,
        /* specs_0x08  */ g12,
    },
    {   /* [150] */
        /* id_0x00     */ 173,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g14,
    },
    {   /* [151] */
        /* id_0x00     */ 174,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g12,
    },
    {   /* [152] */
        /* id_0x00     */ 175,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [153] */
        /* id_0x00     */ 176,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [154] */
        /* id_0x00     */ 177,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [155] */
        /* id_0x00     */ 178,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [156] */
        /* id_0x00     */ 179,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [157] */
        /* id_0x00     */ 180,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [158] */
        /* id_0x00     */ 181,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [159] */
        /* id_0x00     */ 182,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [160] */
        /* id_0x00     */ 183,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [161] */
        /* id_0x00     */ 184,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g12,
    },
    {   /* [162] */
        /* id_0x00     */ 185,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [163] */
        /* id_0x00     */ 186,
        /* radius_0x04 */ 0.5f,
        /* specs_0x08  */ g12,
    },
    {   /* [164] */
        /* id_0x00     */ 187,
        /* radius_0x04 */ 0.9f,
        /* specs_0x08  */ g12,
    },
    {   /* [165] */
        /* id_0x00     */ 188,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g12,
    },
    {   /* [166] */
        /* id_0x00     */ 189,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g12,
    },
    {   /* [167] */
        /* id_0x00     */ 190,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g12,
    },
    {   /* [168] */
        /* id_0x00     */ 191,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g12,
    },
    {   /* [169] */
        /* id_0x00     */ 192,
        /* radius_0x04 */ 0.8f,
        /* specs_0x08  */ g18,
    },
    {   /* [170] */
        /* id_0x00     */ 193,
        /* radius_0x04 */ 0.3f,
        /* specs_0x08  */ g18,
    },
    {   /* [171] */
        /* id_0x00     */ 194,
        /* radius_0x04 */ 0.4f,
        /* specs_0x08  */ g12,
    },
    {   /* [172] */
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
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  0.3f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 20.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 20.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 20.3f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 40.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 29,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 40.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 60.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 60.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 80.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 41,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 80.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g1[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  1.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 20.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 30.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  1.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 20.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 48,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 30.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g2[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.3f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  50.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  50.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 100.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 100.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 150.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 41,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 150.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 200.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 200.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 250.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 34,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 250.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 300.0f, 0.0f,
    },
    {   /* [13] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 300.0f, 0.0f,
    },
    {   /* [14] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 350.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 22,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 350.0f, 0.0f,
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
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 20.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 20.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 40.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 40.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 60.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 51,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 60.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 80.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 80.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g4[] = {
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
        /* flX_0x04, flZ_0x08 */  35.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  35.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  70.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  70.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 41,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 140.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 140.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 175.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 34,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 175.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [13] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [14] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 245.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 22,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 245.0f, 0.0f,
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
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  35.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  35.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  70.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  70.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 140.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 22,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 140.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 175.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 175.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [13] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [14] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 245.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 51,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 245.0f, 0.0f,
    },
    {   /* [16] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g6[] = {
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
        /* flX_0x04, flZ_0x08 */ 20.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 20.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 40.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 40.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 60.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 60.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 80.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 48,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 80.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g7[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  15.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  15.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 5,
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
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  45.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  60.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 29,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  60.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 5,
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
        /* nKindId_0x00       */ 2,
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
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 41,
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

PedGroupSpawnSpec g8[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 250.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  50.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 240.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  40.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 230.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 220.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  20.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 34,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  10.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 200.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 2,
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

PedGroupSpawnSpec g9[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */   0.2f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  35.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  35.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  70.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  70.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 51,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 140.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 140.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 175.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 48,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 175.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [13] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [14] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 245.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 29,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 245.0f, 0.0f,
    },
    {   /* [16] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g10[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.3f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  15.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  15.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  15.3f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 34,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  45.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  45.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  60.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 22,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  75.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  75.0f, 0.0f,
    },
    {   /* [13] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  90.0f, 0.0f,
    },
    {   /* [14] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 51,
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

PedGroupSpawnSpec g11[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 250.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  50.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 240.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  40.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 230.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 220.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 48,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  20.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  10.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 200.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 29,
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

PedGroupSpawnSpec g12[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  15.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  15.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 5,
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
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  45.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  60.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 29,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  60.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  75.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  75.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  90.0f, 0.0f,
    },
    {   /* [13] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  90.0f, 0.0f,
    },
    {   /* [14] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 7,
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

PedGroupSpawnSpec g13[] = {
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
        /* flX_0x04, flZ_0x08 */ 20.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 20.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 40.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 40.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 60.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 60.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 80.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 48,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 80.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g14[] = {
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
        /* flX_0x04, flZ_0x08 */  35.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  35.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  70.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  70.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 140.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 22,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 140.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 175.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 175.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [13] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [14] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 245.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 245.0f, 0.0f,
    },
    {   /* [16] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g15[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  35.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  35.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  70.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  70.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 140.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 34,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 140.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 175.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 175.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [13] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 210.0f, 0.0f,
    },
    {   /* [14] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 245.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 245.0f, 0.0f,
    },
    {   /* [16] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g16[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  50.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  50.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 100.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 100.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 150.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 150.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 200.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 41,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 200.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 250.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 250.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 300.0f, 0.0f,
    },
    {   /* [13] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 300.0f, 0.0f,
    },
    {   /* [14] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 350.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 350.0f, 0.0f,
    },
    {   /* [16] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g17[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 20.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 20.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 40.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 40.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 60.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 60.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 80.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 51,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */ 80.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 0xffff,
        /* nKind_0x02         */ 0,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  0.0f, 0.0f,
    },
};

PedGroupSpawnSpec g18[] = {
    {   /* [0] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [1] */
        /* nKindId_0x00       */ 4,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */   0.0f, 0.0f,
    },
    {   /* [2] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  15.0f, 0.0f,
    },
    {   /* [3] */
        /* nKindId_0x00       */ 0,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  15.0f, 0.0f,
    },
    {   /* [4] */
        /* nKindId_0x00       */ 1,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [5] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  30.0f, 0.0f,
    },
    {   /* [6] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  45.0f, 0.0f,
    },
    {   /* [7] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  45.0f, 0.0f,
    },
    {   /* [8] */
        /* nKindId_0x00       */ 8,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  60.0f, 0.0f,
    },
    {   /* [9] */
        /* nKindId_0x00       */ 48,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  60.0f, 0.0f,
    },
    {   /* [10] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  75.0f, 0.0f,
    },
    {   /* [11] */
        /* nKindId_0x00       */ 6,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  75.0f, 0.0f,
    },
    {   /* [12] */
        /* nKindId_0x00       */ 5,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */  90.0f, 0.0f,
    },
    {   /* [13] */
        /* nKindId_0x00       */ 3,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 1,
        /* flX_0x04, flZ_0x08 */  90.0f, 0.0f,
    },
    {   /* [14] */
        /* nKindId_0x00       */ 2,
        /* nKind_0x02         */ 1,
        /* nReverse_0x03      */ 0,
        /* flX_0x04, flZ_0x08 */ 105.0f, 0.0f,
    },
    {   /* [15] */
        /* nKindId_0x00       */ 7,
        /* nKind_0x02         */ 1,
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
