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
    empty, empty, "sd_road_2_0.nj", "sd_road_3_0.nj", "sd_road_4_0.nj", empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty,
    /* [1] */
    empty, empty, "sd_road_2_1.nj", "sd_road_3_1.nj", "sd_road_4_1.nj",
    "sd_road_5_1.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [2] */
    empty, empty, "sd_road_2_2.nj", "sd_road_3_2.nj", "sd_road_4_2.nj",
    "sd_road_5_2.nj", "sd_road_6_2.nj", "sd_road_7_2.nj", "sd_road_8_2.nj",
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty,
    /* [3] */
    empty, empty, "sd_road_2_3.nj", "sd_road_3_3.nj", empty, "sd_road_5_3.nj",
    "sd_road_6_3.nj", "sd_road_7_3.nj", "sd_road_8_3.nj", "sd_road_9_3.nj",
    empty, "sd_road_11_3.nj", empty, empty, empty, "sd_road_15_3.nj",
    "sd_road_16_3.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [4] */
    empty, empty, empty, empty, empty, empty, "sd_road_6_4.nj",
    "sd_road_7_4.nj", "sd_road_8_4.nj", "sd_road_9_4.nj", "sd_road_10_4.nj",
    "sd_road_11_4.nj", "sd_road_12_4.nj", "sd_road_13_4.nj", "sd_road_14_4.nj",
    "sd_road_15_4.nj", "sd_road_16_4.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [5] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "sd_road_9_5.nj", "sd_road_10_5.nj", "sd_road_11_5.nj", "sd_road_12_5.nj",
    "sd_road_13_5.nj", "sd_road_14_5.nj", "sd_road_15_5.nj", "sd_road_16_5.nj",
    "sd_road_17_5.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty,
    /* [6] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, "sd_road_12_6.nj", "sd_road_13_6.nj", "sd_road_14_6.nj",
    "sd_road_15_6.nj", "sd_road_16_6.nj", "sd_road_17_6.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty,
    /* [7] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "sd_road_15_7.nj", "sd_road_16_7.nj", empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [8] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "sd_road_15_8.nj", "sd_road_16_8.nj", empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [9] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "sd_road_15_9.nj", "sd_road_16_9.nj", empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [10] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "sd_road_14_10.nj", "sd_road_15_10.nj",
    "sd_road_16_10.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [11] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "sd_road_14_11.nj", "sd_road_15_11.nj",
    "sd_road_16_11.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [12] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "sd_road_14_12.nj", "sd_road_15_12.nj",
    "sd_road_16_12.nj", "sd_road_17_12.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [13] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "sd_road_15_13.nj", "sd_road_16_13.nj",
    "sd_road_17_13.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty,
    /* [14] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, "sd_road_16_14.nj", "sd_road_17_14.nj",
    "sd_road_18_14.nj", "sd_road_19_14.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [15] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, "sd_road_16_15.nj", "sd_road_17_15.nj",
    "sd_road_18_15.nj", "sd_road_19_15.nj", "sd_road_20_15.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [16] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, "sd_road_17_16.nj",
    "sd_road_18_16.nj", "sd_road_19_16.nj", "sd_road_20_16.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [17] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, "sd_road_18_17.nj",
    "sd_road_19_17.nj", "sd_road_20_17.nj", "sd_road_21_17.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [18] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, "sd_road_18_18.nj",
    "sd_road_19_18.nj", "sd_road_20_18.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty,
    /* [19] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, "sd_road_19_19.nj",
    "sd_road_20_19.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [20] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, "sd_road_19_20.nj",
    "sd_road_20_20.nj", "sd_road_21_20.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [21] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "sd_road_20_21.nj", "sd_road_21_21.nj", "sd_road_22_21.nj",
    "sd_road_23_21.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty,
    /* [22] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "sd_road_20_22.nj", "sd_road_21_22.nj", "sd_road_22_22.nj",
    "sd_road_23_22.nj", "sd_road_24_22.nj", empty, "sd_road_26_22.nj",
    "sd_road_27_22.nj", empty, empty, empty, empty, empty, empty,
    /* [23] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "sd_road_21_23.nj", "sd_road_22_23.nj", "sd_road_23_23.nj",
    "sd_road_24_23.nj", "sd_road_25_23.nj", "sd_road_26_23.nj", empty, empty,
    empty, empty, empty, empty, empty,
    /* [24] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "sd_road_22_24.nj", "sd_road_23_24.nj", "sd_road_24_24.nj",
    "sd_road_25_24.nj", "sd_road_26_24.nj", "sd_road_27_24.nj", empty, empty,
    empty, empty, empty, empty,
    /* [25] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "sd_road_25_25.nj", "sd_road_26_25.nj",
    "sd_road_27_25.nj", empty, empty, empty, empty, empty, empty,
    /* [26] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "sd_road_25_26.nj", "sd_road_26_26.nj", empty, empty,
    empty, empty, empty, empty, empty,
    /* [27] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, "sd_road_24_27.nj", "sd_road_25_27.nj", "sd_road_26_27.nj",
    empty, empty, empty, empty, empty, empty, empty,
    /* [28] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, "sd_road_24_28.nj", "sd_road_25_28.nj", "sd_road_26_28.nj",
    "sd_road_27_28.nj", "sd_road_28_28.nj", "sd_road_29_28.nj", empty, empty,
    empty, empty,
    /* [29] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "sd_road_25_29.nj", "sd_road_26_29.nj",
    "sd_road_27_29.nj", "sd_road_28_29.nj", "sd_road_29_29.nj",
    "sd_road_30_29.nj", "sd_road_31_29.nj", empty, empty,
    /* [30] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "sd_road_25_30.nj", "sd_road_26_30.nj",
    "sd_road_27_30.nj", "sd_road_28_30.nj", "sd_road_29_30.nj",
    "sd_road_30_30.nj", empty, empty, empty,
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
