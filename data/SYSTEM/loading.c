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
        /* [0] */ offsetof(struct loading, g0) / 4,
        /* [1] */ offsetof(struct loading, g1) / 4,
        /* [2] */ offsetof(struct loading, g2) / 4,
        /* [3] */ offsetof(struct loading, g3) / 4,
        /* [4] */ offsetof(struct loading, g4) / 4,
        /* [5] */ offsetof(struct loading, g5) / 4,
        /* [6] */ offsetof(struct loading, g6) / 4,
        /* [7] */ 0,
    },
    {   /* g0 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 0,
                /* x_0x04, y_0x08 */ 354.0f, 364.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g1 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 1,
                /* x_0x04, y_0x08 */ 389.0f, 404.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g2 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 2,
                /* x_0x04, y_0x08 */ 389.0f, 404.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g3 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 3,
                /* x_0x04, y_0x08 */ 389.0f, 404.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g4 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 4,
                /* x_0x04, y_0x08 */ 389.0f, 404.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g5 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 5,
                /* x_0x04, y_0x08 */ 389.0f, 404.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g6 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 6,
                /* x_0x04, y_0x08 */ 389.0f, 404.0f,
            },
        },
        /* end */ -1,
    },
};
