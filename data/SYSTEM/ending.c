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
        /* [0] */ offsetof(struct ending, g0) / 4,
        /* [1] */ offsetof(struct ending, g1) / 4,
        /* [2] */ offsetof(struct ending, g2) / 4,
        /* [3] */ offsetof(struct ending, g3) / 4,
        /* [4] */ offsetof(struct ending, g4) / 4,
        /* [5] */ 0,
    },
    {   /* g0 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 0,
                /* x_0x04, y_0x08 */ 192.0f, 32.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g1 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 1,
                /* x_0x04, y_0x08 */ 192.0f, 32.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g2 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 34,
                /* x_0x04, y_0x08 */ 168.0f, 32.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g3 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 129,
                /* x_0x04, y_0x08 */ 144.0f, 32.0f,
            },
        },
        /* end */ -1,
    },
    {   /* g4 */
        {
            {   /* [0] */
                /* sprite_no_0x00 */ 35,
                /* x_0x04, y_0x08 */ 0.0f, 0.0f,
            },
            {   /* [1] */
                /* sprite_no_0x00 */ 36,
                /* x_0x04, y_0x08 */ 192.0f, 0.0f,
            },
            {   /* [2] */
                /* sprite_no_0x00 */ 37,
                /* x_0x04, y_0x08 */ 384.0f, 0.0f,
            },
        },
        /* end */ -1,
    },
};
