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
    empty, "WD_ROAD_1_0.nj", "WD_ROAD_2_0.nj", "WD_ROAD_3_0.nj",
    "WD_ROAD_4_0.nj", "WD_ROAD_5_0.nj", "WD_ROAD_6_0.nj", "WD_ROAD_7_0.nj",
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    /* [1] */
    empty, "WD_ROAD_1_1.nj", "WD_ROAD_2_1.nj", "WD_ROAD_3_1.nj",
    "WD_ROAD_4_1.nj", "WD_ROAD_5_1.nj", "WD_ROAD_6_1.nj", "WD_ROAD_7_1.nj",
    "WD_ROAD_8_1.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty,
    /* [2] */
    empty, "WD_ROAD_1_2.nj", "WD_ROAD_2_2.nj", "WD_ROAD_3_2.nj",
    "WD_ROAD_4_2.nj", "WD_ROAD_5_2.nj", "WD_ROAD_6_2.nj", "WD_ROAD_7_2.nj",
    "WD_ROAD_8_2.nj", "WD_ROAD_9_2.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty,
    /* [3] */
    empty, empty, empty, "WD_ROAD_3_3.nj", "WD_ROAD_4_3.nj", "WD_ROAD_5_3.nj",
    "WD_ROAD_6_3.nj", "WD_ROAD_7_3.nj", "WD_ROAD_8_3.nj", empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [4] */
    empty, empty, empty, empty, "WD_ROAD_4_4.nj", "WD_ROAD_5_4.nj",
    "WD_ROAD_6_4.nj", "WD_ROAD_7_4.nj", "WD_ROAD_8_4.nj", empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [5] */
    empty, empty, empty, empty, "WD_ROAD_4_5.nj", "WD_ROAD_5_5.nj",
    "WD_ROAD_6_5.nj", "WD_ROAD_7_5.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty,
    /* [6] */
    empty, empty, empty, empty, "WD_ROAD_4_6.nj", "WD_ROAD_5_6.nj",
    "WD_ROAD_6_6.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty,
    /* [7] */
    empty, empty, empty, "WD_ROAD_3_7.nj", "WD_ROAD_4_7.nj", "WD_ROAD_5_7.nj",
    "WD_ROAD_6_7.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty,
    /* [8] */
    empty, empty, empty, "WD_ROAD_3_8.nj", "WD_ROAD_4_8.nj", "WD_ROAD_5_8.nj",
    "WD_ROAD_6_8.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty,
    /* [9] */
    empty, empty, "WD_ROAD_2_9.nj", "WD_ROAD_3_9.nj", "WD_ROAD_4_9.nj",
    "WD_ROAD_5_9.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty,
    /* [10] */
    empty, empty, "WD_ROAD_2_10.nj", "WD_ROAD_3_10.nj", "WD_ROAD_4_10.nj",
    "WD_ROAD_5_10.nj", "WD_ROAD_6_10.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [11] */
    empty, empty, "WD_ROAD_2_11.nj", "WD_ROAD_3_11.nj", "WD_ROAD_4_11.nj",
    "WD_ROAD_5_11.nj", "WD_ROAD_6_11.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [12] */
    empty, empty, "WD_ROAD_2_12.nj", "WD_ROAD_3_12.nj", "WD_ROAD_4_12.nj",
    "WD_ROAD_5_12.nj", "WD_ROAD_6_12.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [13] */
    empty, empty, empty, "WD_ROAD_3_13.nj", "WD_ROAD_4_13.nj",
    "WD_ROAD_5_13.nj", "WD_ROAD_6_13.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [14] */
    empty, empty, "WD_ROAD_2_14.nj", "WD_ROAD_3_14.nj", "WD_ROAD_4_14.nj",
    "WD_ROAD_5_14.nj", "WD_ROAD_6_14.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [15] */
    empty, empty, "WD_ROAD_2_15.nj", "WD_ROAD_3_15.nj", "WD_ROAD_4_15.nj",
    "WD_ROAD_5_15.nj", "WD_ROAD_6_15.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, empty,
    /* [16] */
    empty, empty, "WD_ROAD_2_16.nj", "WD_ROAD_3_16.nj", "WD_ROAD_4_16.nj",
    "WD_ROAD_5_16.nj", "WD_ROAD_6_16.nj", "WD_ROAD_7_16.nj", "WD_ROAD_8_16.nj",
    empty, empty, empty, empty, empty, empty, empty, "WD_ROAD_16_16.nj", empty,
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
    /* [17] */
    empty, empty, empty, "WD_ROAD_3_17.nj", "WD_ROAD_4_17.nj",
    "WD_ROAD_5_17.nj", empty, empty, "WD_ROAD_8_17.nj", "WD_ROAD_9_17.nj",
    "WD_ROAD_10_17.nj", "WD_ROAD_11_17.nj", empty, "WD_ROAD_13_17.nj",
    "WD_ROAD_14_17.nj", "WD_ROAD_15_17.nj", "WD_ROAD_16_17.nj",
    "WD_ROAD_17_17.nj", "WD_ROAD_18_17.nj", empty, empty, empty, empty, empty,
    empty, empty, "WD_ROAD_26_17.nj", "WD_ROAD_27_17.nj", "WD_ROAD_28_17.nj",
    "WD_ROAD_29_17.nj",
    /* [18] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "WD_ROAD_10_18.nj", "WD_ROAD_11_18.nj", "WD_ROAD_12_18.nj",
    "WD_ROAD_13_18.nj", "WD_ROAD_14_18.nj", "WD_ROAD_15_18.nj",
    "WD_ROAD_16_18.nj", "WD_ROAD_17_18.nj", empty, "WD_ROAD_19_18.nj",
    "WD_ROAD_20_18.nj", empty, empty, empty, empty, "WD_ROAD_25_18.nj",
    "WD_ROAD_26_18.nj", "WD_ROAD_27_18.nj", "WD_ROAD_28_18.nj",
    "WD_ROAD_29_18.nj",
    /* [19] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "WD_ROAD_9_19.nj", "WD_ROAD_10_19.nj", empty, empty, "WD_ROAD_13_19.nj",
    "WD_ROAD_14_19.nj", empty, "WD_ROAD_16_19.nj", "WD_ROAD_17_19.nj",
    "WD_ROAD_18_19.nj", "WD_ROAD_19_19.nj", "WD_ROAD_20_19.nj", empty, empty,
    empty, "WD_ROAD_24_19.nj", "WD_ROAD_25_19.nj", "WD_ROAD_26_19.nj",
    "WD_ROAD_27_19.nj", "WD_ROAD_28_19.nj", "WD_ROAD_29_19.nj",
    /* [20] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, empty, "WD_ROAD_17_20.nj",
    "WD_ROAD_18_20.nj", "WD_ROAD_19_20.nj", "WD_ROAD_20_20.nj",
    "WD_ROAD_21_20.nj", "WD_ROAD_22_20.nj", "WD_ROAD_23_20.nj",
    "WD_ROAD_24_20.nj", "WD_ROAD_25_20.nj", "WD_ROAD_26_20.nj",
    "WD_ROAD_27_20.nj", "WD_ROAD_28_20.nj", "WD_ROAD_29_20.nj",
    /* [21] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "WD_ROAD_15_21.nj", "WD_ROAD_16_21.nj",
    "WD_ROAD_17_21.nj", "WD_ROAD_18_21.nj", "WD_ROAD_19_21.nj", empty,
    "WD_ROAD_21_21.nj", "WD_ROAD_22_21.nj", "WD_ROAD_23_21.nj",
    "WD_ROAD_24_21.nj", "WD_ROAD_25_21.nj", "WD_ROAD_26_21.nj",
    "WD_ROAD_27_21.nj", "WD_ROAD_28_21.nj", "WD_ROAD_29_21.nj",
    /* [22] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "WD_ROAD_14_22.nj", "WD_ROAD_15_22.nj",
    "WD_ROAD_16_22.nj", "WD_ROAD_17_22.nj", "WD_ROAD_18_22.nj",
    "WD_ROAD_19_22.nj", empty, empty, "WD_ROAD_22_22.nj", "WD_ROAD_23_22.nj",
    "WD_ROAD_24_22.nj", "WD_ROAD_25_22.nj", "WD_ROAD_26_22.nj", empty,
    "WD_ROAD_28_22.nj", empty,
    /* [23] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, "WD_ROAD_12_23.nj", "WD_ROAD_13_23.nj", "WD_ROAD_14_23.nj",
    "WD_ROAD_15_23.nj", "WD_ROAD_16_23.nj", "WD_ROAD_17_23.nj",
    "WD_ROAD_18_23.nj", "WD_ROAD_19_23.nj", "WD_ROAD_20_23.nj", empty,
    "WD_ROAD_22_23.nj", "WD_ROAD_23_23.nj", "WD_ROAD_24_23.nj", empty, empty,
    empty, empty, empty,
    /* [24] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, "WD_ROAD_12_24.nj", "WD_ROAD_13_24.nj", "WD_ROAD_14_24.nj",
    "WD_ROAD_15_24.nj", "WD_ROAD_16_24.nj", "WD_ROAD_17_24.nj",
    "WD_ROAD_18_24.nj", "WD_ROAD_19_24.nj", "WD_ROAD_20_24.nj",
    "WD_ROAD_21_24.nj", "WD_ROAD_22_24.nj", "WD_ROAD_23_24.nj",
    "WD_ROAD_24_24.nj", "WD_ROAD_25_24.nj", empty, empty, empty, empty,
    /* [25] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "WD_ROAD_11_25.nj", "WD_ROAD_12_25.nj", "WD_ROAD_13_25.nj",
    "WD_ROAD_14_25.nj", "WD_ROAD_15_25.nj", "WD_ROAD_16_25.nj",
    "WD_ROAD_17_25.nj", "WD_ROAD_18_25.nj", "WD_ROAD_19_25.nj",
    "WD_ROAD_20_25.nj", empty, "WD_ROAD_22_25.nj", "WD_ROAD_23_25.nj",
    "WD_ROAD_24_25.nj", "WD_ROAD_25_25.nj", empty, empty, empty, empty,
    /* [26] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    "WD_ROAD_11_26.nj", "WD_ROAD_12_26.nj", "WD_ROAD_13_26.nj",
    "WD_ROAD_14_26.nj", "WD_ROAD_15_26.nj", "WD_ROAD_16_26.nj",
    "WD_ROAD_17_26.nj", "WD_ROAD_18_26.nj", "WD_ROAD_19_26.nj", empty, empty,
    "WD_ROAD_22_26.nj", "WD_ROAD_23_26.nj", "WD_ROAD_24_26.nj",
    "WD_ROAD_25_26.nj", empty, empty, empty, empty,
    /* [27] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, "WD_ROAD_12_27.nj", "WD_ROAD_13_27.nj", "WD_ROAD_14_27.nj",
    "WD_ROAD_15_27.nj", "WD_ROAD_16_27.nj", "WD_ROAD_17_27.nj",
    "WD_ROAD_18_27.nj", "WD_ROAD_19_27.nj", "WD_ROAD_20_27.nj", empty, empty,
    "WD_ROAD_23_27.nj", empty, empty, empty, empty, empty, empty,
    /* [28] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, "WD_ROAD_12_28.nj", "WD_ROAD_13_28.nj", "WD_ROAD_14_28.nj",
    "WD_ROAD_15_28.nj", "WD_ROAD_16_28.nj", "WD_ROAD_17_28.nj",
    "WD_ROAD_18_28.nj", "WD_ROAD_19_28.nj", "WD_ROAD_20_28.nj",
    "WD_ROAD_21_28.nj", empty, empty, empty, empty, empty, empty, empty, empty,
    /* [29] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "WD_ROAD_14_29.nj", "WD_ROAD_15_29.nj",
    "WD_ROAD_16_29.nj", "WD_ROAD_17_29.nj", "WD_ROAD_18_29.nj",
    "WD_ROAD_19_29.nj", "WD_ROAD_20_29.nj", empty, empty, empty, empty, empty,
    empty, empty, empty, empty,
    /* [30] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, "WD_ROAD_14_30.nj", "WD_ROAD_15_30.nj",
    "WD_ROAD_16_30.nj", "WD_ROAD_17_30.nj", "WD_ROAD_18_30.nj",
    "WD_ROAD_19_30.nj", "WD_ROAD_20_30.nj", "WD_ROAD_21_30.nj", empty, empty,
    empty, empty, empty, empty, empty, empty,
    /* [31] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "WD_ROAD_15_31.nj", "WD_ROAD_16_31.nj",
    "WD_ROAD_17_31.nj", "WD_ROAD_18_31.nj", "WD_ROAD_19_31.nj",
    "WD_ROAD_20_31.nj", "WD_ROAD_21_31.nj", empty, empty, empty, empty, empty,
    empty, empty, empty,
    /* [32] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, "WD_ROAD_15_32.nj", "WD_ROAD_16_32.nj",
    "WD_ROAD_17_32.nj", "WD_ROAD_18_32.nj", empty, "WD_ROAD_20_32.nj", empty,
    empty, empty, empty, empty, empty, empty, empty, empty,
    /* [33] */
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty, empty, empty, empty, empty, "WD_ROAD_16_33.nj", "WD_ROAD_17_33.nj",
    empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty,
    empty,
};

char empty[] = "";
