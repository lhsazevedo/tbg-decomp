#include <stddef.h>
#include "014f54_sprite.h"

struct album {
    int table[15];
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g0;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g1;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g2;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g3;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g4;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g5;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g6;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g7;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g8;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g9;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g10;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g11;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g12;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g13;
};

struct album album = {
    {
        offsetof(struct album, g0) / 4,
        offsetof(struct album, g1) / 4,
        offsetof(struct album, g2) / 4,
        offsetof(struct album, g3) / 4,
        offsetof(struct album, g4) / 4,
        offsetof(struct album, g5) / 4,
        offsetof(struct album, g6) / 4,
        offsetof(struct album, g7) / 4,
        offsetof(struct album, g8) / 4,
        offsetof(struct album, g9) / 4,
        offsetof(struct album, g10) / 4,
        offsetof(struct album, g11) / 4,
        offsetof(struct album, g12) / 4,
        offsetof(struct album, g13) / 4,
        0,
    },
    {{
        {0, 73.0f, 65.0f},
    }, -1},
    {{
        {2, 102.0f, 134.0f},
    }, -1},
    {{
        {3, 253.0f, 138.0f},
    }, -1},
    {{
        {5, 419.0f, 145.0f},
    }, -1},
    {{
        {4, 120.0f, 307.0f},
    }, -1},
    {{
        {380, 243.0f, 284.0f},
    }, -1},
    {{
        {1, 409.0f, 239.0f},
    }, -1},
    {{
        {204, 162.0f, 40.0f},
    }, -1},
    {{
        {205, 116.0f, 40.0f},
        {300, 300.0f, 40.0f},
        {301, 484.0f, 40.0f},
        {302, 484.0f, 144.0f},
        {303, 484.0f, 248.0f},
        {304, 484.0f, 352.0f},
    }, -1},
    {{
        {129, 44.0f, 40.0f},
        {130, 548.0f, 40.0f},
        {131, 548.0f, 144.0f},
        {132, 548.0f, 248.0f},
        {133, 548.0f, 352.0f},
    }, -1},
    {{
        {54, 44.0f, 40.0f},
        {55, 548.0f, 40.0f},
        {56, 548.0f, 144.0f},
        {57, 548.0f, 248.0f},
        {58, 548.0f, 352.0f},
    }, -1},
    {{
        {379, 64.0f, 60.0f},
    }, -1},
    {{
        {299, 160.0f, 40.0f},
    }, -1},
    {{
        {6, 0.0f, 0.0f},
    }, -1},
};
