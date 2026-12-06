#include <stddef.h>
#include "014f54_sprite.h"

struct vms {
    int table[11];
    struct { ResourceGroupSpriteEntry sprites[25]; int end; } g0;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g1;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g2;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g3;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g4;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g5;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g6;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g7;
    struct { ResourceGroupSpriteEntry sprites[3]; int end; } g8;
    struct { ResourceGroupSpriteEntry sprites[16]; int end; } g9;
};

struct vms vms = {
    {
        offsetof(struct vms, g0) / 4,
        offsetof(struct vms, g1) / 4,
        offsetof(struct vms, g2) / 4,
        offsetof(struct vms, g3) / 4,
        offsetof(struct vms, g4) / 4,
        offsetof(struct vms, g5) / 4,
        offsetof(struct vms, g6) / 4,
        offsetof(struct vms, g7) / 4,
        offsetof(struct vms, g8) / 4,
        offsetof(struct vms, g9) / 4,
        0,
    },
    {{
        {13, 235.0f, 64.0f},
        {1, 192.0f, 104.0f},
        {1, 262.0f, 104.0f},
        {1, 332.0f, 104.0f},
        {1, 402.0f, 104.0f},
        {1, 192.0f, 200.0f},
        {1, 262.0f, 200.0f},
        {1, 332.0f, 200.0f},
        {1, 402.0f, 200.0f},
        {9, 200.0f, 132.0f},
        {9, 269.0f, 132.0f},
        {10, 341.0f, 132.0f},
        {10, 411.0f, 132.0f},
        {11, 200.0f, 227.0f},
        {11, 269.0f, 227.0f},
        {12, 341.0f, 227.0f},
        {12, 411.0f, 227.0f},
        {14, 215.0f, 132.0f},
        {14, 355.0f, 132.0f},
        {14, 355.0f, 227.0f},
        {14, 215.0f, 227.0f},
        {15, 287.0f, 132.0f},
        {15, 424.0f, 132.0f},
        {15, 424.0f, 227.0f},
        {15, 285.0f, 227.0f},
    }, -1},
    {{
        {0, 192.0f, 104.0f},
        {9, 200.0f, 132.0f},
        {14, 215.0f, 132.0f},
    }, -1},
    {{
        {0, 262.0f, 104.0f},
        {9, 269.0f, 132.0f},
        {15, 285.0f, 132.0f},
    }, -1},
    {{
        {0, 332.0f, 104.0f},
        {10, 341.0f, 132.0f},
        {14, 355.0f, 132.0f},
    }, -1},
    {{
        {0, 402.0f, 104.0f},
        {10, 411.0f, 132.0f},
        {15, 427.0f, 132.0f},
    }, -1},
    {{
        {0, 192.0f, 200.0f},
        {11, 200.0f, 227.0f},
        {14, 215.0f, 227.0f},
    }, -1},
    {{
        {0, 262.0f, 200.0f},
        {11, 269.0f, 227.0f},
        {15, 285.0f, 227.0f},
    }, -1},
    {{
        {0, 332.0f, 200.0f},
        {12, 341.0f, 227.0f},
        {14, 355.0f, 227.0f},
    }, -1},
    {{
        {0, 402.0f, 200.0f},
        {12, 411.0f, 227.0f},
        {15, 424.0f, 227.0f},
    }, -1},
    {{
        {2, 0.0f, 0.0f},
        {3, 16.0f, 0.0f},
        {3, 32.0f, 0.0f},
        {4, 48.0f, 0.0f},
        {8, 0.0f, 16.0f},
        {8, 0.0f, 32.0f},
        {8, 0.0f, 48.0f},
        {8, 0.0f, 64.0f},
        {5, 0.0f, 80.0f},
        {6, 16.0f, 80.0f},
        {6, 32.0f, 80.0f},
        {7, 48.0f, 80.0f},
        {8, 56.0f, 16.0f},
        {8, 56.0f, 32.0f},
        {8, 56.0f, 48.0f},
        {8, 56.0f, 64.0f},
    }, -1},
};
