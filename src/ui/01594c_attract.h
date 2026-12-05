/* 8c01594c: the attract loop's demo playback */
#ifndef _01594C_ATTRACT_H
#define _01594C_ATTRACT_H

#include "version.h"

void AttractStart_8c0159ac();

#if defined(NAOMI_ENABLE_DEMO_BUS_CAMERA) || defined(NAOMI_ADD_ATTRACT_GUIDE)
#include "015ab8_title.h"

/* NAOMI's own. */
typedef struct {
    /* 1 gives the demo the bus camera. */
    int busCamera_0x00;
    /* add_demo.pvm and its parts. */
    ResourceGroup res_0x04;
} AttractOverlay;

extern AttractOverlay var_8c1d9094;
#endif

#ifdef NAOMI_ADD_ATTRACT_GUIDE

void AttractRequestAssets_8c02817c(void);
void AttractClearBusCamera_8c0281ba(void);
void AttractInstallGuide_8c028bd0(void);
#endif

#endif /* _01594C_ATTRACT_H */
