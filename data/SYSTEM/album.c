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
        /* [0] */ offsetof(struct album, g0) / 4,
        /* [1] */ offsetof(struct album, g1) / 4,
        /* [2] */ offsetof(struct album, g2) / 4,
        /* [3] */ offsetof(struct album, g3) / 4,
        /* [4] */ offsetof(struct album, g4) / 4,
        /* [5] */ offsetof(struct album, g5) / 4,
        /* [6] */ offsetof(struct album, g6) / 4,
        /* [7] */ offsetof(struct album, g7) / 4,
        /* [8] */ offsetof(struct album, g8) / 4,
        /* [9] */ offsetof(struct album, g9) / 4,
        /* [10] */ offsetof(struct album, g10) / 4,
        /* [11] */ offsetof(struct album, g11) / 4,
        /* [12] */ offsetof(struct album, g12) / 4,
        /* [13] */ offsetof(struct album, g13) / 4,
        /* [14] */ 0,
    },
    {   /* g0 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 0,
                /* x_0x04, y_0x08 */ 73.0f, 65.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g1 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 2,
                /* x_0x04, y_0x08 */ 102.0f, 134.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g2 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 3,
                /* x_0x04, y_0x08 */ 253.0f, 138.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g3 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 5,
                /* x_0x04, y_0x08 */ 419.0f, 145.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g4 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 4,
                /* x_0x04, y_0x08 */ 120.0f, 307.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g5 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 380,
                /* x_0x04, y_0x08 */ 243.0f, 284.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g6 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 1,
                /* x_0x04, y_0x08 */ 409.0f, 239.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g7 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 204,
                /* x_0x04, y_0x08 */ 162.0f, 40.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g8 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 205,
                /* x_0x04, y_0x08 */ 116.0f, 40.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 300,
                /* x_0x04, y_0x08 */ 300.0f, 40.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 301,
                /* x_0x04, y_0x08 */ 484.0f, 40.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 302,
                /* x_0x04, y_0x08 */ 484.0f, 144.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 303,
                /* x_0x04, y_0x08 */ 484.0f, 248.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 304,
                /* x_0x04, y_0x08 */ 484.0f, 352.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g9 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 129,
                /* x_0x04, y_0x08 */ 44.0f, 40.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 130,
                /* x_0x04, y_0x08 */ 548.0f, 40.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 131,
                /* x_0x04, y_0x08 */ 548.0f, 144.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 132,
                /* x_0x04, y_0x08 */ 548.0f, 248.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 133,
                /* x_0x04, y_0x08 */ 548.0f, 352.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g10 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 54,
                /* x_0x04, y_0x08 */ 44.0f, 40.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 55,
                /* x_0x04, y_0x08 */ 548.0f, 40.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 56,
                /* x_0x04, y_0x08 */ 548.0f, 144.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 57,
                /* x_0x04, y_0x08 */ 548.0f, 248.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 58,
                /* x_0x04, y_0x08 */ 548.0f, 352.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g11 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 379,
                /* x_0x04, y_0x08 */ 64.0f, 60.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g12 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 299,
                /* x_0x04, y_0x08 */ 160.0f, 40.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g13 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 0.0f, 0.0f,
            },
        },
        /* end */ -1,
    },
};
