#include <stddef.h>
#include "014f54_sprite.h"

struct prof02 {
    int table[11];
    struct { ResourceGroupSpriteEntry sprites[10]; int end; } g0;
    struct { ResourceGroupSpriteEntry sprites[7]; int end; } g1;
    struct { ResourceGroupSpriteEntry sprites[11]; int end; } g2;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g3;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g4;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g5;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g6;
    struct { ResourceGroupSpriteEntry sprites[8]; int end; } g7;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g8;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g9;
};

struct prof02 prof02 = {
    {
        offsetof(struct prof02, g0) / 4,
        offsetof(struct prof02, g1) / 4,
        offsetof(struct prof02, g2) / 4,
        offsetof(struct prof02, g3) / 4,
        offsetof(struct prof02, g4) / 4,
        offsetof(struct prof02, g5) / 4,
        offsetof(struct prof02, g6) / 4,
        offsetof(struct prof02, g7) / 4,
        offsetof(struct prof02, g8) / 4,
        offsetof(struct prof02, g9) / 4,
        0,
    },
    {{
        {0, 96.0f, 64.0f},
        {1, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
        {6, 248.0f, 267.0f},
        {6, 286.0f, 267.0f},
        {6, 324.0f, 267.0f},
        {6, 362.0f, 267.0f},
    }, -1},
    {{
        {2, 96.0f, 64.0f},
        {3, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
        {6, 248.0f, 267.0f},
    }, -1},
    {{
        {4, 96.0f, 64.0f},
        {243, 96.0f, 176.0f},
        {5, 288.0f, 64.0f},
        {244, 288.0f, 176.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
        {6, 248.0f, 267.0f},
        {6, 286.0f, 267.0f},
        {6, 324.0f, 267.0f},
    }, -1},
    {{
        {245, 96.0f, 64.0f},
        {246, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
    }, -1},
    {{
        {247, 96.0f, 64.0f},
        {248, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
    {{
        {82, 96.0f, 64.0f},
        {83, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
    {{
        {84, 96.0f, 64.0f},
        {85, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
    {{
        {86, 96.0f, 64.0f},
        {164, 96.0f, 176.0f},
        {87, 288.0f, 64.0f},
        {165, 288.0f, 176.0f},
        {165, 288.0f, 176.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
    {{
        {166, 96.0f, 64.0f},
        {167, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
    {{
        {168, 96.0f, 64.0f},
        {169, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
};
