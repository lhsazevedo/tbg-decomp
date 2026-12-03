/* @library */
/* 8c076b5c: Shinobi's GDFSIF_.C (SG_GD), the GD file system's calls into its interface table. */
#include <shinobi.h>
#include <sg_ov.h>
#include "includes.h"
#include "076b5c_gdfsif.h"
#include "0756d8_gdfs.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

/* ====================
 * Initialized Globals
 * ====================
 */

/* 1.42J's keeps it outside USE_OVLIB, unused */
STATIC const UUID gdl_fs_lid = GDD_FS_LID;

STATIC GDFS_LIF *gdl_fs_lif = NULL;

/* ====================
 * Functions
 * ====================
 */

Sint32 gdFsReadW(Sint32 fad, Sint32 nsct, void *buf) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->ReadW(fad, nsct, buf);
    }
    return (Sint32)NULL;
}

Sint32 gdFsSetGlobalErr(Sint32 errstat) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->SetGlobalErr(errstat);
    }
    return (Sint32)NULL;
}

Sint32 gdFsGetGlobalErr(void) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->GetGlobalErr();
    }
    return (Sint32)NULL;
}

/* Sega's overlay build (USE_OVLIB) would open the library here instead */
Sint32 gdFsInitOvl(Sint32 max_open, void *gdfs_work, Sint32 max_dirent, void *dirbuf) {
    Sint32 ret;

    gdl_fs_lif = (GDFS_LIF *)&gdg_fs_lif_tbl;
    ret = gdl_fs_lif->Init(max_open, gdfs_work, max_dirent, dirbuf, gdl_fs_lif);
    return ret;
}

Sint32 gdFsReinit(void) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->Reinit();
    }
    return (Sint32)GDD_ERR_INIT;
}

void gdFsFinish(void) {
    if (gdl_fs_lif != NULL) {
        gdl_fs_lif->Finish();
        gdl_fs_lif = NULL;
    }
}

GDFS gdFsCreateHn(GDFS gdfs, Sint32 fid, Sint32 fad, Sint32 fsize) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->CreateHn(gdfs, fid, fad, fsize);
    }
    return (GDFS)NULL;
}

Sint32 gdFsLoadDir(const char *dirname, GDFS_DIRREC gf_dirrec) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->LoadDir(dirname, gf_dirrec);
    }
    return (Sint32)NULL;
}

Sint32 gdFsLoadDirFast(const char *dirname, GDFS_DIRREC gf_dirrec) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->LoadDirFast(dirname, gf_dirrec);
    }
    return (Sint32)NULL;
}

Sint32 gdFsSetDir(GDFS_DIRREC gf_dirrec) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->SetDir(gf_dirrec);
    }
    return (Sint32)NULL;
}

Sint32 gdFsGetDirInfo(const char *name, GDFS_DIRINFO *dirinfo) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->GetDirInfo(name, dirinfo);
    }
    return (Sint32)NULL;
}

GDFS gdFsOpen(const char *fname, GDFS_DIRREC gf_dirrec) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->Open(fname, gf_dirrec);
    }
    return (GDFS)NULL;
}

GDFS gdFsOpenFast(const char *fname, GDFS_DIRREC gf_dirrec) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->OpenFast(fname, gf_dirrec);
    }
    return (GDFS)NULL;
}

GDFS gdFsOpenRange(Sint32 stsct, Sint32 nsct) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->OpenRange(stsct, nsct);
    }
    return (GDFS)NULL;
}

GDFS gdFsGetWorkHn(void) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->GetWorkHn();
    }
    return (GDFS)NULL;
}

GDFS gdFsGetSysHn(void) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->GetSysHn();
    }
    return (GDFS)NULL;
}

void gdFsExecServer(void) {
    if (gdl_fs_lif != NULL) {
        gdl_fs_lif->ExecServer();
    }
}

void gdFsEntryErrFuncAll(GDFS_ERRFUNC erfunc, void *obj) {
    if (gdl_fs_lif != NULL) {
        gdl_fs_lif->EntryErrFuncAll(erfunc, obj);
    }
}

/* NAOMI's has no gdFsGetToc, and none of the gdFsDa* (CD-DA) calls */

Sint32 gdFsGetDrvStat(void) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->GetDrvStat();
    }
    return (Sint32)NULL;
}

Sint32 gdFsReqDrvStat(void) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->ReqDrvStat();
    }
    return (Sint32)NULL;
}

Bool gdFsIsTrayOpen(void) {
    if (gdl_fs_lif != NULL) {
        return gdl_fs_lif->IsTrayOpen();
    }
    return (Bool) false;
}
