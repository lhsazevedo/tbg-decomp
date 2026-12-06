#include "0289ac_pedestrians.h"

extern PedGroupSpawnSpec g0[];

PedGroupDef table[] = {
    {   /* [0] */
        /* id_0x00     */ 0,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ g0,
    },
    {   /* [1] */
        /* id_0x00     */ -1,
        /* radius_0x04 */ 0.0f,
        /* specs_0x08  */ 0,
    },
};

PedGroupSpawnSpec g0[] = {
    {   /* [0] */
        /* nKindId_0x00  */ 0xffff,
        /* nKind_0x02    */ 0,
        /* nReverse_0x03 */ 0,
        /* flX_0x04      */ 0.0f,
        /* flZ_0x08      */ 0.0f,
    },
};
