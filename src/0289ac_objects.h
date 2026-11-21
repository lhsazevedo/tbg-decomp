/* 8c0289ac */
#ifndef _0289AC_OBJECTS_H
#define _0289AC_OBJECTS_H

#include <shinobi.h>

#include "014a9c_tasks.h"

typedef struct {
    int active_0x00;
    int wanted_0x04;   /* in the active preset; a group no longer wanted tears itself down */
    Task *list_0x08;
} PedGroupEntry;

extern int var_activePedPreset_8c22822c;
extern PedGroupEntry *var_pedGroups_8c228230;
extern int var_pedGroupCount_8c228234; /* -1 when not loaded */

void ObjectsInstallPedestrianGroups_8c0296d6(void);
void ObjectsUninstallPedestrianGroups_8c0297da(void);
void ObjectsInstallRouteArrows_8c029920(void);
void ObjectsClearAssetRequestTable_8c029acc(void);
void ObjectsFreeAssetRequests_8c029cfe(void);
void ObjectsRelocatePedGroupLists_8c028dd0(void *handle);
void ObjectsRelocatePedGroupDefs_8c028de8(void *handle);
void ObjectsStartAssetRequests_8c029ad4(int *table);
void ObjectsInstall_8c02a6ac(void);

extern NJS_TEXANIM init_pedestrianTexAnims_8c04623c[];

#endif // _0289AC_OBJECTS_H
