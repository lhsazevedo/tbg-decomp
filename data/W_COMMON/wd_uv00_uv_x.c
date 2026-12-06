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
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty,
    /* [1] */
    empty, empty, empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_6_1.nj",
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [2] */
    empty, empty, empty, "wd_uv00_FF_wd_uv00_3_2.nj",
    "wd_uv00_FF_wd_uv00_4_2.nj", "wd_uv00_FF_wd_uv00_5_2.nj",
    "wd_uv00_FF_wd_uv00_6_2.nj", "wd_uv00_FF_wd_uv00_7_2.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [3] */
    empty, empty, empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_6_3.nj",
    "wd_uv00_FF_wd_uv00_7_3.nj", empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [4] */
    empty, empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_5_4.nj",
    "wd_uv00_FF_wd_uv00_6_4.nj", "wd_uv00_FF_wd_uv00_7_4.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [5] */
    empty, empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_5_5.nj",
    "wd_uv00_FF_wd_uv00_6_5.nj", empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty,
    /* [6] */
    empty, empty, empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_6_6.nj",
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [7] */
    empty, empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_5_7.nj",
    "wd_uv00_FF_wd_uv00_6_7.nj", empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty,
    /* [8] */
    empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_4_8.nj",
    "wd_uv00_FF_wd_uv00_5_8.nj", empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [9] */
    empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_4_9.nj",
    "wd_uv00_FF_wd_uv00_5_9.nj", empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [10] */
    empty, empty, empty, "wd_uv00_FF_wd_uv00_3_10.nj",
    "wd_uv00_FF_wd_uv00_4_10.nj", "wd_uv00_FF_wd_uv00_5_10.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [11] */
    empty, empty, empty, "wd_uv00_FF_wd_uv00_3_11.nj",
    "wd_uv00_FF_wd_uv00_4_11.nj", "wd_uv00_FF_wd_uv00_5_11.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [12] */
    empty, empty, empty, "wd_uv00_FF_wd_uv00_3_12.nj",
    "wd_uv00_FF_wd_uv00_4_12.nj", "wd_uv00_FF_wd_uv00_5_12.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [13] */
    empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_4_13.nj",
    "wd_uv00_FF_wd_uv00_5_13.nj", empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [14] */
    empty, empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_5_14.nj", empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [15] */
    empty, empty, empty, "wd_uv00_FF_wd_uv00_3_15.nj",
    "wd_uv00_FF_wd_uv00_4_15.nj", "wd_uv00_FF_wd_uv00_5_15.nj",
    "wd_uv00_FF_wd_uv00_6_15.nj", empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty,
    /* [16] */
    empty, empty, empty, "wd_uv00_FF_wd_uv00_3_16.nj",
    "wd_uv00_FF_wd_uv00_4_16.nj", "wd_uv00_FF_wd_uv00_5_16.nj",
    "wd_uv00_FF_wd_uv00_6_16.nj", "wd_uv00_FF_wd_uv00_7_16.nj",
    "wd_uv00_FF_wd_uv00_8_16.nj", empty, empty, empty, empty, empty, empty,
    "wd_uv00_FF_wd_uv00_15_16.nj", "wd_uv00_FF_wd_uv00_16_16.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [17] */
    empty, empty, empty, "wd_uv00_FF_wd_uv00_3_17.nj",
    "wd_uv00_FF_wd_uv00_4_17.nj", empty, empty, empty,
    "wd_uv00_FF_wd_uv00_8_17.nj", "wd_uv00_FF_wd_uv00_9_17.nj",
    "wd_uv00_FF_wd_uv00_10_17.nj", "wd_uv00_FF_wd_uv00_11_17.nj", empty,
    "wd_uv00_FF_wd_uv00_13_17.nj", "wd_uv00_FF_wd_uv00_14_17.nj",
    "wd_uv00_FF_wd_uv00_15_17.nj", "wd_uv00_FF_wd_uv00_16_17.nj",
    "wd_uv00_FF_wd_uv00_17_17.nj", "wd_uv00_FF_wd_uv00_18_17.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [18] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "wd_uv00_FF_wd_uv00_10_18.nj", "wd_uv00_FF_wd_uv00_11_18.nj",
    "wd_uv00_FF_wd_uv00_12_18.nj", "wd_uv00_FF_wd_uv00_13_18.nj", empty, empty,
    "wd_uv00_FF_wd_uv00_16_18.nj", "wd_uv00_FF_wd_uv00_17_18.nj", empty,
    "wd_uv00_FF_wd_uv00_19_18.nj", empty, empty, empty, empty, empty,
    "wd_uv00_FF_wd_uv00_25_18.nj", "wd_uv00_FF_wd_uv00_26_18.nj", empty, empty,
    empty,
    /* [19] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_17_19.nj",
    empty, "wd_uv00_FF_wd_uv00_19_19.nj", empty, empty, empty, empty, empty,
    "wd_uv00_FF_wd_uv00_25_19.nj", "wd_uv00_FF_wd_uv00_26_19.nj",
    "wd_uv00_FF_wd_uv00_27_19.nj", empty, empty,
    /* [20] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_17_20.nj",
    "wd_uv00_FF_wd_uv00_18_20.nj", "wd_uv00_FF_wd_uv00_19_20.nj",
    "wd_uv00_FF_wd_uv00_20_20.nj", "wd_uv00_FF_wd_uv00_21_20.nj",
    "wd_uv00_FF_wd_uv00_22_20.nj", empty, empty, empty,
    "wd_uv00_FF_wd_uv00_26_20.nj", "wd_uv00_FF_wd_uv00_27_20.nj", empty, empty,
    /* [21] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_17_21.nj",
    "wd_uv00_FF_wd_uv00_18_21.nj", "wd_uv00_FF_wd_uv00_19_21.nj",
    "wd_uv00_FF_wd_uv00_20_21.nj", "wd_uv00_FF_wd_uv00_21_21.nj", empty, empty,
    empty, "wd_uv00_FF_wd_uv00_25_21.nj", "wd_uv00_FF_wd_uv00_26_21.nj", empty,
    empty, empty,
    /* [22] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_15_22.nj",
    "wd_uv00_FF_wd_uv00_16_22.nj", "wd_uv00_FF_wd_uv00_17_22.nj",
    "wd_uv00_FF_wd_uv00_18_22.nj", "wd_uv00_FF_wd_uv00_19_22.nj", empty, empty,
    empty, "wd_uv00_FF_wd_uv00_23_22.nj", "wd_uv00_FF_wd_uv00_24_22.nj",
    "wd_uv00_FF_wd_uv00_25_22.nj", empty, empty, empty, empty,
    /* [23] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "wd_uv00_FF_wd_uv00_14_23.nj",
    "wd_uv00_FF_wd_uv00_15_23.nj", "wd_uv00_FF_wd_uv00_16_23.nj",
    "wd_uv00_FF_wd_uv00_17_23.nj", empty, empty, empty, empty,
    "wd_uv00_FF_wd_uv00_22_23.nj", "wd_uv00_FF_wd_uv00_23_23.nj",
    "wd_uv00_FF_wd_uv00_24_23.nj", empty, empty, empty, empty, empty,
    /* [24] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, "wd_uv00_FF_wd_uv00_13_24.nj", "wd_uv00_FF_wd_uv00_14_24.nj",
    "wd_uv00_FF_wd_uv00_15_24.nj", "wd_uv00_FF_wd_uv00_16_24.nj", empty, empty,
    empty, "wd_uv00_FF_wd_uv00_20_24.nj", "wd_uv00_FF_wd_uv00_21_24.nj",
    "wd_uv00_FF_wd_uv00_22_24.nj", "wd_uv00_FF_wd_uv00_23_24.nj", empty, empty,
    empty, empty, empty, empty,
    /* [25] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, "wd_uv00_FF_wd_uv00_12_25.nj", "wd_uv00_FF_wd_uv00_13_25.nj",
    "wd_uv00_FF_wd_uv00_14_25.nj", "wd_uv00_FF_wd_uv00_15_25.nj", empty, empty,
    empty, "wd_uv00_FF_wd_uv00_19_25.nj", "wd_uv00_FF_wd_uv00_20_25.nj", empty,
    empty, empty, empty, empty, empty, empty, empty, empty,
    /* [26] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, "wd_uv00_FF_wd_uv00_12_26.nj", "wd_uv00_FF_wd_uv00_13_26.nj",
    "wd_uv00_FF_wd_uv00_14_26.nj", empty, empty, "wd_uv00_FF_wd_uv00_17_26.nj",
    "wd_uv00_FF_wd_uv00_18_26.nj", "wd_uv00_FF_wd_uv00_19_26.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty,
    /* [27] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "wd_uv00_FF_wd_uv00_11_27.nj", "wd_uv00_FF_wd_uv00_12_27.nj",
    "wd_uv00_FF_wd_uv00_13_27.nj", "wd_uv00_FF_wd_uv00_14_27.nj", empty, empty,
    "wd_uv00_FF_wd_uv00_17_27.nj", empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty,
    /* [28] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "wd_uv00_FF_wd_uv00_14_28.nj", empty, empty,
    "wd_uv00_FF_wd_uv00_17_28.nj", "wd_uv00_FF_wd_uv00_18_28.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [29] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "wd_uv00_FF_wd_uv00_14_29.nj",
    "wd_uv00_FF_wd_uv00_15_29.nj", empty, empty, "wd_uv00_FF_wd_uv00_18_29.nj",
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [30] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_15_30.nj",
    "wd_uv00_FF_wd_uv00_16_30.nj", empty, "wd_uv00_FF_wd_uv00_18_30.nj",
    "wd_uv00_FF_wd_uv00_19_30.nj", empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty,
    /* [31] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_16_31.nj",
    "wd_uv00_FF_wd_uv00_17_31.nj", "wd_uv00_FF_wd_uv00_18_31.nj", empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [32] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, "wd_uv00_FF_wd_uv00_16_32.nj", empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [33] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty,
};

char empty[] = "";
