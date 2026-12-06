#include "02171c_tile_stream.h"

extern char *models[];
extern char empty[];

TileLayer layer = {
    /* width, height        */     34,     34,
    /* tileSizeX, tileSizeZ */ 150.0f, 150.0f,
    /* models               */ models,
};

char *models[34 * 34] = {
    /* [0] */
    empty, empty, empty, "sn_machi_3_0.nj", "sn_machi_4_0.nj",
    "sn_machi_5_0.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [1] */
    empty, "sn_machi_1_1.nj", "sn_machi_2_1.nj", "sn_machi_3_1.nj",
    "sn_machi_4_1.nj", "sn_machi_5_1.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [2] */
    empty, empty, "sn_machi_2_2.nj", "sn_machi_3_2.nj", "sn_machi_4_2.nj",
    "sn_machi_5_2.nj", "sn_machi_6_2.nj", "sn_machi_7_2.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty,
    /* [3] */
    empty, empty, "sn_machi_2_3.nj", "sn_machi_3_3.nj", empty, empty,
    "sn_machi_6_3.nj", "sn_machi_7_3.nj", "sn_machi_8_3.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [4] */
    empty, empty, empty, empty, empty, empty, empty, "sn_machi_7_4.nj",
    "sn_machi_8_4.nj", "sn_machi_9_4.nj", "sn_machi_10_4.nj",
    "sn_machi_11_4.nj", "sn_machi_12_4.nj", "sn_machi_13_4.nj", empty,
    "sn_machi_15_4.nj", "sn_machi_16_4.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [5] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "sn_machi_9_5.nj", empty, "sn_machi_11_5.nj", "sn_machi_12_5.nj",
    "sn_machi_13_5.nj", "sn_machi_14_5.nj", "sn_machi_15_5.nj",
    "sn_machi_16_5.nj", "sn_machi_17_5.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [6] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, "sn_machi_13_6.nj", empty, "sn_machi_15_6.nj",
    "sn_machi_16_6.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [7] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "sn_machi_15_7.nj", "sn_machi_16_7.nj", empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [8] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "sn_machi_15_8.nj", "sn_machi_16_8.nj", empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [9] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "sn_machi_15_9.nj", "sn_machi_16_9.nj", empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [10] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "sn_machi_14_10.nj", "sn_machi_15_10.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [11] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "sn_machi_15_11.nj", "sn_machi_16_11.nj", empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [12] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "sn_machi_15_12.nj", "sn_machi_16_12.nj",
    "sn_machi_17_12.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty,
    /* [13] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "sn_machi_15_13.nj", "sn_machi_16_13.nj",
    "sn_machi_17_13.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty,
    /* [14] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, "sn_machi_16_14.nj", "sn_machi_17_14.nj",
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [15] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, "sn_machi_17_15.nj",
    "sn_machi_18_15.nj", "sn_machi_19_15.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [16] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "sn_machi_15_16.nj", "sn_machi_16_16.nj",
    "sn_machi_17_16.nj", "sn_machi_18_16.nj", "sn_machi_19_16.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [17] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, "sn_machi_16_17.nj", empty,
    "sn_machi_18_17.nj", "sn_machi_19_17.nj", "sn_machi_20_17.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [18] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, "sn_machi_17_18.nj", empty,
    "sn_machi_19_18.nj", "sn_machi_20_18.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty,
    /* [19] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, "sn_machi_19_19.nj",
    "sn_machi_20_19.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [20] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, "sn_machi_19_20.nj",
    "sn_machi_20_20.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [21] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "sn_machi_20_21.nj", "sn_machi_21_21.nj", "sn_machi_22_21.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [22] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "sn_machi_20_22.nj", "sn_machi_21_22.nj", "sn_machi_22_22.nj",
    "sn_machi_23_22.nj", "sn_machi_24_22.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty,
    /* [23] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "sn_machi_22_23.nj", "sn_machi_23_23.nj", "sn_machi_24_23.nj",
    "sn_machi_25_23.nj", "sn_machi_26_23.nj", "sn_machi_27_23.nj", empty, empty,
    empty, empty, empty, empty,
    /* [24] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "sn_machi_22_24.nj", empty, "sn_machi_24_24.nj", "sn_machi_25_24.nj",
    "sn_machi_26_24.nj", "sn_machi_27_24.nj", empty, empty, empty, empty, empty,
    empty,
    /* [25] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "sn_machi_25_25.nj", "sn_machi_26_25.nj",
    "sn_machi_27_25.nj", "sn_machi_28_25.nj", empty, empty, empty, empty, empty,
    /* [26] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "sn_machi_25_26.nj", "sn_machi_26_26.nj", empty, empty,
    empty, empty, empty, empty, empty,
    /* [27] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, "sn_machi_24_27.nj", "sn_machi_25_27.nj", "sn_machi_26_27.nj",
    empty, empty, empty, empty, empty, empty, empty,
    /* [28] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, "sn_machi_24_28.nj", "sn_machi_25_28.nj", "sn_machi_26_28.nj",
    "sn_machi_27_28.nj", "sn_machi_28_28.nj", empty, empty, empty, empty, empty,
    /* [29] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "sn_machi_25_29.nj", "sn_machi_26_29.nj",
    "sn_machi_27_29.nj", "sn_machi_28_29.nj", "sn_machi_29_29.nj",
    "sn_machi_30_29.nj", empty, empty, empty,
    /* [30] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "sn_machi_25_30.nj", "sn_machi_26_30.nj", empty,
    "sn_machi_28_30.nj", "sn_machi_29_30.nj", "sn_machi_30_30.nj", empty, empty,
    empty,
    /* [31] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [32] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [33] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
};

char empty[] = "";
