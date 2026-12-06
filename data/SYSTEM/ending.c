#include <stddef.h>
#include "014f54_sprite.h"

struct ending {
    int table[6];
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g0;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g1;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g2;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g3;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g4;
};

struct ending ending = {
    {
        offsetof(struct ending, g0) / 4,
        offsetof(struct ending, g1) / 4,
        offsetof(struct ending, g2) / 4,
        offsetof(struct ending, g3) / 4,
        offsetof(struct ending, g4) / 4,
        0,
    },
    {{
        {0, 192.0f, 32.0f},
    }, -1},
    {{
        {1, 192.0f, 32.0f},
    }, -1},
    {{
        {34, 168.0f, 32.0f},
    }, -1},
    {{
        {129, 144.0f, 32.0f},
    }, -1},
    {{
        {35, 0.0f, 0.0f},
        {36, 192.0f, 0.0f},
        {37, 384.0f, 0.0f},
    }, -1},
};
