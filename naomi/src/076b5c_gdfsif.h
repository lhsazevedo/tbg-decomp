/* 8c076b5c: Shinobi's GDFSIF_.C (SG_GD), with Sega's gdfs.h library interface. */
#ifndef _076B5C_GDFSIF_H
#define _076B5C_GDFSIF_H

#include <shinobi.h>
#include <sg_gd.h>

/* GDFS_'s gdFs*G functions, which the gdFs* calls go through */
struct GDS_FS_LIF {
    /* COM interface compatibility */
    void *(*QueryInterface)();
    void (*AddRef)();
    void (*Release)();
    Sint32 (*Init)(Sint32, void *, Sint32, void *, GDFS_LIF *);
    Sint32 (*Reinit)(void);
    void (*Finish)(void);
    Sint32 (*SetGlobalErr)(Sint32);
    Sint32 (*ReadW)(Sint32, Sint32, void *);
    Sint32 (*LoadDir)(const char *, GDFS_DIRREC);
    Sint32 (*LoadDirFast)(const char *, GDFS_DIRREC);
    Sint32 (*SetDir)(GDFS_DIRREC);
    Sint32 (*GetDirInfo)(const char *, GDFS_DIRINFO *);
    GDFS (*GetWorkHn)(void);
    GDFS (*GetSysHn)(void);
    GDFS (*CreateHn)(GDFS, Sint32, Sint32, Sint32);
    GDFS (*Open)(const char *, GDFS_DIRREC);
    GDFS (*OpenFast)(const char *, GDFS_DIRREC);
    GDFS (*OpenRange)(Sint32, Sint32);
    void (*ExecServer)(void);
    Sint32 (*GetGlobalErr)(void);
    Sint32 (*GetToc)(Sint32, void *);
    Sint32 (*GetDrvStat)(void);
    Sint32 (*ReqDrvStat)(void);
    Sint32 (*DaPlay)(Sint32, Sint32, Sint32);
    Sint32 (*DaPlaySct)(Sint32, Sint32, Sint32);
    Sint32 (*DaStop)(void);
    Sint32 (*DaPause)(void);
    Sint32 (*DaRelease)(Sint32);
    Sint32 (*DaGetInfo)(GDFS_DAINFO *);
    void (*EntryErrFuncAll)(GDFS_ERRFUNC, void *);
    Bool (*IsTrayOpen)(void);
};

Sint32 gdFsReadW(Sint32 fad, Sint32 nsct, void *buf);
Sint32 gdFsSetGlobalErr(Sint32 errstat);
Sint32 gdFsGetGlobalErr(void);
GDFS gdFsCreateHn(GDFS gdfs, Sint32 fid, Sint32 fad, Sint32 fsize);
Sint32 gdFsLoadDirFast(const char *dirname, GDFS_DIRREC gf_dirrec);
GDFS gdFsOpenFast(const char *fname, GDFS_DIRREC gf_dirrec);

#endif /* _076B5C_GDFSIF_H */
