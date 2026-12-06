#include <stddef.h>
#include "014f54_sprite.h"

struct prof03 {
    int table[11];
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g0;
    struct { ResourceGroupSpriteEntry sprites[8]; int end; } g1;
    struct { ResourceGroupSpriteEntry sprites[7]; int end; } g2;
    struct { ResourceGroupSpriteEntry sprites[7]; int end; } g3;
    struct { ResourceGroupSpriteEntry sprites[4]; int end; } g4;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g5;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g6;
    struct { ResourceGroupSpriteEntry sprites[8]; int end; } g7;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g8;
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g9;
};

struct prof03 prof03 = {
    {
        offsetof(struct prof03, g0) / 4,
        offsetof(struct prof03, g1) / 4,
        offsetof(struct prof03, g2) / 4,
        offsetof(struct prof03, g3) / 4,
        offsetof(struct prof03, g4) / 4,
        offsetof(struct prof03, g5) / 4,
        offsetof(struct prof03, g6) / 4,
        offsetof(struct prof03, g7) / 4,
        offsetof(struct prof03, g8) / 4,
        offsetof(struct prof03, g9) / 4,
        0,
    },
    {{
        {0, 96.0f, 64.0f},
        {1, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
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
    }, -1},
    {{
        {4, 96.0f, 64.0f},
        {5, 288.0f, 64.0f},
        {176, 288.0f, 176.0f},
        {175, 96.0f, 176.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
    {{
        {177, 96.0f, 64.0f},
        {178, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
        {6, 210.0f, 267.0f},
        {6, 248.0f, 267.0f},
    }, -1},
    {{
        {179, 96.0f, 64.0f},
        {180, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
    }, -1},
    {{
        {269, 96.0f, 64.0f},
        {270, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
    {{
        {271, 96.0f, 64.0f},
        {272, 288.0f, 64.0f},
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
    {{
        {273, 96.0f, 64.0f},
        {274, 288.0f, 64.0f},
        {82, 288.0f, 176.0f},
        {81, 96.0f, 176.0f},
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
        {6, 96.0f, 267.0f},
        {6, 134.0f, 267.0f},
        {6, 172.0f, 267.0f},
    }, -1},
};
