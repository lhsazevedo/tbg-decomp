#include <stddef.h>
#include "014f54_sprite.h"

struct prof01 {
    int table[13];
    struct { ResourceGroupSpriteEntry sprites[5]; int end; } g0;
    struct { ResourceGroupSpriteEntry sprites[2]; int end; } g1;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g2;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g3;
    struct { ResourceGroupSpriteEntry sprites[6]; int end; } g4;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g5;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g6;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g7;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g8;
    struct { ResourceGroupSpriteEntry sprites[1]; int end; } g9;
    struct { ResourceGroupSpriteEntry sprites[4]; int end; } g10;
    struct { ResourceGroupSpriteEntry sprites[4]; int end; } g11;
};

struct prof01 prof01 = {
    {
        /* [0] */ offsetof(struct prof01, g0) / 4,
        /* [1] */ offsetof(struct prof01, g1) / 4,
        /* [2] */ offsetof(struct prof01, g2) / 4,
        /* [3] */ offsetof(struct prof01, g3) / 4,
        /* [4] */ offsetof(struct prof01, g4) / 4,
        /* [5] */ offsetof(struct prof01, g5) / 4,
        /* [6] */ offsetof(struct prof01, g6) / 4,
        /* [7] */ offsetof(struct prof01, g7) / 4,
        /* [8] */ offsetof(struct prof01, g8) / 4,
        /* [9] */ offsetof(struct prof01, g9) / 4,
        /* [10] */ offsetof(struct prof01, g10) / 4,
        /* [11] */ offsetof(struct prof01, g11) / 4,
        /* [12] */ 0,
    },
    {   /* g0 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 0,
                /* x_0x04, y_0x08 */ 0.0f, 0.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 18,
                /* x_0x04, y_0x08 */ 512.0f, 0.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 19,
                /* x_0x04, y_0x08 */ 512.0f, 128.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 20,
                /* x_0x04, y_0x08 */ 512.0f, 256.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 21,
                /* x_0x04, y_0x08 */ 512.0f, 384.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g1 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 30,
                /* x_0x04, y_0x08 */ 218.0f, 64.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 17,
                /* x_0x04, y_0x08 */ 96.0f, 128.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g2 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 32,
                /* x_0x04, y_0x08 */ 0.0f, 0.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g3 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 33,
                /* x_0x04, y_0x08 */ 0.0f, 0.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g4 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 24,
                /* x_0x04, y_0x08 */ 321.0f, 394.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 22,
                /* x_0x04, y_0x08 */ 96.0f, 394.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 26,
                /* x_0x04, y_0x08 */ 171.0f, 394.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 28,
                /* x_0x04, y_0x08 */ 246.0f, 394.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 36,
                /* x_0x04, y_0x08 */ 197.0f, 370.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 35,
                /* x_0x04, y_0x08 */ 128.0f, 418.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g5 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 23,
                /* x_0x04, y_0x08 */ 96.0f, 394.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g6 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 27,
                /* x_0x04, y_0x08 */ 171.0f, 394.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g7 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 29,
                /* x_0x04, y_0x08 */ 246.0f, 394.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g8 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 25,
                /* x_0x04, y_0x08 */ 321.0f, 394.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g9 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 31,
                /* x_0x04, y_0x08 */ 0.0f, 0.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g10 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 40,
                /* x_0x04, y_0x08 */ 442.0f, 394.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 41,
                /* x_0x04, y_0x08 */ 474.0f, 394.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 42,
                /* x_0x04, y_0x08 */ 506.0f, 394.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 43,
                /* x_0x04, y_0x08 */ 538.0f, 394.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g11 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 44,
                /* x_0x04, y_0x08 */ 442.0f, 394.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 45,
                /* x_0x04, y_0x08 */ 474.0f, 394.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 46,
                /* x_0x04, y_0x08 */ 506.0f, 394.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 47,
                /* x_0x04, y_0x08 */ 538.0f, 394.0f,
            },
        },
        /* end */ -1,
    },
};
