/* 8c029acc */
#ifndef _029ACC_SCENE_OBJECTS_H
#define _029ACC_SCENE_OBJECTS_H

#include <shinobi.h>

/* A type-1 row's DAT file (*.BAD): a header, then one child-visibility
 * bitmask per animation step. */
#define DAT_BLOB(n) struct { \
    int nNodes_0x00;                   /* mask bit n is child n; bit 0 unused */ \
    int framesPerStep_0x04; \
    int stepCount_0x08; \
    int step_0x0c; \
    int tick_0x10; \
    Uint32 *masks_0x14; \
    NJS_TEXLIST *texlist_0x18; \
    NJS_CNK_OBJECT *model_0x1c; \
    Uint32 masks_0x20[n];              /* stepCount_0x08 entries */ \
}

typedef DAT_BLOB(1) DatBlob;

void SceneObjectsClearAssetRequestTable_8c029acc(void);
void SceneObjectsFreeAssetRequests_8c029cfe(void);
void SceneObjectsStartAssetRequests_8c029ad4(int *table);
void SceneObjectsInstall_8c02a6ac(void);

#endif // _029ACC_SCENE_OBJECTS_H
