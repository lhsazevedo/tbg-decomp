#include <stddef.h>
#include "014f54_sprite.h"

struct prof06 {
    int table[11];
    struct { ResourceGroupSpriteEntry sprites[4]; int end; } g0;
    struct { ResourceGroupSpriteEntry sprites[4]; int end; } g1;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g2;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g3;
    struct { ResourceGroupSpriteEntry sprites[12]; int end; } g4;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g5;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g6;
    struct { ResourceGroupSpriteEntry sprites[8]; int end; } g7;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g8;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g9;
};

struct prof06 prof06 = {
    {
        offsetof(struct prof06, g0) / 4,
        offsetof(struct prof06, g1) / 4,
        offsetof(struct prof06, g2) / 4,
        offsetof(struct prof06, g3) / 4,
        offsetof(struct prof06, g4) / 4,
        offsetof(struct prof06, g5) / 4,
        offsetof(struct prof06, g6) / 4,
        offsetof(struct prof06, g7) / 4,
        offsetof(struct prof06, g8) / 4,
        offsetof(struct prof06, g9) / 4,
        0,
    },
    {{
        {0, 96.0f, 64.0f},
        {1, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
    }, -1},
    {{
        {2, 96.0f, 64.0f},
        {3, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
    }, -1},
    {{
        {4, 96.0f, 64.0f},
        {5, 288.0f, 64.0f},
        {257, 288.0f, 176.0f},
        {256, 96.0f, 176.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
    }, -1},
    {{
        {258, 96.0f, 64.0f},
        {259, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
    }, -1},
    {{
        {260, 96.0f, 64.0f},
        {261, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
        {6, 248.0f, 267.0f},
        {6, 286.0f, 267.0f},
        {6, 324.0f, 267.0f},
        {6, 362.0f, 267.0f},
        {6, 400.0f, 267.0f},
        {6, 438.0f, 267.0f},
    }, -1},
    {{
        {81, 96.0f, 64.0f},
        {82, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
    }, -1},
    {{
        {83, 96.0f, 64.0f},
        {84, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 210.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
    {{
        {85, 96.0f, 64.0f},
        {86, 288.0f, 64.0f},
        {163, 288.0f, 176.0f},
        {162, 96.0f, 176.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
    }, -1},
    {{
        {164, 96.0f, 64.0f},
        {165, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
    }, -1},
    {{
        {166, 96.0f, 64.0f},
        {167, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
};
