#include <stddef.h>
#include "014f54_sprite.h"

struct prof01 {
    int table[13];
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g0;
    struct { ResourceGroupSpriteEntry sprites[2]; int end; } g1;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g2;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g3;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g4;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g5;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g6;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g7;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g8;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g9;
    struct { ResourceGroupSpriteEntry sprites[4]; int end; } g10;
    struct { ResourceGroupSpriteEntry sprites[4]; int end; } g11;
};

struct prof01 prof01 = {
    {
        offsetof(struct prof01, g0) / 4,
        offsetof(struct prof01, g1) / 4,
        offsetof(struct prof01, g2) / 4,
        offsetof(struct prof01, g3) / 4,
        offsetof(struct prof01, g4) / 4,
        offsetof(struct prof01, g5) / 4,
        offsetof(struct prof01, g6) / 4,
        offsetof(struct prof01, g7) / 4,
        offsetof(struct prof01, g8) / 4,
        offsetof(struct prof01, g9) / 4,
        offsetof(struct prof01, g10) / 4,
        offsetof(struct prof01, g11) / 4,
        0,
    },
    {{
        {0, 0.0f, 0.0f},
        {18, 512.0f, 0.0f},
        {19, 512.0f, 128.0f},
        {20, 512.0f, 256.0f},
        {21, 512.0f, 384.0f},
    }, -1},
    {{
        {30, 218.0f, 64.0f},
        {17, 96.0f, 128.0f},
    }, -1},
    {{
        {32, 0.0f, 0.0f},
    }, -1},
    {{
        {33, 0.0f, 0.0f},
    }, -1},
    {{
        {24, 321.0f, 394.0f},
        {22, 96.0f, 394.0f},
        {26, 171.0f, 394.0f},
        {28, 246.0f, 394.0f},
        {36, 197.0f, 370.0f},
        {35, 128.0f, 418.0f},
    }, -1},
    {{
        {23, 96.0f, 394.0f},
    }, -1},
    {{
        {27, 171.0f, 394.0f},
    }, -1},
    {{
        {29, 246.0f, 394.0f},
    }, -1},
    {{
        {25, 321.0f, 394.0f},
    }, -1},
    {{
        {31, 0.0f, 0.0f},
    }, -1},
    {{
        {40, 442.0f, 394.0f},
        {41, 474.0f, 394.0f},
        {42, 506.0f, 394.0f},
        {43, 538.0f, 394.0f},
    }, -1},
    {{
        {44, 442.0f, 394.0f},
        {45, 474.0f, 394.0f},
        {46, 506.0f, 394.0f},
        {47, 538.0f, 394.0f},
    }, -1},
};
