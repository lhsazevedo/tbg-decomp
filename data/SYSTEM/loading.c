#include <stddef.h>
#include "014f54_sprite.h"

struct loading {
    int table[8];
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g0;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g1;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g2;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g3;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g4;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g5;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g6;
};

struct loading loading = {
    {
        offsetof(struct loading, g0) / 4,
        offsetof(struct loading, g1) / 4,
        offsetof(struct loading, g2) / 4,
        offsetof(struct loading, g3) / 4,
        offsetof(struct loading, g4) / 4,
        offsetof(struct loading, g5) / 4,
        offsetof(struct loading, g6) / 4,
        0,
    },
    {{
        {0, 354.0f, 364.0f},
    }, -1},
    {{
        {1, 389.0f, 404.0f},
    }, -1},
    {{
        {2, 389.0f, 404.0f},
    }, -1},
    {{
        {3, 389.0f, 404.0f},
    }, -1},
    {{
        {4, 389.0f, 404.0f},
    }, -1},
    {{
        {5, 389.0f, 404.0f},
    }, -1},
    {{
        {6, 389.0f, 404.0f},
    }, -1},
};
