/* 8c0756d8: Shinobi's GDFS_.C (SG_GD), the GD file system, with what it uses of Sega's private gdfs.h, gd_ctl.h, gdfs_dir.h and gdDec.h. */
#ifndef _0756D8_GDFS_H
#define _0756D8_GDFS_H

#include <shinobi.h>
#include <sg_gd.h>

/* {AC19E50A-0797-11d2-ACD3-00104B2AE8D5} */
#define GDD_FS_LID {                                              \
    (Uint32)0xac19e50a, (Uint16)0x797, (Uint16)0x11d2,            \
    {                                                             \
        (Uint8)0xac, (Uint8)0xd3, (Uint8)0x0, (Uint8)0x10,        \
        (Uint8)0x4b, (Uint8)0x2a, (Uint8)0xe8, (Uint8)0xd5,       \
    }                                                             \
}

/* The gdFs*G functions, which the gdFs* calls go through */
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

/* Device control function table */
struct GDS_DCF {
    Sint32 (*dcf_init)(void);
    Sint32 (*dcf_read)(Sint32, Sint32, void *, Sint32);
    Sint32 (*dcf_reqgdrd)(Sint32, Sint32);
    Sint32 (*dcf_trans32)(Sint32, void *, Sint32);
    Sint32 (*dcf_stat)(Sint32, void *);
    void (*dcf_stop)(Sint32);
    Sint32 (*dcf_seek)(Sint32);
    Sint32 (*dcf_reset)(void);
    Sint32 (*dcf_getdrvstat)(void *);
    Sint32 (*dcf_chkdmatrans)(Sint32, Sint32 *);
    Sint32 (*dcf_daplay)(Sint32, Sint32, Sint32);
    Sint32 (*dcf_daplay2)(Sint32, Sint32, Sint32);
    Sint32 (*dcf_dapause)(void);
    Sint32 (*dcf_darelease)(Sint32);
    Sint32 (*dcf_gettoc)(Sint32, void *);
    Sint32 (*dcf_getscd)(Sint32, Sint32, void *);
    Sint32 (*dcf_svr)(void);
    void (*dcf_sftreset)(void);
    Sint32 (*dcf_reqstat)(Sint32 *, Sint32 *, Sint32 *, Sint32 *);
    Sint32 (*dcf_getver)(Sint8 *);
};

typedef struct {
    Uint32 Track;
    Uint32 Min;
    Uint32 Sec;
    Uint32 Frame;
    Uint32 Toc;
    Uint32 Index;
} GD_DEC_SUBCODE;

extern const GDFS_LIF gdg_fs_lif_tbl;

Sint32 gdFsGetLE4(Uint8 *cp);
Sint32 gdFsReadWG(Sint32 fad, Sint32 nsct, void *buf);

/* shinobi.lib's gdfshn_, gdfsdir_ and gdDec_ */
GDFS gdFsReopenHn(GDFS gdfs, Sint32 fid, Sint32 fad, Sint32 fsize);
Sint32 gdFsWaitCompleteReq(GDFS gdfs);
void gdFsMemcpy(void *src, void *dst, Sint32 len);
Sint32 gdFsSearchName(const char *name, GDFS_DIRREC gf_dirrec, Sint32 mode);
Sint32 gdFsGetDirEnt(void *buf, Sint32 fad, GDFS_DIRREC gf_dirrec, Sint32 size);
Sint32 gdFsSearchPath(void *buf, Sint32 ptfad, Sint32 ptsize, const char *pathname);
Sint32 gdDecSubcode(Sint8 *buf, GD_DEC_SUBCODE *subcode);

#endif /* _0756D8_GDFS_H */
