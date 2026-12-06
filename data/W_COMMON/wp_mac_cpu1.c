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
    0
};

Uint16 s0[] = {
    TRAFFIC_SPAWN(),
    TRAFFIC_DRIVE(52, TRAFFIC_KMH(50)),
    TRAFFIC_SIGNAL_WAIT(3),
    TRAFFIC_CROSSING_WAIT(7, 418),
    TRAFFIC_DRIVE(53, TRAFFIC_KMH(50)),
    TRAFFIC_DRIVE(54, TRAFFIC_KMH(50)),
    TRAFFIC_CROSSING_WAIT(5, 418),
    TRAFFIC_DRIVE(31, TRAFFIC_KMH(50)),
    TRAFFIC_DRIVE(32, TRAFFIC_KMH(50)),
    TRAFFIC_DRIVE(11, TRAFFIC_KMH(50)),
    TRAFFIC_SIGNAL_WAIT(2),
    TRAFFIC_CROSSING_WAIT(3, 450),
    TRAFFIC_DRIVE(12, TRAFFIC_KMH(50)),
    TRAFFIC_DRIVE(13, TRAFFIC_KMH(50)),
    TRAFFIC_CROSSING_WAIT(2, 450),
    TRAFFIC_DRIVE(14, TRAFFIC_KMH(50)),
    TRAFFIC_END(),
};

TrafficPlacement g0[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x000,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ 0,
        /* progress_0x08  */ 0.0f,
    },
};

TrafficPlacement g1[] = {
    {   /* [0] */
        /* typeCode_0x00  */ 0x008,
        /* threshold_0x02 */ 0,
        /* script_0x04    */ s0,
        /* progress_0x08  */ 0.0f,
    },
    {   /* [1] */
        /* typeCode_0x00  */ 0x008,
        /* threshold_0x02 */ 30,
        /* script_0x04    */ s0,
        /* progress_0x08  */ 0.0f,
    },
    {   /* [2] */
        /* typeCode_0x00  */ 0x008,
        /* threshold_0x02 */ 30,
        /* script_0x04    */ s0,
        /* progress_0x08  */ 0.0f,
    },
    {   /* [3] */
        /* typeCode_0x00  */ 0x008,
        /* threshold_0x02 */ 940,
        /* script_0x04    */ s0,
        /* progress_0x08  */ 0.0f,
    },
    {   /* [4] */
        /* typeCode_0x00  */ 0x008,
        /* threshold_0x02 */ 30,
        /* script_0x04    */ s0,
        /* progress_0x08  */ 0.0f,
    },
    {   /* [5] */
        /* typeCode_0x00  */ 0x008,
        /* threshold_0x02 */ 30,
        /* script_0x04    */ s0,
        /* progress_0x08  */ 0.0f,
    },
    {   /* [6] */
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
