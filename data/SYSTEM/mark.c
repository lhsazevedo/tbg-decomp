#include <stddef.h>
#include "014f54_sprite.h"

struct mark {
    int table[126];
    /* A blank slot is a 4-word record of -1: no list. */
    int blank0[4];
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g1;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g2;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g3;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g4;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g5;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g6;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g7;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g8;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g9;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g10;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g11;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g12;
    struct { ResourceGroupSpriteEntry sprites[7]; int end; } g13;
    struct { ResourceGroupSpriteEntry sprites[7]; int end; } g14;
    struct { ResourceGroupSpriteEntry sprites[7]; int end; } g15;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g16;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g17;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g18;
    struct { ResourceGroupSpriteEntry sprites[7]; int end; } g19;
    struct { ResourceGroupSpriteEntry sprites[7]; int end; } g20;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g21;
    struct { ResourceGroupSpriteEntry sprites[7]; int end; } g22;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g23;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g24;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g25;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g26;
    struct { ResourceGroupSpriteEntry sprites[15]; int end; } g27;
    struct { ResourceGroupSpriteEntry sprites[7]; int end; } g28;
    struct { ResourceGroupSpriteEntry sprites[7]; int end; } g29;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g30;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g31;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g32;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g33;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g34;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g35;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g36;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g37;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g38;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g39;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g40;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g41;
    int blank42[4];
    int blank43[4];
    int blank44[4];
    int blank45[4];
    int blank46[4];
    int blank47[4];
    int blank48[4];
    int blank49[4];
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g50;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g51;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g52;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g53;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g54;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g55;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g56;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g57;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g58;
    int blank59[4];
    int blank60[4];
    int blank61[4];
    int blank62[4];
    int blank63[4];
    int blank64[4];
    int blank65[4];
    int blank66[4];
    int blank67[4];
    int blank68[4];
    int blank69[4];
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g70;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g71;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g72;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g73;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g74;
    int blank75[4];
    int blank76[4];
    int blank77[4];
    int blank78[4];
    int blank79[4];
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g80;
    int blank81[4];
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g82;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g83;
    struct { ResourceGroupSpriteEntry sprites[2]; int end; } g84;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g85;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g86;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g87;
    struct { ResourceGroupSpriteEntry sprites[2]; int end; } g88;
    struct { ResourceGroupSpriteEntry sprites[2]; int end; } g89;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g90;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g91;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g92;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g93;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g94;
    struct { ResourceGroupSpriteEntry sprites[2]; int end; } g95;
    struct { ResourceGroupSpriteEntry sprites[2]; int end; } g96;
    struct { ResourceGroupSpriteEntry sprites[2]; int end; } g97;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g98;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g99;
    struct { ResourceGroupSpriteEntry sprites[4]; int end; } g100;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g101;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g102;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g103;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g104;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g105;
    struct { ResourceGroupSpriteEntry sprites[2]; int end; } g106;
    struct { ResourceGroupSpriteEntry sprites[2]; int end; } g107;
    struct { ResourceGroupSpriteEntry sprites[2]; int end; } g108;
    struct { ResourceGroupSpriteEntry sprites[2]; int end; } g109;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g110;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g111;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g112;
    struct { ResourceGroupSpriteEntry sprites[4]; int end; } g113;
    struct { ResourceGroupSpriteEntry sprites[4]; int end; } g114;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g115;
    struct { ResourceGroupSpriteEntry sprites[44]; int end; } g116;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g117;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g118;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g119;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g120;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g121;
    struct { ResourceGroupSpriteEntry sprites[2]; int end; } g122;
    struct { ResourceGroupSpriteEntry sprites[11]; int end; } g123;
    struct { ResourceGroupSpriteEntry sprites[16]; int end; } g124;
};

struct mark mark = {
    {
        /* [0] */ offsetof(struct mark, blank0) / 4,
        /* [1] */ offsetof(struct mark, g1) / 4,
        /* [2] */ offsetof(struct mark, g2) / 4,
        /* [3] */ offsetof(struct mark, g3) / 4,
        /* [4] */ offsetof(struct mark, g4) / 4,
        /* [5] */ offsetof(struct mark, g5) / 4,
        /* [6] */ offsetof(struct mark, g6) / 4,
        /* [7] */ offsetof(struct mark, g7) / 4,
        /* [8] */ offsetof(struct mark, g8) / 4,
        /* [9] */ offsetof(struct mark, g9) / 4,
        /* [10] */ offsetof(struct mark, g10) / 4,
        /* [11] */ offsetof(struct mark, g11) / 4,
        /* [12] */ offsetof(struct mark, g12) / 4,
        /* [13] */ offsetof(struct mark, g13) / 4,
        /* [14] */ offsetof(struct mark, g14) / 4,
        /* [15] */ offsetof(struct mark, g15) / 4,
        /* [16] */ offsetof(struct mark, g16) / 4,
        /* [17] */ offsetof(struct mark, g17) / 4,
        /* [18] */ offsetof(struct mark, g18) / 4,
        /* [19] */ offsetof(struct mark, g19) / 4,
        /* [20] */ offsetof(struct mark, g20) / 4,
        /* [21] */ offsetof(struct mark, g21) / 4,
        /* [22] */ offsetof(struct mark, g22) / 4,
        /* [23] */ offsetof(struct mark, g23) / 4,
        /* [24] */ offsetof(struct mark, g24) / 4,
        /* [25] */ offsetof(struct mark, g25) / 4,
        /* [26] */ offsetof(struct mark, g26) / 4,
        /* [27] */ offsetof(struct mark, g27) / 4,
        /* [28] */ offsetof(struct mark, g28) / 4,
        /* [29] */ offsetof(struct mark, g29) / 4,
        /* [30] */ offsetof(struct mark, g30) / 4,
        /* [31] */ offsetof(struct mark, g31) / 4,
        /* [32] */ offsetof(struct mark, g32) / 4,
        /* [33] */ offsetof(struct mark, g33) / 4,
        /* [34] */ offsetof(struct mark, g34) / 4,
        /* [35] */ offsetof(struct mark, g35) / 4,
        /* [36] */ offsetof(struct mark, g36) / 4,
        /* [37] */ offsetof(struct mark, g37) / 4,
        /* [38] */ offsetof(struct mark, g38) / 4,
        /* [39] */ offsetof(struct mark, g39) / 4,
        /* [40] */ offsetof(struct mark, g40) / 4,
        /* [41] */ offsetof(struct mark, g41) / 4,
        /* [42] */ offsetof(struct mark, blank42) / 4,
        /* [43] */ offsetof(struct mark, blank43) / 4,
        /* [44] */ offsetof(struct mark, blank44) / 4,
        /* [45] */ offsetof(struct mark, blank45) / 4,
        /* [46] */ offsetof(struct mark, blank46) / 4,
        /* [47] */ offsetof(struct mark, blank47) / 4,
        /* [48] */ offsetof(struct mark, blank48) / 4,
        /* [49] */ offsetof(struct mark, blank49) / 4,
        /* [50] */ offsetof(struct mark, g50) / 4,
        /* [51] */ offsetof(struct mark, g51) / 4,
        /* [52] */ offsetof(struct mark, g52) / 4,
        /* [53] */ offsetof(struct mark, g53) / 4,
        /* [54] */ offsetof(struct mark, g54) / 4,
        /* [55] */ offsetof(struct mark, g55) / 4,
        /* [56] */ offsetof(struct mark, g56) / 4,
        /* [57] */ offsetof(struct mark, g57) / 4,
        /* [58] */ offsetof(struct mark, g58) / 4,
        /* [59] */ offsetof(struct mark, blank59) / 4,
        /* [60] */ offsetof(struct mark, blank60) / 4,
        /* [61] */ offsetof(struct mark, blank61) / 4,
        /* [62] */ offsetof(struct mark, blank62) / 4,
        /* [63] */ offsetof(struct mark, blank63) / 4,
        /* [64] */ offsetof(struct mark, blank64) / 4,
        /* [65] */ offsetof(struct mark, blank65) / 4,
        /* [66] */ offsetof(struct mark, blank66) / 4,
        /* [67] */ offsetof(struct mark, blank67) / 4,
        /* [68] */ offsetof(struct mark, blank68) / 4,
        /* [69] */ offsetof(struct mark, blank69) / 4,
        /* [70] */ offsetof(struct mark, g70) / 4,
        /* [71] */ offsetof(struct mark, g71) / 4,
        /* [72] */ offsetof(struct mark, g72) / 4,
        /* [73] */ offsetof(struct mark, g73) / 4,
        /* [74] */ offsetof(struct mark, g74) / 4,
        /* [75] */ offsetof(struct mark, blank75) / 4,
        /* [76] */ offsetof(struct mark, blank76) / 4,
        /* [77] */ offsetof(struct mark, blank77) / 4,
        /* [78] */ offsetof(struct mark, blank78) / 4,
        /* [79] */ offsetof(struct mark, blank79) / 4,
        /* [80] */ offsetof(struct mark, g80) / 4,
        /* [81] */ offsetof(struct mark, blank81) / 4,
        /* [82] */ offsetof(struct mark, g82) / 4,
        /* [83] */ offsetof(struct mark, g83) / 4,
        /* [84] */ offsetof(struct mark, g84) / 4,
        /* [85] */ offsetof(struct mark, g85) / 4,
        /* [86] */ offsetof(struct mark, g86) / 4,
        /* [87] */ offsetof(struct mark, g87) / 4,
        /* [88] */ offsetof(struct mark, g88) / 4,
        /* [89] */ offsetof(struct mark, g89) / 4,
        /* [90] */ offsetof(struct mark, g90) / 4,
        /* [91] */ offsetof(struct mark, g91) / 4,
        /* [92] */ offsetof(struct mark, g92) / 4,
        /* [93] */ offsetof(struct mark, g93) / 4,
        /* [94] */ offsetof(struct mark, g94) / 4,
        /* [95] */ offsetof(struct mark, g95) / 4,
        /* [96] */ offsetof(struct mark, g96) / 4,
        /* [97] */ offsetof(struct mark, g97) / 4,
        /* [98] */ offsetof(struct mark, g98) / 4,
        /* [99] */ offsetof(struct mark, g99) / 4,
        /* [100] */ offsetof(struct mark, g100) / 4,
        /* [101] */ offsetof(struct mark, g101) / 4,
        /* [102] */ offsetof(struct mark, g102) / 4,
        /* [103] */ offsetof(struct mark, g103) / 4,
        /* [104] */ offsetof(struct mark, g104) / 4,
        /* [105] */ offsetof(struct mark, g105) / 4,
        /* [106] */ offsetof(struct mark, g106) / 4,
        /* [107] */ offsetof(struct mark, g107) / 4,
        /* [108] */ offsetof(struct mark, g108) / 4,
        /* [109] */ offsetof(struct mark, g109) / 4,
        /* [110] */ offsetof(struct mark, g110) / 4,
        /* [111] */ offsetof(struct mark, g111) / 4,
        /* [112] */ offsetof(struct mark, g112) / 4,
        /* [113] */ offsetof(struct mark, g113) / 4,
        /* [114] */ offsetof(struct mark, g114) / 4,
        /* [115] */ offsetof(struct mark, g115) / 4,
        /* [116] */ offsetof(struct mark, g116) / 4,
        /* [117] */ offsetof(struct mark, g117) / 4,
        /* [118] */ offsetof(struct mark, g118) / 4,
        /* [119] */ offsetof(struct mark, g119) / 4,
        /* [120] */ offsetof(struct mark, g120) / 4,
        /* [121] */ offsetof(struct mark, g121) / 4,
        /* [122] */ offsetof(struct mark, g122) / 4,
        /* [123] */ offsetof(struct mark, g123) / 4,
        /* [124] */ offsetof(struct mark, g124) / 4,
        /* [125] */ 0,
    },
    /* blank0 */ {-1, -1, -1, -1},
    {   /* g1 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 147,
                /* x_0x04, y_0x08 */ 274.0f, 48.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 167,
                /* x_0x04, y_0x08 */ 336.0f, 64.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 169,
                /* x_0x04, y_0x08 */ 352.0f, 64.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 166,
                /* x_0x04, y_0x08 */ 336.0f, 48.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 168,
                /* x_0x04, y_0x08 */ 352.0f, 48.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g2 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 147,
                /* x_0x04, y_0x08 */ 274.0f, 48.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 158,
                /* x_0x04, y_0x08 */ 274.0f, 48.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 159,
                /* x_0x04, y_0x08 */ 274.0f, 64.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 160,
                /* x_0x04, y_0x08 */ 290.0f, 48.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 161,
                /* x_0x04, y_0x08 */ 290.0f, 64.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g3 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 147,
                /* x_0x04, y_0x08 */ 274.0f, 48.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 162,
                /* x_0x04, y_0x08 */ 304.0f, 48.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 163,
                /* x_0x04, y_0x08 */ 304.0f, 64.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 164,
                /* x_0x04, y_0x08 */ 320.0f, 48.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 165,
                /* x_0x04, y_0x08 */ 320.0f, 64.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g4 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 144,
                /* x_0x04, y_0x08 */ 274.0f, 48.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 168,
                /* x_0x04, y_0x08 */ 352.0f, 48.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 166,
                /* x_0x04, y_0x08 */ 336.0f, 48.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 167,
                /* x_0x04, y_0x08 */ 336.0f, 64.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 169,
                /* x_0x04, y_0x08 */ 352.0f, 64.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g5 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 144,
                /* x_0x04, y_0x08 */ 274.0f, 48.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 161,
                /* x_0x04, y_0x08 */ 290.0f, 64.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 158,
                /* x_0x04, y_0x08 */ 274.0f, 48.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 159,
                /* x_0x04, y_0x08 */ 274.0f, 64.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 160,
                /* x_0x04, y_0x08 */ 290.0f, 48.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g6 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 144,
                /* x_0x04, y_0x08 */ 274.0f, 48.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 165,
                /* x_0x04, y_0x08 */ 320.0f, 64.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 162,
                /* x_0x04, y_0x08 */ 304.0f, 48.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 164,
                /* x_0x04, y_0x08 */ 320.0f, 48.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 163,
                /* x_0x04, y_0x08 */ 304.0f, 64.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g7 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 144,
                /* x_0x04, y_0x08 */ 274.0f, 48.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 145,
                /* x_0x04, y_0x08 */ 338.0f, 76.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 169,
                /* x_0x04, y_0x08 */ 352.0f, 64.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 166,
                /* x_0x04, y_0x08 */ 336.0f, 48.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 168,
                /* x_0x04, y_0x08 */ 352.0f, 48.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 167,
                /* x_0x04, y_0x08 */ 336.0f, 64.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g8 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 143,
                /* x_0x04, y_0x08 */ 274.0f, 48.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 167,
                /* x_0x04, y_0x08 */ 336.0f, 64.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 166,
                /* x_0x04, y_0x08 */ 336.0f, 48.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 168,
                /* x_0x04, y_0x08 */ 352.0f, 48.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 169,
                /* x_0x04, y_0x08 */ 352.0f, 64.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g9 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 143,
                /* x_0x04, y_0x08 */ 274.0f, 48.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 160,
                /* x_0x04, y_0x08 */ 290.0f, 48.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 158,
                /* x_0x04, y_0x08 */ 274.0f, 48.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 159,
                /* x_0x04, y_0x08 */ 274.0f, 64.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 161,
                /* x_0x04, y_0x08 */ 290.0f, 64.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g10 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 143,
                /* x_0x04, y_0x08 */ 274.0f, 48.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 163,
                /* x_0x04, y_0x08 */ 304.0f, 64.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 162,
                /* x_0x04, y_0x08 */ 304.0f, 48.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 164,
                /* x_0x04, y_0x08 */ 320.0f, 48.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 165,
                /* x_0x04, y_0x08 */ 320.0f, 64.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g11 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 143,
                /* x_0x04, y_0x08 */ 274.0f, 48.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 146,
                /* x_0x04, y_0x08 */ 274.0f, 76.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 169,
                /* x_0x04, y_0x08 */ 352.0f, 64.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 166,
                /* x_0x04, y_0x08 */ 336.0f, 48.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 168,
                /* x_0x04, y_0x08 */ 352.0f, 48.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 167,
                /* x_0x04, y_0x08 */ 336.0f, 64.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g12 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 98,
                /* x_0x04, y_0x08 */ 76.0f, 174.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 217,
                /* x_0x04, y_0x08 */ 51.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 218,
                /* x_0x04, y_0x08 */ 69.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 219,
                /* x_0x04, y_0x08 */ 87.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 220,
                /* x_0x04, y_0x08 */ 105.0f, 224.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 221,
                /* x_0x04, y_0x08 */ 123.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g13 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 103,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 222,
                /* x_0x04, y_0x08 */ 42.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 223,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 224,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 225,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 226,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 266,
                /* x_0x04, y_0x08 */ 132.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g14 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 104,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 262,
                /* x_0x04, y_0x08 */ 42.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 223,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 224,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 225,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 226,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 266,
                /* x_0x04, y_0x08 */ 132.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g15 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 105,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 263,
                /* x_0x04, y_0x08 */ 42.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 264,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 220,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 265,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 226,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 266,
                /* x_0x04, y_0x08 */ 132.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g16 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 106,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 267,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 268,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 269,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 270,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g17 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 107,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 246,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 256,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 269,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 270,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g18 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 108,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 227,
                /* x_0x04, y_0x08 */ 51.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 228,
                /* x_0x04, y_0x08 */ 69.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 229,
                /* x_0x04, y_0x08 */ 87.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 230,
                /* x_0x04, y_0x08 */ 105.0f, 224.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 231,
                /* x_0x04, y_0x08 */ 123.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g19 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 109,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 232,
                /* x_0x04, y_0x08 */ 42.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 233,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 234,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 235,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 226,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 266,
                /* x_0x04, y_0x08 */ 132.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g20 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 110,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 236,
                /* x_0x04, y_0x08 */ 42.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 233,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 234,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 235,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 226,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 266,
                /* x_0x04, y_0x08 */ 132.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g21 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 111,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 247,
                /* x_0x04, y_0x08 */ 51.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 248,
                /* x_0x04, y_0x08 */ 69.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 249,
                /* x_0x04, y_0x08 */ 87.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 250,
                /* x_0x04, y_0x08 */ 105.0f, 224.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 251,
                /* x_0x04, y_0x08 */ 123.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g22 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 112,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 257,
                /* x_0x04, y_0x08 */ 42.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 258,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 259,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 258,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 260,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 261,
                /* x_0x04, y_0x08 */ 132.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g23 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 99,
                /* x_0x04, y_0x08 */ 76.0f, 174.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 271,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 272,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 237,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 238,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g24 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 100,
                /* x_0x04, y_0x08 */ 76.0f, 174.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 271,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 272,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 222,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 265,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g25 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 101,
                /* x_0x04, y_0x08 */ 76.0f, 174.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 271,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 272,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 262,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 265,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g26 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 102,
                /* x_0x04, y_0x08 */ 76.0f, 174.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 271,
                /* x_0x04, y_0x08 */ 51.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 272,
                /* x_0x04, y_0x08 */ 69.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 239,
                /* x_0x04, y_0x08 */ 87.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 240,
                /* x_0x04, y_0x08 */ 105.0f, 224.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 222,
                /* x_0x04, y_0x08 */ 123.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g27 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 155,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 273,
                /* x_0x04, y_0x08 */ 33.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 290,
                /* x_0x04, y_0x08 */ 33.0f, 240.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 291,
                /* x_0x04, y_0x08 */ 51.0f, 240.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 274,
                /* x_0x04, y_0x08 */ 51.0f, 224.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 275,
                /* x_0x04, y_0x08 */ 69.0f, 224.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 292,
                /* x_0x04, y_0x08 */ 69.0f, 240.0f,
            },
            {   /* [7] */
                /* sprite_no_0x00 */ 276,
                /* x_0x04, y_0x08 */ 87.0f, 224.0f,
            },
            {   /* [8] */
                /* sprite_no_0x00 */ 293,
                /* x_0x04, y_0x08 */ 87.0f, 240.0f,
            },
            {   /* [9] */
                /* sprite_no_0x00 */ 277,
                /* x_0x04, y_0x08 */ 105.0f, 224.0f,
            },
            {   /* [10] */
                /* sprite_no_0x00 */ 294,
                /* x_0x04, y_0x08 */ 105.0f, 240.0f,
            },
            {   /* [11] */
                /* sprite_no_0x00 */ 278,
                /* x_0x04, y_0x08 */ 123.0f, 224.0f,
            },
            {   /* [12] */
                /* sprite_no_0x00 */ 295,
                /* x_0x04, y_0x08 */ 123.0f, 240.0f,
            },
            {   /* [13] */
                /* sprite_no_0x00 */ 297,
                /* x_0x04, y_0x08 */ 141.0f, 224.0f,
            },
            {   /* [14] */
                /* sprite_no_0x00 */ 313,
                /* x_0x04, y_0x08 */ 141.0f, 240.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g28 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 113,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 227,
                /* x_0x04, y_0x08 */ 42.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 228,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 242,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 243,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 221,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 244,
                /* x_0x04, y_0x08 */ 132.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g29 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 114,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 227,
                /* x_0x04, y_0x08 */ 42.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 228,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 242,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 243,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 221,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 244,
                /* x_0x04, y_0x08 */ 132.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g30 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 130,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g31 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 131,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g32 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 132,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g33 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 133,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g34 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 134,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g35 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 135,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g36 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 136,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g37 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 137,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g38 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 138,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g39 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 139,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g40 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 140,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g41 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 141,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    /* blank42 */ {-1, -1, -1, -1},
    /* blank43 */ {-1, -1, -1, -1},
    /* blank44 */ {-1, -1, -1, -1},
    /* blank45 */ {-1, -1, -1, -1},
    /* blank46 */ {-1, -1, -1, -1},
    /* blank47 */ {-1, -1, -1, -1},
    /* blank48 */ {-1, -1, -1, -1},
    /* blank49 */ {-1, -1, -1, -1},
    {   /* g50 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 121,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g51 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 122,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g52 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 123,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g53 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 124,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g54 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 125,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g55 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 126,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g56 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 127,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g57 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 128,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g58 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 129,
                /* x_0x04, y_0x08 */ 72.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    /* blank59 */ {-1, -1, -1, -1},
    /* blank60 */ {-1, -1, -1, -1},
    /* blank61 */ {-1, -1, -1, -1},
    /* blank62 */ {-1, -1, -1, -1},
    /* blank63 */ {-1, -1, -1, -1},
    /* blank64 */ {-1, -1, -1, -1},
    /* blank65 */ {-1, -1, -1, -1},
    /* blank66 */ {-1, -1, -1, -1},
    /* blank67 */ {-1, -1, -1, -1},
    /* blank68 */ {-1, -1, -1, -1},
    /* blank69 */ {-1, -1, -1, -1},
    {   /* g70 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 116,
                /* x_0x04, y_0x08 */ 64.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g71 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 117,
                /* x_0x04, y_0x08 */ 64.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g72 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 118,
                /* x_0x04, y_0x08 */ 64.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g73 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 119,
                /* x_0x04, y_0x08 */ 64.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g74 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 120,
                /* x_0x04, y_0x08 */ 64.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    /* blank75 */ {-1, -1, -1, -1},
    /* blank76 */ {-1, -1, -1, -1},
    /* blank77 */ {-1, -1, -1, -1},
    /* blank78 */ {-1, -1, -1, -1},
    /* blank79 */ {-1, -1, -1, -1},
    {   /* g80 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 142,
                /* x_0x04, y_0x08 */ 64.0f, 170.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 252,
                /* x_0x04, y_0x08 */ 60.0f, 224.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 253,
                /* x_0x04, y_0x08 */ 78.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 254,
                /* x_0x04, y_0x08 */ 96.0f, 224.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 255,
                /* x_0x04, y_0x08 */ 114.0f, 224.0f,
            },
        },
        /* end */ -1,
    },
    /* blank81 */ {-1, -1, -1, -1},
    {   /* g82 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 151,
                /* x_0x04, y_0x08 */ 75.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g83 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 151,
                /* x_0x04, y_0x08 */ 94.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g84 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 151,
                /* x_0x04, y_0x08 */ 94.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 151,
                /* x_0x04, y_0x08 */ 75.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g85 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 75.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g86 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 88.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g87 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 100.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g88 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 75.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 88.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g89 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 88.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 100.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g90 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 75.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 88.0f, 172.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 100.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g91 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 68.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g92 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 83.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g93 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 98.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g94 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 112.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g95 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 68.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 83.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g96 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 83.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 98.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g97 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 98.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 112.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g98 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 68.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 83.0f, 172.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 98.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g99 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 83.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 98.0f, 172.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 112.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g100 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 68.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 83.0f, 172.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 98.0f, 172.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 152,
                /* x_0x04, y_0x08 */ 112.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g101 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 68.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g102 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 79.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g103 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 91.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g104 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 102.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g105 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 113.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g106 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 68.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 79.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g107 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 79.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 91.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g108 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 91.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 102.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g109 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 102.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 113.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g110 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 68.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 79.0f, 172.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 91.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g111 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 79.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 91.0f, 172.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 102.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g112 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 91.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 102.0f, 172.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 113.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g113 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 68.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 79.0f, 172.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 91.0f, 172.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 102.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g114 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 79.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 91.0f, 172.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 102.0f, 172.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 113.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g115 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 68.0f, 172.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 79.0f, 172.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 91.0f, 172.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 102.0f, 172.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 154,
                /* x_0x04, y_0x08 */ 113.0f, 172.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g116 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 192.0f, 160.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 192.0f, 192.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 192.0f, 224.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 192.0f, 256.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 192.0f, 288.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 192.0f, 320.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 224.0f, 160.0f,
            },
            {   /* [7] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 224.0f, 192.0f,
            },
            {   /* [8] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 224.0f, 224.0f,
            },
            {   /* [9] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 224.0f, 256.0f,
            },
            {   /* [10] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 224.0f, 288.0f,
            },
            {   /* [11] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 224.0f, 320.0f,
            },
            {   /* [12] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 256.0f, 224.0f,
            },
            {   /* [13] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 256.0f, 256.0f,
            },
            {   /* [14] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 256.0f, 288.0f,
            },
            {   /* [15] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 256.0f, 320.0f,
            },
            {   /* [16] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 288.0f, 224.0f,
            },
            {   /* [17] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 288.0f, 256.0f,
            },
            {   /* [18] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 288.0f, 288.0f,
            },
            {   /* [19] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 288.0f, 320.0f,
            },
            {   /* [20] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 320.0f, 224.0f,
            },
            {   /* [21] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 320.0f, 256.0f,
            },
            {   /* [22] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 320.0f, 288.0f,
            },
            {   /* [23] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 320.0f, 320.0f,
            },
            {   /* [24] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 352.0f, 224.0f,
            },
            {   /* [25] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 352.0f, 256.0f,
            },
            {   /* [26] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 352.0f, 288.0f,
            },
            {   /* [27] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 352.0f, 320.0f,
            },
            {   /* [28] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 384.0f, 160.0f,
            },
            {   /* [29] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 384.0f, 192.0f,
            },
            {   /* [30] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 384.0f, 224.0f,
            },
            {   /* [31] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 384.0f, 256.0f,
            },
            {   /* [32] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 384.0f, 288.0f,
            },
            {   /* [33] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 384.0f, 320.0f,
            },
            {   /* [34] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 416.0f, 320.0f,
            },
            {   /* [35] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 416.0f, 288.0f,
            },
            {   /* [36] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 416.0f, 256.0f,
            },
            {   /* [37] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 416.0f, 224.0f,
            },
            {   /* [38] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 416.0f, 192.0f,
            },
            {   /* [39] */
                /* sprite_no_0x00 */ 362,
                /* x_0x04, y_0x08 */ 416.0f, 160.0f,
            },
            {   /* [40] */
                /* sprite_no_0x00 */ 361,
                /* x_0x04, y_0x08 */ 256.0f, 160.0f,
            },
            {   /* [41] */
                /* sprite_no_0x00 */ 371,
                /* x_0x04, y_0x08 */ 248.0f, 218.0f,
            },
            {   /* [42] */
                /* sprite_no_0x00 */ 373,
                /* x_0x04, y_0x08 */ 272.0f, 252.0f,
            },
            {   /* [43] */
                /* sprite_no_0x00 */ 375,
                /* x_0x04, y_0x08 */ 352.0f, 252.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g117 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 370,
                /* x_0x04, y_0x08 */ 248.0f, 218.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g118 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 372,
                /* x_0x04, y_0x08 */ 272.0f, 252.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 374,
                /* x_0x04, y_0x08 */ 352.0f, 252.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 149,
                /* x_0x04, y_0x08 */ 227.0f, 288.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g119 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 372,
                /* x_0x04, y_0x08 */ 272.0f, 252.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 374,
                /* x_0x04, y_0x08 */ 352.0f, 252.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 150,
                /* x_0x04, y_0x08 */ 227.0f, 288.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g120 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 368,
                /* x_0x04, y_0x08 */ 149.0f, 192.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 364,
                /* x_0x04, y_0x08 */ 405.0f, 192.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 365,
                /* x_0x04, y_0x08 */ 437.0f, 192.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 363,
                /* x_0x04, y_0x08 */ 405.0f, 256.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 366,
                /* x_0x04, y_0x08 */ 437.0f, 256.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 367,
                /* x_0x04, y_0x08 */ 469.0f, 256.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g121 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 376,
                /* x_0x04, y_0x08 */ 221.0f, 222.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g122 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 372,
                /* x_0x04, y_0x08 */ 272.0f, 252.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 374,
                /* x_0x04, y_0x08 */ 352.0f, 252.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g123 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 329,
                /* x_0x04, y_0x08 */ 238.0f, 347.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 330,
                /* x_0x04, y_0x08 */ 254.0f, 347.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 331,
                /* x_0x04, y_0x08 */ 270.0f, 347.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 332,
                /* x_0x04, y_0x08 */ 286.0f, 347.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 333,
                /* x_0x04, y_0x08 */ 302.0f, 347.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 334,
                /* x_0x04, y_0x08 */ 318.0f, 347.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 335,
                /* x_0x04, y_0x08 */ 334.0f, 347.0f,
            },
            {   /* [7] */
                /* sprite_no_0x00 */ 336,
                /* x_0x04, y_0x08 */ 350.0f, 347.0f,
            },
            {   /* [8] */
                /* sprite_no_0x00 */ 337,
                /* x_0x04, y_0x08 */ 366.0f, 347.0f,
            },
            {   /* [9] */
                /* sprite_no_0x00 */ 338,
                /* x_0x04, y_0x08 */ 382.0f, 347.0f,
            },
            {   /* [10] */
                /* sprite_no_0x00 */ 339,
                /* x_0x04, y_0x08 */ 398.0f, 347.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g124 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 308,
                /* x_0x04, y_0x08 */ 288.0f, 320.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 309,
                /* x_0x04, y_0x08 */ 304.0f, 320.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 310,
                /* x_0x04, y_0x08 */ 320.0f, 320.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 311,
                /* x_0x04, y_0x08 */ 336.0f, 320.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 324,
                /* x_0x04, y_0x08 */ 288.0f, 336.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 325,
                /* x_0x04, y_0x08 */ 304.0f, 336.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 326,
                /* x_0x04, y_0x08 */ 320.0f, 336.0f,
            },
            {   /* [7] */
                /* sprite_no_0x00 */ 327,
                /* x_0x04, y_0x08 */ 336.0f, 336.0f,
            },
            {   /* [8] */
                /* sprite_no_0x00 */ 340,
                /* x_0x04, y_0x08 */ 288.0f, 352.0f,
            },
            {   /* [9] */
                /* sprite_no_0x00 */ 341,
                /* x_0x04, y_0x08 */ 304.0f, 352.0f,
            },
            {   /* [10] */
                /* sprite_no_0x00 */ 342,
                /* x_0x04, y_0x08 */ 320.0f, 352.0f,
            },
            {   /* [11] */
                /* sprite_no_0x00 */ 343,
                /* x_0x04, y_0x08 */ 336.0f, 352.0f,
            },
            {   /* [12] */
                /* sprite_no_0x00 */ 356,
                /* x_0x04, y_0x08 */ 288.0f, 368.0f,
            },
            {   /* [13] */
                /* sprite_no_0x00 */ 357,
                /* x_0x04, y_0x08 */ 304.0f, 368.0f,
            },
            {   /* [14] */
                /* sprite_no_0x00 */ 358,
                /* x_0x04, y_0x08 */ 320.0f, 368.0f,
            },
            {   /* [15] */
                /* sprite_no_0x00 */ 359,
                /* x_0x04, y_0x08 */ 336.0f, 368.0f,
            },
        },
        /* end */ -1,
    },
};
