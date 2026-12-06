#include "02171c_tile_stream.h"

extern char *models[];
extern char empty[];

TileLayer layer = {
    /* width, height        */     30,     34,
    /* tileSizeX, tileSizeZ */ 150.0f, 150.0f,
    /* models               */ models,
};

char *models[30 * 34] = {
    /* [0] */
    "wn_machi_0_0.nj", empty, empty, empty, empty, empty, "wn_machi_6_0.nj",
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [1] */
    empty, empty, empty, "wn_machi_3_1.nj", "wn_machi_4_1.nj",
    "wn_machi_5_1.nj", "wn_machi_6_1.nj", "wn_machi_7_1.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [2] */
    empty, empty, empty, "wn_machi_3_2.nj", "wn_machi_4_2.nj",
    "wn_machi_5_2.nj", "wn_machi_6_2.nj", "wn_machi_7_2.nj", "wn_machi_8_2.nj",
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [3] */
    empty, empty, empty, empty, empty, empty, "wn_machi_6_3.nj",
    "wn_machi_7_3.nj", "wn_machi_8_3.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [4] */
    empty, empty, empty, empty, empty, "wn_machi_5_4.nj", "wn_machi_6_4.nj",
    "wn_machi_7_4.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty,
    /* [5] */
    empty, empty, empty, empty, empty, "wn_machi_5_5.nj", "wn_machi_6_5.nj",
    "wn_machi_7_5.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty,
    /* [6] */
    empty, empty, empty, empty, "wn_machi_4_6.nj", "wn_machi_5_6.nj",
    "wn_machi_6_6.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty,
    /* [7] */
    empty, empty, empty, empty, "wn_machi_4_7.nj", "wn_machi_5_7.nj",
    "wn_machi_6_7.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty,
    /* [8] */
    empty, empty, empty, empty, "wn_machi_4_8.nj", "wn_machi_5_8.nj",
    "wn_machi_6_8.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty,
    /* [9] */
    empty, empty, empty, "wn_machi_3_9.nj", "wn_machi_4_9.nj",
    "wn_machi_5_9.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [10] */
    empty, empty, empty, "wn_machi_3_10.nj", "wn_machi_4_10.nj",
    "wn_machi_5_10.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [11] */
    empty, empty, empty, "wn_machi_3_11.nj", "wn_machi_4_11.nj",
    "wn_machi_5_11.nj", "wn_machi_6_11.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [12] */
    empty, empty, empty, "wn_machi_3_12.nj", "wn_machi_4_12.nj",
    "wn_machi_5_12.nj", "wn_machi_6_12.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [13] */
    empty, empty, empty, empty, "wn_machi_4_13.nj", "wn_machi_5_13.nj", empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [14] */
    empty, empty, "wn_machi_2_14.nj", "wn_machi_3_14.nj", "wn_machi_4_14.nj",
    "wn_machi_5_14.nj", "wn_machi_6_14.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [15] */
    empty, empty, "wn_machi_2_15.nj", "wn_machi_3_15.nj", "wn_machi_4_15.nj",
    "wn_machi_5_15.nj", "wn_machi_6_15.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [16] */
    empty, empty, "wn_machi_2_16.nj", "wn_machi_3_16.nj", "wn_machi_4_16.nj",
    "wn_machi_5_16.nj", "wn_machi_6_16.nj", "wn_machi_7_16.nj",
    "wn_machi_8_16.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty,
    /* [17] */
    empty, empty, empty, "wn_machi_3_17.nj", "wn_machi_4_17.nj", empty, empty,
    empty, "wn_machi_8_17.nj", "wn_machi_9_17.nj", "wn_machi_10_17.nj",
    "wn_machi_11_17.nj", empty, "wn_machi_13_17.nj", "wn_machi_14_17.nj",
    "wn_machi_15_17.nj", "wn_machi_16_17.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, "wn_machi_25_17.nj", "wn_machi_26_17.nj", empty, empty,
    empty,
    /* [18] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "wn_machi_10_18.nj", "wn_machi_11_18.nj", "wn_machi_12_18.nj",
    "wn_machi_13_18.nj", empty, empty, "wn_machi_16_18.nj", "wn_machi_17_18.nj",
    empty, empty, empty, empty, empty, empty, empty, "wn_machi_25_18.nj",
    "wn_machi_26_18.nj", "wn_machi_27_18.nj", empty, empty,
    /* [19] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, "wn_machi_17_19.nj",
    "wn_machi_18_19.nj", empty, empty, empty, empty, empty, empty,
    "wn_machi_25_19.nj", "wn_machi_26_19.nj", "wn_machi_27_19.nj",
    "wn_machi_28_19.nj", empty,
    /* [20] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, "wn_machi_17_20.nj",
    "wn_machi_18_20.nj", "wn_machi_19_20.nj", empty, empty, empty, empty, empty,
    "wn_machi_25_20.nj", "wn_machi_26_20.nj", "wn_machi_27_20.nj",
    "wn_machi_28_20.nj", empty,
    /* [21] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, "wn_machi_17_21.nj",
    "wn_machi_18_21.nj", empty, empty, empty, empty, "wn_machi_23_21.nj",
    "wn_machi_24_21.nj", "wn_machi_25_21.nj", "wn_machi_26_21.nj",
    "wn_machi_27_21.nj", "wn_machi_28_21.nj", empty,
    /* [22] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "wn_machi_15_22.nj", "wn_machi_16_22.nj",
    "wn_machi_17_22.nj", "wn_machi_18_22.nj", empty, empty, "wn_machi_21_22.nj",
    empty, "wn_machi_23_22.nj", "wn_machi_24_22.nj", "wn_machi_25_22.nj",
    "wn_machi_26_22.nj", "wn_machi_27_22.nj", "wn_machi_28_22.nj", empty,
    /* [23] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, "wn_machi_13_23.nj", "wn_machi_14_23.nj", "wn_machi_15_23.nj",
    "wn_machi_16_23.nj", empty, empty, empty, "wn_machi_20_23.nj", empty,
    "wn_machi_22_23.nj", "wn_machi_23_23.nj", "wn_machi_24_23.nj", empty, empty,
    empty, empty, empty,
    /* [24] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, "wn_machi_13_24.nj", "wn_machi_14_24.nj", empty,
    "wn_machi_16_24.nj", empty, empty, empty, "wn_machi_20_24.nj",
    "wn_machi_21_24.nj", "wn_machi_22_24.nj", empty, empty, empty, empty, empty,
    empty, empty,
    /* [25] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, "wn_machi_12_25.nj", "wn_machi_13_25.nj", "wn_machi_14_25.nj", empty,
    "wn_machi_16_25.nj", "wn_machi_17_25.nj", "wn_machi_18_25.nj",
    "wn_machi_19_25.nj", "wn_machi_20_25.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty,
    /* [26] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, "wn_machi_12_26.nj", "wn_machi_13_26.nj", "wn_machi_14_26.nj", empty,
    "wn_machi_16_26.nj", "wn_machi_17_26.nj", "wn_machi_18_26.nj",
    "wn_machi_19_26.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty,
    /* [27] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, "wn_machi_13_27.nj", "wn_machi_14_27.nj", "wn_machi_15_27.nj",
    "wn_machi_16_27.nj", "wn_machi_17_27.nj", "wn_machi_18_27.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [28] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, "wn_machi_13_28.nj", "wn_machi_14_28.nj", "wn_machi_15_28.nj",
    "wn_machi_16_28.nj", "wn_machi_17_28.nj", "wn_machi_18_28.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [29] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "wn_machi_14_29.nj", "wn_machi_15_29.nj",
    "wn_machi_16_29.nj", "wn_machi_17_29.nj", "wn_machi_18_29.nj",
    "wn_machi_19_29.nj", "wn_machi_20_29.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty,
    /* [30] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "wn_machi_14_30.nj", "wn_machi_15_30.nj",
    "wn_machi_16_30.nj", "wn_machi_17_30.nj", "wn_machi_18_30.nj",
    "wn_machi_19_30.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty,
    /* [31] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "wn_machi_15_31.nj", "wn_machi_16_31.nj",
    "wn_machi_17_31.nj", "wn_machi_18_31.nj", "wn_machi_19_31.nj",
    "wn_machi_20_31.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [32] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, "wn_machi_16_32.nj", "wn_machi_17_32.nj",
    "wn_machi_18_32.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty,
    /* [33] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty,
};

char empty[] = "";
