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
        offsetof(struct mark, blank0) / 4,
        offsetof(struct mark, g1) / 4,
        offsetof(struct mark, g2) / 4,
        offsetof(struct mark, g3) / 4,
        offsetof(struct mark, g4) / 4,
        offsetof(struct mark, g5) / 4,
        offsetof(struct mark, g6) / 4,
        offsetof(struct mark, g7) / 4,
        offsetof(struct mark, g8) / 4,
        offsetof(struct mark, g9) / 4,
        offsetof(struct mark, g10) / 4,
        offsetof(struct mark, g11) / 4,
        offsetof(struct mark, g12) / 4,
        offsetof(struct mark, g13) / 4,
        offsetof(struct mark, g14) / 4,
        offsetof(struct mark, g15) / 4,
        offsetof(struct mark, g16) / 4,
        offsetof(struct mark, g17) / 4,
        offsetof(struct mark, g18) / 4,
        offsetof(struct mark, g19) / 4,
        offsetof(struct mark, g20) / 4,
        offsetof(struct mark, g21) / 4,
        offsetof(struct mark, g22) / 4,
        offsetof(struct mark, g23) / 4,
        offsetof(struct mark, g24) / 4,
        offsetof(struct mark, g25) / 4,
        offsetof(struct mark, g26) / 4,
        offsetof(struct mark, g27) / 4,
        offsetof(struct mark, g28) / 4,
        offsetof(struct mark, g29) / 4,
        offsetof(struct mark, g30) / 4,
        offsetof(struct mark, g31) / 4,
        offsetof(struct mark, g32) / 4,
        offsetof(struct mark, g33) / 4,
        offsetof(struct mark, g34) / 4,
        offsetof(struct mark, g35) / 4,
        offsetof(struct mark, g36) / 4,
        offsetof(struct mark, g37) / 4,
        offsetof(struct mark, g38) / 4,
        offsetof(struct mark, g39) / 4,
        offsetof(struct mark, g40) / 4,
        offsetof(struct mark, g41) / 4,
        offsetof(struct mark, blank42) / 4,
        offsetof(struct mark, blank43) / 4,
        offsetof(struct mark, blank44) / 4,
        offsetof(struct mark, blank45) / 4,
        offsetof(struct mark, blank46) / 4,
        offsetof(struct mark, blank47) / 4,
        offsetof(struct mark, blank48) / 4,
        offsetof(struct mark, blank49) / 4,
        offsetof(struct mark, g50) / 4,
        offsetof(struct mark, g51) / 4,
        offsetof(struct mark, g52) / 4,
        offsetof(struct mark, g53) / 4,
        offsetof(struct mark, g54) / 4,
        offsetof(struct mark, g55) / 4,
        offsetof(struct mark, g56) / 4,
        offsetof(struct mark, g57) / 4,
        offsetof(struct mark, g58) / 4,
        offsetof(struct mark, blank59) / 4,
        offsetof(struct mark, blank60) / 4,
        offsetof(struct mark, blank61) / 4,
        offsetof(struct mark, blank62) / 4,
        offsetof(struct mark, blank63) / 4,
        offsetof(struct mark, blank64) / 4,
        offsetof(struct mark, blank65) / 4,
        offsetof(struct mark, blank66) / 4,
        offsetof(struct mark, blank67) / 4,
        offsetof(struct mark, blank68) / 4,
        offsetof(struct mark, blank69) / 4,
        offsetof(struct mark, g70) / 4,
        offsetof(struct mark, g71) / 4,
        offsetof(struct mark, g72) / 4,
        offsetof(struct mark, g73) / 4,
        offsetof(struct mark, g74) / 4,
        offsetof(struct mark, blank75) / 4,
        offsetof(struct mark, blank76) / 4,
        offsetof(struct mark, blank77) / 4,
        offsetof(struct mark, blank78) / 4,
        offsetof(struct mark, blank79) / 4,
        offsetof(struct mark, g80) / 4,
        offsetof(struct mark, blank81) / 4,
        offsetof(struct mark, g82) / 4,
        offsetof(struct mark, g83) / 4,
        offsetof(struct mark, g84) / 4,
        offsetof(struct mark, g85) / 4,
        offsetof(struct mark, g86) / 4,
        offsetof(struct mark, g87) / 4,
        offsetof(struct mark, g88) / 4,
        offsetof(struct mark, g89) / 4,
        offsetof(struct mark, g90) / 4,
        offsetof(struct mark, g91) / 4,
        offsetof(struct mark, g92) / 4,
        offsetof(struct mark, g93) / 4,
        offsetof(struct mark, g94) / 4,
        offsetof(struct mark, g95) / 4,
        offsetof(struct mark, g96) / 4,
        offsetof(struct mark, g97) / 4,
        offsetof(struct mark, g98) / 4,
        offsetof(struct mark, g99) / 4,
        offsetof(struct mark, g100) / 4,
        offsetof(struct mark, g101) / 4,
        offsetof(struct mark, g102) / 4,
        offsetof(struct mark, g103) / 4,
        offsetof(struct mark, g104) / 4,
        offsetof(struct mark, g105) / 4,
        offsetof(struct mark, g106) / 4,
        offsetof(struct mark, g107) / 4,
        offsetof(struct mark, g108) / 4,
        offsetof(struct mark, g109) / 4,
        offsetof(struct mark, g110) / 4,
        offsetof(struct mark, g111) / 4,
        offsetof(struct mark, g112) / 4,
        offsetof(struct mark, g113) / 4,
        offsetof(struct mark, g114) / 4,
        offsetof(struct mark, g115) / 4,
        offsetof(struct mark, g116) / 4,
        offsetof(struct mark, g117) / 4,
        offsetof(struct mark, g118) / 4,
        offsetof(struct mark, g119) / 4,
        offsetof(struct mark, g120) / 4,
        offsetof(struct mark, g121) / 4,
        offsetof(struct mark, g122) / 4,
        offsetof(struct mark, g123) / 4,
        offsetof(struct mark, g124) / 4,
        0,
    },
    {-1, -1, -1, -1},
    {{
        {147, 274.0f, 48.0f},
        {167, 336.0f, 64.0f},
        {169, 352.0f, 64.0f},
        {166, 336.0f, 48.0f},
        {168, 352.0f, 48.0f},
    }, -1},
    {{
        {147, 274.0f, 48.0f},
        {158, 274.0f, 48.0f},
        {159, 274.0f, 64.0f},
        {160, 290.0f, 48.0f},
        {161, 290.0f, 64.0f},
    }, -1},
    {{
        {147, 274.0f, 48.0f},
        {162, 304.0f, 48.0f},
        {163, 304.0f, 64.0f},
        {164, 320.0f, 48.0f},
        {165, 320.0f, 64.0f},
    }, -1},
    {{
        {144, 274.0f, 48.0f},
        {168, 352.0f, 48.0f},
        {166, 336.0f, 48.0f},
        {167, 336.0f, 64.0f},
        {169, 352.0f, 64.0f},
    }, -1},
    {{
        {144, 274.0f, 48.0f},
        {161, 290.0f, 64.0f},
        {158, 274.0f, 48.0f},
        {159, 274.0f, 64.0f},
        {160, 290.0f, 48.0f},
    }, -1},
    {{
        {144, 274.0f, 48.0f},
        {165, 320.0f, 64.0f},
        {162, 304.0f, 48.0f},
        {164, 320.0f, 48.0f},
        {163, 304.0f, 64.0f},
    }, -1},
    {{
        {144, 274.0f, 48.0f},
        {145, 338.0f, 76.0f},
        {169, 352.0f, 64.0f},
        {166, 336.0f, 48.0f},
        {168, 352.0f, 48.0f},
        {167, 336.0f, 64.0f},
    }, -1},
    {{
        {143, 274.0f, 48.0f},
        {167, 336.0f, 64.0f},
        {166, 336.0f, 48.0f},
        {168, 352.0f, 48.0f},
        {169, 352.0f, 64.0f},
    }, -1},
    {{
        {143, 274.0f, 48.0f},
        {160, 290.0f, 48.0f},
        {158, 274.0f, 48.0f},
        {159, 274.0f, 64.0f},
        {161, 290.0f, 64.0f},
    }, -1},
    {{
        {143, 274.0f, 48.0f},
        {163, 304.0f, 64.0f},
        {162, 304.0f, 48.0f},
        {164, 320.0f, 48.0f},
        {165, 320.0f, 64.0f},
    }, -1},
    {{
        {143, 274.0f, 48.0f},
        {146, 274.0f, 76.0f},
        {169, 352.0f, 64.0f},
        {166, 336.0f, 48.0f},
        {168, 352.0f, 48.0f},
        {167, 336.0f, 64.0f},
    }, -1},
    {{
        {98, 76.0f, 174.0f},
        {217, 51.0f, 224.0f},
        {218, 69.0f, 224.0f},
        {219, 87.0f, 224.0f},
        {220, 105.0f, 224.0f},
        {221, 123.0f, 224.0f},
    }, -1},
    {{
        {103, 72.0f, 170.0f},
        {222, 42.0f, 224.0f},
        {223, 60.0f, 224.0f},
        {224, 78.0f, 224.0f},
        {225, 96.0f, 224.0f},
        {226, 114.0f, 224.0f},
        {266, 132.0f, 224.0f},
    }, -1},
    {{
        {104, 72.0f, 170.0f},
        {262, 42.0f, 224.0f},
        {223, 60.0f, 224.0f},
        {224, 78.0f, 224.0f},
        {225, 96.0f, 224.0f},
        {226, 114.0f, 224.0f},
        {266, 132.0f, 224.0f},
    }, -1},
    {{
        {105, 72.0f, 170.0f},
        {263, 42.0f, 224.0f},
        {264, 60.0f, 224.0f},
        {220, 78.0f, 224.0f},
        {265, 96.0f, 224.0f},
        {226, 114.0f, 224.0f},
        {266, 132.0f, 224.0f},
    }, -1},
    {{
        {106, 72.0f, 170.0f},
        {267, 60.0f, 224.0f},
        {268, 78.0f, 224.0f},
        {269, 96.0f, 224.0f},
        {270, 114.0f, 224.0f},
    }, -1},
    {{
        {107, 72.0f, 170.0f},
        {246, 60.0f, 224.0f},
        {256, 78.0f, 224.0f},
        {269, 96.0f, 224.0f},
        {270, 114.0f, 224.0f},
    }, -1},
    {{
        {108, 72.0f, 170.0f},
        {227, 51.0f, 224.0f},
        {228, 69.0f, 224.0f},
        {229, 87.0f, 224.0f},
        {230, 105.0f, 224.0f},
        {231, 123.0f, 224.0f},
    }, -1},
    {{
        {109, 72.0f, 170.0f},
        {232, 42.0f, 224.0f},
        {233, 60.0f, 224.0f},
        {234, 78.0f, 224.0f},
        {235, 96.0f, 224.0f},
        {226, 114.0f, 224.0f},
        {266, 132.0f, 224.0f},
    }, -1},
    {{
        {110, 72.0f, 170.0f},
        {236, 42.0f, 224.0f},
        {233, 60.0f, 224.0f},
        {234, 78.0f, 224.0f},
        {235, 96.0f, 224.0f},
        {226, 114.0f, 224.0f},
        {266, 132.0f, 224.0f},
    }, -1},
    {{
        {111, 72.0f, 170.0f},
        {247, 51.0f, 224.0f},
        {248, 69.0f, 224.0f},
        {249, 87.0f, 224.0f},
        {250, 105.0f, 224.0f},
        {251, 123.0f, 224.0f},
    }, -1},
    {{
        {112, 72.0f, 170.0f},
        {257, 42.0f, 224.0f},
        {258, 60.0f, 224.0f},
        {259, 78.0f, 224.0f},
        {258, 96.0f, 224.0f},
        {260, 114.0f, 224.0f},
        {261, 132.0f, 224.0f},
    }, -1},
    {{
        {99, 76.0f, 174.0f},
        {271, 60.0f, 224.0f},
        {272, 78.0f, 224.0f},
        {237, 96.0f, 224.0f},
        {238, 114.0f, 224.0f},
    }, -1},
    {{
        {100, 76.0f, 174.0f},
        {271, 60.0f, 224.0f},
        {272, 78.0f, 224.0f},
        {222, 96.0f, 224.0f},
        {265, 114.0f, 224.0f},
    }, -1},
    {{
        {101, 76.0f, 174.0f},
        {271, 60.0f, 224.0f},
        {272, 78.0f, 224.0f},
        {262, 96.0f, 224.0f},
        {265, 114.0f, 224.0f},
    }, -1},
    {{
        {102, 76.0f, 174.0f},
        {271, 51.0f, 224.0f},
        {272, 69.0f, 224.0f},
        {239, 87.0f, 224.0f},
        {240, 105.0f, 224.0f},
        {222, 123.0f, 224.0f},
    }, -1},
    {{
        {155, 72.0f, 170.0f},
        {273, 33.0f, 224.0f},
        {290, 33.0f, 240.0f},
        {291, 51.0f, 240.0f},
        {274, 51.0f, 224.0f},
        {275, 69.0f, 224.0f},
        {292, 69.0f, 240.0f},
        {276, 87.0f, 224.0f},
        {293, 87.0f, 240.0f},
        {277, 105.0f, 224.0f},
        {294, 105.0f, 240.0f},
        {278, 123.0f, 224.0f},
        {295, 123.0f, 240.0f},
        {297, 141.0f, 224.0f},
        {313, 141.0f, 240.0f},
    }, -1},
    {{
        {113, 72.0f, 170.0f},
        {227, 42.0f, 224.0f},
        {228, 60.0f, 224.0f},
        {242, 78.0f, 224.0f},
        {243, 96.0f, 224.0f},
        {221, 114.0f, 224.0f},
        {244, 132.0f, 224.0f},
    }, -1},
    {{
        {114, 72.0f, 170.0f},
        {227, 42.0f, 224.0f},
        {228, 60.0f, 224.0f},
        {242, 78.0f, 224.0f},
        {243, 96.0f, 224.0f},
        {221, 114.0f, 224.0f},
        {244, 132.0f, 224.0f},
    }, -1},
    {{
        {130, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {131, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {132, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {133, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {134, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {135, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {136, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {137, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {138, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {139, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {140, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {141, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {{
        {121, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {122, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {123, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {124, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {125, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {126, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {127, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {128, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {129, 72.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {{
        {116, 64.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {117, 64.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {118, 64.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {119, 64.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {{
        {120, 64.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {{
        {142, 64.0f, 170.0f},
        {252, 60.0f, 224.0f},
        {253, 78.0f, 224.0f},
        {254, 96.0f, 224.0f},
        {255, 114.0f, 224.0f},
    }, -1},
    {-1, -1, -1, -1},
    {{
        {151, 75.0f, 172.0f},
    }, -1},
    {{
        {151, 94.0f, 172.0f},
    }, -1},
    {{
        {151, 94.0f, 172.0f},
        {151, 75.0f, 172.0f},
    }, -1},
    {{
        {152, 75.0f, 172.0f},
    }, -1},
    {{
        {152, 88.0f, 172.0f},
    }, -1},
    {{
        {152, 100.0f, 172.0f},
    }, -1},
    {{
        {152, 75.0f, 172.0f},
        {152, 88.0f, 172.0f},
    }, -1},
    {{
        {152, 88.0f, 172.0f},
        {152, 100.0f, 172.0f},
    }, -1},
    {{
        {152, 75.0f, 172.0f},
        {152, 88.0f, 172.0f},
        {152, 100.0f, 172.0f},
    }, -1},
    {{
        {152, 68.0f, 172.0f},
    }, -1},
    {{
        {152, 83.0f, 172.0f},
    }, -1},
    {{
        {152, 98.0f, 172.0f},
    }, -1},
    {{
        {152, 112.0f, 172.0f},
    }, -1},
    {{
        {152, 68.0f, 172.0f},
        {152, 83.0f, 172.0f},
    }, -1},
    {{
        {152, 83.0f, 172.0f},
        {152, 98.0f, 172.0f},
    }, -1},
    {{
        {152, 98.0f, 172.0f},
        {152, 112.0f, 172.0f},
    }, -1},
    {{
        {152, 68.0f, 172.0f},
        {152, 83.0f, 172.0f},
        {152, 98.0f, 172.0f},
    }, -1},
    {{
        {152, 83.0f, 172.0f},
        {152, 98.0f, 172.0f},
        {152, 112.0f, 172.0f},
    }, -1},
    {{
        {152, 68.0f, 172.0f},
        {152, 83.0f, 172.0f},
        {152, 98.0f, 172.0f},
        {152, 112.0f, 172.0f},
    }, -1},
    {{
        {154, 68.0f, 172.0f},
    }, -1},
    {{
        {154, 79.0f, 172.0f},
    }, -1},
    {{
        {154, 91.0f, 172.0f},
    }, -1},
    {{
        {154, 102.0f, 172.0f},
    }, -1},
    {{
        {154, 113.0f, 172.0f},
    }, -1},
    {{
        {154, 68.0f, 172.0f},
        {154, 79.0f, 172.0f},
    }, -1},
    {{
        {154, 79.0f, 172.0f},
        {154, 91.0f, 172.0f},
    }, -1},
    {{
        {154, 91.0f, 172.0f},
        {154, 102.0f, 172.0f},
    }, -1},
    {{
        {154, 102.0f, 172.0f},
        {154, 113.0f, 172.0f},
    }, -1},
    {{
        {154, 68.0f, 172.0f},
        {154, 79.0f, 172.0f},
        {154, 91.0f, 172.0f},
    }, -1},
    {{
        {154, 79.0f, 172.0f},
        {154, 91.0f, 172.0f},
        {154, 102.0f, 172.0f},
    }, -1},
    {{
        {154, 91.0f, 172.0f},
        {154, 102.0f, 172.0f},
        {154, 113.0f, 172.0f},
    }, -1},
    {{
        {154, 68.0f, 172.0f},
        {154, 79.0f, 172.0f},
        {154, 91.0f, 172.0f},
        {154, 102.0f, 172.0f},
    }, -1},
    {{
        {154, 79.0f, 172.0f},
        {154, 91.0f, 172.0f},
        {154, 102.0f, 172.0f},
        {154, 113.0f, 172.0f},
    }, -1},
    {{
        {154, 68.0f, 172.0f},
        {154, 79.0f, 172.0f},
        {154, 91.0f, 172.0f},
        {154, 102.0f, 172.0f},
        {154, 113.0f, 172.0f},
    }, -1},
    {{
        {362, 192.0f, 160.0f},
        {362, 192.0f, 192.0f},
        {362, 192.0f, 224.0f},
        {362, 192.0f, 256.0f},
        {362, 192.0f, 288.0f},
        {362, 192.0f, 320.0f},
        {362, 224.0f, 160.0f},
        {362, 224.0f, 192.0f},
        {362, 224.0f, 224.0f},
        {362, 224.0f, 256.0f},
        {362, 224.0f, 288.0f},
        {362, 224.0f, 320.0f},
        {362, 256.0f, 224.0f},
        {362, 256.0f, 256.0f},
        {362, 256.0f, 288.0f},
        {362, 256.0f, 320.0f},
        {362, 288.0f, 224.0f},
        {362, 288.0f, 256.0f},
        {362, 288.0f, 288.0f},
        {362, 288.0f, 320.0f},
        {362, 320.0f, 224.0f},
        {362, 320.0f, 256.0f},
        {362, 320.0f, 288.0f},
        {362, 320.0f, 320.0f},
        {362, 352.0f, 224.0f},
        {362, 352.0f, 256.0f},
        {362, 352.0f, 288.0f},
        {362, 352.0f, 320.0f},
        {362, 384.0f, 160.0f},
        {362, 384.0f, 192.0f},
        {362, 384.0f, 224.0f},
        {362, 384.0f, 256.0f},
        {362, 384.0f, 288.0f},
        {362, 384.0f, 320.0f},
        {362, 416.0f, 320.0f},
        {362, 416.0f, 288.0f},
        {362, 416.0f, 256.0f},
        {362, 416.0f, 224.0f},
        {362, 416.0f, 192.0f},
        {362, 416.0f, 160.0f},
        {361, 256.0f, 160.0f},
        {371, 248.0f, 218.0f},
        {373, 272.0f, 252.0f},
        {375, 352.0f, 252.0f},
    }, -1},
    {{
        {370, 248.0f, 218.0f},
    }, -1},
    {{
        {372, 272.0f, 252.0f},
        {374, 352.0f, 252.0f},
        {149, 227.0f, 288.0f},
    }, -1},
    {{
        {372, 272.0f, 252.0f},
        {374, 352.0f, 252.0f},
        {150, 227.0f, 288.0f},
    }, -1},
    {{
        {368, 149.0f, 192.0f},
        {364, 405.0f, 192.0f},
        {365, 437.0f, 192.0f},
        {363, 405.0f, 256.0f},
        {366, 437.0f, 256.0f},
        {367, 469.0f, 256.0f},
    }, -1},
    {{
        {376, 221.0f, 222.0f},
    }, -1},
    {{
        {372, 272.0f, 252.0f},
        {374, 352.0f, 252.0f},
    }, -1},
    {{
        {329, 238.0f, 347.0f},
        {330, 254.0f, 347.0f},
        {331, 270.0f, 347.0f},
        {332, 286.0f, 347.0f},
        {333, 302.0f, 347.0f},
        {334, 318.0f, 347.0f},
        {335, 334.0f, 347.0f},
        {336, 350.0f, 347.0f},
        {337, 366.0f, 347.0f},
        {338, 382.0f, 347.0f},
        {339, 398.0f, 347.0f},
    }, -1},
    {{
        {308, 288.0f, 320.0f},
        {309, 304.0f, 320.0f},
        {310, 320.0f, 320.0f},
        {311, 336.0f, 320.0f},
        {324, 288.0f, 336.0f},
        {325, 304.0f, 336.0f},
        {326, 320.0f, 336.0f},
        {327, 336.0f, 336.0f},
        {340, 288.0f, 352.0f},
        {341, 304.0f, 352.0f},
        {342, 320.0f, 352.0f},
        {343, 336.0f, 352.0f},
        {356, 288.0f, 368.0f},
        {357, 304.0f, 368.0f},
        {358, 320.0f, 368.0f},
        {359, 336.0f, 368.0f},
    }, -1},
};
