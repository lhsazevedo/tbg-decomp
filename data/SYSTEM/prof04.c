#include <stddef.h>
#include "014f54_sprite.h"

struct prof04 {
    int table[11];
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g0;
    struct { ResourceGroupSpriteEntry sprites[9]; int end; } g1;
    struct { ResourceGroupSpriteEntry sprites[11]; int end; } g2;
    struct { ResourceGroupSpriteEntry sprites[7]; int end; } g3;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g4;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g5;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g6;
    struct { ResourceGroupSpriteEntry sprites[7]; int end; } g7;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g8;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g9;
};

struct prof04 prof04 = {
    {
        offsetof(struct prof04, g0) / 4,
        offsetof(struct prof04, g1) / 4,
        offsetof(struct prof04, g2) / 4,
        offsetof(struct prof04, g3) / 4,
        offsetof(struct prof04, g4) / 4,
        offsetof(struct prof04, g5) / 4,
        offsetof(struct prof04, g6) / 4,
        offsetof(struct prof04, g7) / 4,
        offsetof(struct prof04, g8) / 4,
        offsetof(struct prof04, g9) / 4,
        0,
    },
    {{
        {0, 96.0f, 64.0f},
        {1, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
    {{
        {2, 96.0f, 64.0f},
        {3, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
        {6, 248.0f, 267.0f},
        {6, 286.0f, 267.0f},
        {6, 324.0f, 267.0f},
    }, -1},
    {{
        {4, 96.0f, 64.0f},
        {5, 288.0f, 64.0f},
        {258, 288.0f, 176.0f},
        {257, 96.0f, 176.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
        {6, 248.0f, 267.0f},
        {6, 286.0f, 267.0f},
        {6, 324.0f, 267.0f},
    }, -1},
    {{
        {259, 96.0f, 64.0f},
        {260, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
        {6, 248.0f, 267.0f},
    }, -1},
    {{
        {261, 96.0f, 64.0f},
        {262, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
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
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
    }, -1},
    {{
        {85, 96.0f, 64.0f},
        {86, 288.0f, 64.0f},
        {164, 288.0f, 176.0f},
        {163, 96.0f, 176.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
    {{
        {165, 96.0f, 64.0f},
        {166, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
    {{
        {167, 96.0f, 64.0f},
        {168, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
};
