/* 8c076b5c: Shinobi's GDFSIF_.C (SG_GD). */
#ifndef _076B5C_GDFSIF_H
#define _076B5C_GDFSIF_H

#include <shinobi.h>
#include <sg_gd.h>

Sint32 gdFsReadW(Sint32 fad, Sint32 nsct, void *buf);
Sint32 gdFsSetGlobalErr(Sint32 errstat);
Sint32 gdFsGetGlobalErr(void);
GDFS gdFsCreateHn(GDFS gdfs, Sint32 fid, Sint32 fad, Sint32 fsize);
Sint32 gdFsLoadDirFast(const char *dirname, GDFS_DIRREC gf_dirrec);
GDFS gdFsOpenFast(const char *fname, GDFS_DIRREC gf_dirrec);

#endif /* _076B5C_GDFSIF_H */
