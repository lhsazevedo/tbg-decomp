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
        /* [0] */ offsetof(struct vms, g0) / 4,
        /* [1] */ offsetof(struct vms, g1) / 4,
        /* [2] */ offsetof(struct vms, g2) / 4,
        /* [3] */ offsetof(struct vms, g3) / 4,
        /* [4] */ offsetof(struct vms, g4) / 4,
        /* [5] */ offsetof(struct vms, g5) / 4,
        /* [6] */ offsetof(struct vms, g6) / 4,
        /* [7] */ offsetof(struct vms, g7) / 4,
        /* [8] */ offsetof(struct vms, g8) / 4,
        /* [9] */ offsetof(struct vms, g9) / 4,
        /* [10] */ 0,
    },
    {   /* g0 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 13,
                /* x_0x04, y_0x08 */ 235.0f, 64.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 1,
                /* x_0x04, y_0x08 */ 192.0f, 104.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 1,
                /* x_0x04, y_0x08 */ 262.0f, 104.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 1,
                /* x_0x04, y_0x08 */ 332.0f, 104.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 1,
                /* x_0x04, y_0x08 */ 402.0f, 104.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 1,
                /* x_0x04, y_0x08 */ 192.0f, 200.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 1,
                /* x_0x04, y_0x08 */ 262.0f, 200.0f,
            },
            {   /* [7] */
                /* sprite_no_0x00 */ 1,
                /* x_0x04, y_0x08 */ 332.0f, 200.0f,
            },
            {   /* [8] */
                /* sprite_no_0x00 */ 1,
                /* x_0x04, y_0x08 */ 402.0f, 200.0f,
            },
            {   /* [9] */
                /* sprite_no_0x00 */ 9,
                /* x_0x04, y_0x08 */ 200.0f, 132.0f,
            },
            {   /* [10] */
                /* sprite_no_0x00 */ 9,
                /* x_0x04, y_0x08 */ 269.0f, 132.0f,
            },
            {   /* [11] */
                /* sprite_no_0x00 */ 10,
                /* x_0x04, y_0x08 */ 341.0f, 132.0f,
            },
            {   /* [12] */
                /* sprite_no_0x00 */ 10,
                /* x_0x04, y_0x08 */ 411.0f, 132.0f,
            },
            {   /* [13] */
                /* sprite_no_0x00 */ 11,
                /* x_0x04, y_0x08 */ 200.0f, 227.0f,
            },
            {   /* [14] */
                /* sprite_no_0x00 */ 11,
                /* x_0x04, y_0x08 */ 269.0f, 227.0f,
            },
            {   /* [15] */
                /* sprite_no_0x00 */ 12,
                /* x_0x04, y_0x08 */ 341.0f, 227.0f,
            },
            {   /* [16] */
                /* sprite_no_0x00 */ 12,
                /* x_0x04, y_0x08 */ 411.0f, 227.0f,
            },
            {   /* [17] */
                /* sprite_no_0x00 */ 14,
                /* x_0x04, y_0x08 */ 215.0f, 132.0f,
            },
            {   /* [18] */
                /* sprite_no_0x00 */ 14,
                /* x_0x04, y_0x08 */ 355.0f, 132.0f,
            },
            {   /* [19] */
                /* sprite_no_0x00 */ 14,
                /* x_0x04, y_0x08 */ 355.0f, 227.0f,
            },
            {   /* [20] */
                /* sprite_no_0x00 */ 14,
                /* x_0x04, y_0x08 */ 215.0f, 227.0f,
            },
            {   /* [21] */
                /* sprite_no_0x00 */ 15,
                /* x_0x04, y_0x08 */ 287.0f, 132.0f,
            },
            {   /* [22] */
                /* sprite_no_0x00 */ 15,
                /* x_0x04, y_0x08 */ 424.0f, 132.0f,
            },
            {   /* [23] */
                /* sprite_no_0x00 */ 15,
                /* x_0x04, y_0x08 */ 424.0f, 227.0f,
            },
            {   /* [24] */
                /* sprite_no_0x00 */ 15,
                /* x_0x04, y_0x08 */ 285.0f, 227.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g1 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 0,
                /* x_0x04, y_0x08 */ 192.0f, 104.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 9,
                /* x_0x04, y_0x08 */ 200.0f, 132.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 14,
                /* x_0x04, y_0x08 */ 215.0f, 132.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g2 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 0,
                /* x_0x04, y_0x08 */ 262.0f, 104.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 9,
                /* x_0x04, y_0x08 */ 269.0f, 132.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 15,
                /* x_0x04, y_0x08 */ 285.0f, 132.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g3 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 0,
                /* x_0x04, y_0x08 */ 332.0f, 104.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 10,
                /* x_0x04, y_0x08 */ 341.0f, 132.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 14,
                /* x_0x04, y_0x08 */ 355.0f, 132.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g4 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 0,
                /* x_0x04, y_0x08 */ 402.0f, 104.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 10,
                /* x_0x04, y_0x08 */ 411.0f, 132.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 15,
                /* x_0x04, y_0x08 */ 427.0f, 132.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g5 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 0,
                /* x_0x04, y_0x08 */ 192.0f, 200.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 11,
                /* x_0x04, y_0x08 */ 200.0f, 227.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 14,
                /* x_0x04, y_0x08 */ 215.0f, 227.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g6 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 0,
                /* x_0x04, y_0x08 */ 262.0f, 200.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 11,
                /* x_0x04, y_0x08 */ 269.0f, 227.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 15,
                /* x_0x04, y_0x08 */ 285.0f, 227.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g7 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 0,
                /* x_0x04, y_0x08 */ 332.0f, 200.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 12,
                /* x_0x04, y_0x08 */ 341.0f, 227.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 14,
                /* x_0x04, y_0x08 */ 355.0f, 227.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g8 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 0,
                /* x_0x04, y_0x08 */ 402.0f, 200.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 12,
                /* x_0x04, y_0x08 */ 411.0f, 227.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 15,
                /* x_0x04, y_0x08 */ 424.0f, 227.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g9 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 2,
                /* x_0x04, y_0x08 */ 0.0f, 0.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 3,
                /* x_0x04, y_0x08 */ 16.0f, 0.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 3,
                /* x_0x04, y_0x08 */ 32.0f, 0.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 4,
                /* x_0x04, y_0x08 */ 48.0f, 0.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 8,
                /* x_0x04, y_0x08 */ 0.0f, 16.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 8,
                /* x_0x04, y_0x08 */ 0.0f, 32.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 8,
                /* x_0x04, y_0x08 */ 0.0f, 48.0f,
            },
            {   /* [7] */
                /* sprite_no_0x00 */ 8,
                /* x_0x04, y_0x08 */ 0.0f, 64.0f,
            },
            {   /* [8] */
                /* sprite_no_0x00 */ 5,
                /* x_0x04, y_0x08 */ 0.0f, 80.0f,
            },
            {   /* [9] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 16.0f, 80.0f,
            },
            {   /* [10] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 32.0f, 80.0f,
            },
            {   /* [11] */
                /* sprite_no_0x00 */ 7,
                /* x_0x04, y_0x08 */ 48.0f, 80.0f,
            },
            {   /* [12] */
                /* sprite_no_0x00 */ 8,
                /* x_0x04, y_0x08 */ 56.0f, 16.0f,
            },
            {   /* [13] */
                /* sprite_no_0x00 */ 8,
                /* x_0x04, y_0x08 */ 56.0f, 32.0f,
            },
            {   /* [14] */
                /* sprite_no_0x00 */ 8,
                /* x_0x04, y_0x08 */ 56.0f, 48.0f,
            },
            {   /* [15] */
                /* sprite_no_0x00 */ 8,
                /* x_0x04, y_0x08 */ 56.0f, 64.0f,
            },
        },
        /* end */ -1,
    },
};
