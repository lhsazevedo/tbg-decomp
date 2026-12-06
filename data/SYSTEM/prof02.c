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
        /* [0] */ offsetof(struct prof02, g0) / 4,
        /* [1] */ offsetof(struct prof02, g1) / 4,
        /* [2] */ offsetof(struct prof02, g2) / 4,
        /* [3] */ offsetof(struct prof02, g3) / 4,
        /* [4] */ offsetof(struct prof02, g4) / 4,
        /* [5] */ offsetof(struct prof02, g5) / 4,
        /* [6] */ offsetof(struct prof02, g6) / 4,
        /* [7] */ offsetof(struct prof02, g7) / 4,
        /* [8] */ offsetof(struct prof02, g8) / 4,
        /* [9] */ offsetof(struct prof02, g9) / 4,
        /* [10] */ 0,
    },
    {   /* g0 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 0,
                /* x_0x04, y_0x08 */ 96.0f, 64.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 1,
                /* x_0x04, y_0x08 */ 288.0f, 64.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 96.0f, 267.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 134.0f, 267.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 172.0f, 267.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 210.0f, 267.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 248.0f, 267.0f,
            },
            {   /* [7] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 286.0f, 267.0f,
            },
            {   /* [8] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 324.0f, 267.0f,
            },
            {   /* [9] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 362.0f, 267.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g1 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 2,
                /* x_0x04, y_0x08 */ 96.0f, 64.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 3,
                /* x_0x04, y_0x08 */ 288.0f, 64.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 96.0f, 267.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 134.0f, 267.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 172.0f, 267.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 210.0f, 267.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 248.0f, 267.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g2 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 4,
                /* x_0x04, y_0x08 */ 96.0f, 64.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 243,
                /* x_0x04, y_0x08 */ 96.0f, 176.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 5,
                /* x_0x04, y_0x08 */ 288.0f, 64.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 244,
                /* x_0x04, y_0x08 */ 288.0f, 176.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 96.0f, 267.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 134.0f, 267.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 172.0f, 267.0f,
            },
            {   /* [7] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 210.0f, 267.0f,
            },
            {   /* [8] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 248.0f, 267.0f,
            },
            {   /* [9] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 286.0f, 267.0f,
            },
            {   /* [10] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 324.0f, 267.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g3 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 245,
                /* x_0x04, y_0x08 */ 96.0f, 64.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 246,
                /* x_0x04, y_0x08 */ 288.0f, 64.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 96.0f, 267.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 134.0f, 267.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 172.0f, 267.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 210.0f, 267.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g4 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 247,
                /* x_0x04, y_0x08 */ 96.0f, 64.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 248,
                /* x_0x04, y_0x08 */ 288.0f, 64.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 96.0f, 267.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 134.0f, 267.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 172.0f, 267.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g5 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 82,
                /* x_0x04, y_0x08 */ 96.0f, 64.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 83,
                /* x_0x04, y_0x08 */ 288.0f, 64.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 96.0f, 267.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 134.0f, 267.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 172.0f, 267.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g6 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 84,
                /* x_0x04, y_0x08 */ 96.0f, 64.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 85,
                /* x_0x04, y_0x08 */ 288.0f, 64.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 96.0f, 267.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 134.0f, 267.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 172.0f, 267.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g7 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 86,
                /* x_0x04, y_0x08 */ 96.0f, 64.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 164,
                /* x_0x04, y_0x08 */ 96.0f, 176.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 87,
                /* x_0x04, y_0x08 */ 288.0f, 64.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 165,
                /* x_0x04, y_0x08 */ 288.0f, 176.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 165,
                /* x_0x04, y_0x08 */ 288.0f, 176.0f,
            },
            {   /* [5] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 96.0f, 267.0f,
            },
            {   /* [6] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 134.0f, 267.0f,
            },
            {   /* [7] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 172.0f, 267.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g8 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 166,
                /* x_0x04, y_0x08 */ 96.0f, 64.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 167,
                /* x_0x04, y_0x08 */ 288.0f, 64.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 96.0f, 267.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 134.0f, 267.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 172.0f, 267.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g9 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 168,
                /* x_0x04, y_0x08 */ 96.0f, 64.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 169,
                /* x_0x04, y_0x08 */ 288.0f, 64.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 96.0f, 267.0f,
            },
            {   /* [3] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 134.0f, 267.0f,
            },
            {   /* [4] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 172.0f, 267.0f,
            },
        },
        /* end */ -1,
    },
};
