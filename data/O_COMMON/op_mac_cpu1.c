#include "026710_traffic.h"

extern Uint16 s0[];
extern TrafficPlacement g0[];
extern TrafficPlacement g1[];
extern TrafficPlacement g2[];
extern TrafficPlacement g3[];
extern TrafficPlacement g4[];
extern TrafficPlacement g5[];
extern TrafficPlacement g6[];
extern TrafficPlacement g7[];
extern TrafficPlacement g8[];
extern TrafficPlacement g9[];
extern TrafficPlacement g10[];
extern TrafficPlacement g11[];
extern TrafficPlacement g12[];
extern TrafficPlacement g13[];
extern TrafficPlacement g14[];
extern TrafficPlacement g15[];
extern TrafficPlacement g16[];
extern TrafficPlacement g17[];
extern TrafficPlacement g18[];
extern TrafficPlacement g19[];
extern TrafficPlacement g20[];
extern TrafficPlacement g21[];
extern TrafficPlacement g22[];
extern TrafficPlacement g23[];
extern TrafficPlacement g24[];
extern TrafficPlacement g25[];
extern TrafficPlacement g26[];
extern TrafficPlacement g27[];
extern TrafficPlacement g28[];
extern TrafficPlacement g29[];
extern TrafficPlacement g30[];
extern TrafficPlacement g31[];
extern TrafficPlacement g32[];
extern TrafficPlacement g33[];
extern TrafficPlacement g34[];
extern TrafficPlacement g35[];
extern TrafficPlacement g36[];
extern TrafficPlacement g37[];
extern TrafficPlacement g38[];
extern TrafficPlacement g39[];
extern TrafficPlacement g40[];
extern TrafficPlacement g41[];
extern TrafficPlacement g42[];
extern TrafficPlacement g43[];
extern TrafficPlacement g44[];
extern TrafficPlacement g45[];
extern TrafficPlacement g46[];
extern TrafficPlacement g47[];
extern TrafficPlacement g48[];
extern TrafficPlacement g49[];

TrafficPlacement *table[] = {
    g0,
    g1,
    g2,
    g3,
    g4,
    g5,
    g6,
    g7,
    g8,
    g9,
    g10,
    g11,
    g12,
    g13,
    g14,
    g15,
    g16,
    g17,
    g18,
    g19,
    g20,
    g21,
    g22,
    g23,
    g24,
    g25,
    g26,
    g27,
    g28,
    g29,
    g30,
    g31,
    g32,
    g33,
    g34,
    g35,
    g36,
    g37,
    g38,
    g39,
    g40,
    g41,
    g42,
    g43,
    g44,
    g45,
    g46,
    g47,
    g48,
    g49,
    0
};

Uint16 s0[] = {
    TRAFFIC_SPAWN(),
    TRAFFIC_DRIVE(249, TRAFFIC_KMH(30)),
    TRAFFIC_TURN_LEFT(314, 319),
    TRAFFIC_MERGE_WAIT(320),
    TRAFFIC_DRIVE(250, TRAFFIC_KMH(20)),
    TRAFFIC_DRIVE(242, TRAFFIC_KMH(40)),
    TRAFFIC_DRIVE(252, TRAFFIC_KMH(40)),
    TRAFFIC_CROSSING_WAIT(36, 311),
    TRAFFIC_DRIVE(253, TRAFFIC_KMH(40)),
    TRAFFIC_DRIVE(263, TRAFFIC_KMH(40)),
    TRAFFIC_DRIVE(264, TRAFFIC_KMH(40)),
    TRAFFIC_SIGNAL_WAIT(23),
    TRAFFIC_CROSSING_WAIT(37, 295),
    TRAFFIC_DRIVE(772, TRAFFIC_KMH(40)),
    TRAFFIC_DRIVE(274, TRAFFIC_KMH(40)),
    TRAFFIC_DRIVE(275, TRAFFIC_KMH(40)),
    TRAFFIC_TURN_RIGHT(290, 288),
    TRAFFIC_SIGNAL_WAIT(25),
    TRAFFIC_CROSSING_WAIT(39, 289),
    TRAFFIC_DRIVE(285, TRAFFIC_KMH(30)),
    TRAFFIC_DRIVE(288, TRAFFIC_KMH(25)),
    TRAFFIC_MERGE_WAIT(283),
    TRAFFIC_DRIVE(289, TRAFFIC_KMH(20)),
    TRAFFIC_DRIVE(290, TRAFFIC_KMH(30)),
    TRAFFIC_END(),
};

TrafficPlacement g0[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 1,
        /* script_0x04    */ s0,
        /* progress_0x08  */ 0.0f,
    },
    {   /* [1] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g1[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g2[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g3[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g4[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g5[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g6[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g7[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g8[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g9[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g10[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g11[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g12[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g13[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 1,
        /* script_0x04    */ s0,
        /* progress_0x08  */ 0.0f,
    },
    {   /* [1] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g14[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g15[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g16[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g17[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g18[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g19[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g20[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g21[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g22[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g23[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g24[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g25[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g26[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g27[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g28[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g29[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g30[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g31[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g32[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g33[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g34[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g35[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g36[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g37[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g38[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g39[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g40[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g41[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g42[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g43[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g44[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g45[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g46[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g47[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g48[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g49[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};
