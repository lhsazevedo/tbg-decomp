/* @library */
/* 8c0756d8: Shinobi's GDFS_.C (SG_GD), the GD file system: NAOMI's "rmFs" Ver 1.07 build of the leak's 1.09. */
#include <shinobi.h>
#include <sg_gd.h>
#include <sg_chain.h>
#include <sg_ov.h>
#include <machine.h>
#include "includes.h"
#include "0756d8_gdfs.h"
#include "0a6344.h"
#include "0a6e14.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

#define FAD_OF_PVD 0x0b06e
#define SCT_SIZE 2048
#define LSN_START 0x96

#define GDD_FS_PRIO_VBLNK 0x50
#define GDD_FS_PRIO_G1DMAE 0x10

#define GDD_FS_VERSION_NO 0x01
#define GDD_FS_REVISION_NO 0x06

#define GDD_FS_HNDACT_IDLE 0
#define GDD_FS_HNDACT_READ 1
#define GDD_FS_HNDACT_ABORT 3
#define GDD_FS_HNDACT_GDRD 4
#define GDD_FS_HNDACT_GETSCD 7

#define GDD_STAT_FATAL 64
#define GDD_STAT_CONTINUE 65
#define GDD_STAT_SMPBUSY 67

#define GDD_FS_SVR_NORMAL 0
#define GDD_FS_SVR_NOVSYNC 1

/* ISO 9660 primary volume descriptor */
#define PVD_ROOTDIRREC 0x9c
#define PVD_ROOTDIRREC_FADL (PVD_ROOTDIRREC + 0x02)
#define PVD_ROOTDIRREC_LENL (PVD_ROOTDIRREC + 0x0a)
#define PVD_PATHTBLSIZE_L 0x84
#define PVD_LOC_PATHTBL_L 0x8c

#define GDC_DISC_GDROM 0x80
#define GDC_WAIT_INTERNAL 0x00

#define GDD_DEC_ERR_NOERR 0

/* ====================
 * Type Declarations
 * ====================
 */

typedef void (*GDC_FUNC)(void *);

/* ====================
 * Non-initialized Globals
 * ====================
 */

STATIC char gdg_gdcver[32];

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC Sint32 gdFsSetGlobalErrG(Sint32 errstat);
STATIC Sint32 gdFsInitG(Sint32 max_open, void *gdfs_work, Sint32 max_dirent, void *dirbuf, GDFS_LIF *lif);
STATIC Sint32 gdFsReinitG(void);
STATIC void gdFsFinishG(void);
STATIC Sint32 gdFsLoadDirG(const char *dirname, GDFS_DIRREC gf_dirrec);
STATIC Sint32 gdFsLoadDirFastG(const char *dirname, GDFS_DIRREC gf_dirrec);
STATIC Sint32 gdFsSetDirG(GDFS_DIRREC gf_dirrec);
STATIC Sint32 gdFsGetDirInfoG(const char *name, GDFS_DIRINFO *dirinfo);
STATIC GDFS gdFsGetWorkHnG(void);
STATIC GDFS gdFsGetSysHnG(void);
STATIC GDFS gdFsCreateHnG(GDFS gdfs, Sint32 fid, Sint32 fad, Sint32 fsize);
STATIC GDFS gdFsOpenG(const char *fname, GDFS_DIRREC gf_dirrec);
STATIC GDFS gdFsOpenFastG(const char *fname, GDFS_DIRREC gf_dirrec);
STATIC GDFS gdFsOpenRangeG(Sint32 stsct, Sint32 nsct);
STATIC void gdFsExecServerG(void);
STATIC Sint32 gdFsGetGlobalErrG(void);
STATIC Sint32 gdFsGetDrvStatG(void);
STATIC Sint32 gdFsReqDrvStatG(void);
STATIC void gdFsEntryErrFuncAllG(GDFS_ERRFUNC erfunc, void *obj);
STATIC Bool gdFsIsTrayOpenG(void);

/* ====================
 * Initialized Globals
 * ====================
 */

const char * const gdgFsBuild = "\nrmFs Ver 1.07 Build:Apr 22 1999 12:49:33\n";

/* NAOMI's build has no TOC or CD-DA functions */
const GDFS_LIF gdg_fs_lif_tbl = {
    NULL, /* QueryInterface */
    NULL, /* AddRef */
    NULL, /* Release */
    gdFsInitG,
    gdFsReinitG,
    gdFsFinishG,
    gdFsSetGlobalErrG,
    gdFsReadWG,
    gdFsLoadDirG,
    gdFsLoadDirFastG,
    gdFsSetDirG,
    gdFsGetDirInfoG,
    gdFsGetWorkHnG,
    gdFsGetSysHnG,
    gdFsCreateHnG,
    gdFsOpenG,
    gdFsOpenFastG,
    gdFsOpenRangeG,
    gdFsExecServerG,
    gdFsGetGlobalErrG,
    NULL, /* GetToc */
    gdFsGetDrvStatG,
    gdFsReqDrvStatG,
    NULL, /* DaPlay */
    NULL, /* DaPlaySct */
    NULL, /* DaStop */
    NULL, /* DaPause */
    NULL, /* DaRelease */
    NULL, /* DaGetInfo */
    gdFsEntryErrFuncAllG,
    gdFsIsTrayOpenG,
};

STATIC GDFS_WORK *gd_wk = NULL;

STATIC SYCHAIN gdl_chid_vblk = (SYCHAIN)NULL;
STATIC SYCHAIN gdl_chid_g1dmae = (SYCHAIN)NULL;

const Sint32 gdg_fs_pvd = FAD_OF_PVD;
const Sint32 gdg_fs_def_tmode = GDD_FS_TMODE_DMA;

/* ====================
 * Functions
 * ====================
 */

Sint32 gdFsGetLE4(Uint8 *cp)
{
    Uint32 val;

    val = (*cp & 0xff) | ((*(cp + 1) & 0xff) << 8)
            | ((*(cp + 2) & 0xff) << 16) | ((*(cp + 3) & 0xff) << 24);

    return (Sint32)val;
}

STATIC Sint32 gdFsCheckMedia(void *pvdbuf)
{
    Sint8 *chkcode = "CD001";
    Sint8 *cp = (Sint8 *)pvdbuf + 1;
    Sint32 i;

    for (i = 0; i < 5; i++) {
        if (*chkcode++ != *cp++) return (Sint32)FALSE;
    }

    return (Sint32)TRUE;
}

STATIC Sint32 gdFsSetGlobalErrG(Sint32 errstat)
{
    gd_wk->errstat = errstat;

    return (Sint32)TRUE;
}

STATIC Sint32 gdFsGetStatG(void)
{
    Sint32 err[3];
    Sint32 ret;
    Sint32 hn;
    GDFS wkhn;

    /* start of critical path */
    gd_wk->f_svr = GDD_FS_SVR_NOVSYNC;

    wkhn = gd_wk->now_work;

    hn = (wkhn == NULL) ? 0 : wkhn->gdchn;
    ret = gd_wk->dcf->dcf_stat(hn, (void *)err);

    if (wkhn != NULL) {
        switch (ret) {
        case GDD_STAT_IDLE:
        case GDD_STAT_COMPLETE:
            {
                Sint32 oldact = wkhn->act;

                gd_wk->now_work = NULL;
                wkhn->stat = (Sint16)ret;
                wkhn->gdchn = 0;
                wkhn->act = (Sint16)GDD_FS_HNDACT_IDLE;

                if (ret == GDD_STAT_COMPLETE) {
                    if (oldact == GDD_FS_HNDACT_READ) {
                        wkhn->trnsed = *err;
                        wkhn->ofs += wkhn->rsize;
                        wkhn->trflag = (Sint16)GDD_FS_TRANS_COMPLETE;

                        if (wkhn->rdendcb != NULL) {
                            wkhn->rdendcb(wkhn->rdcb_1st);
                        }

                    } else if (oldact == GDD_FS_HNDACT_ABORT) {
                        wkhn->trflag = (Sint16)GDD_FS_TRANS_COMPLETE;

                    } else if (oldact == GDD_FS_HNDACT_GDRD) {
                        wkhn->trnsed = wkhn->trsize;
                        wkhn->ofs += wkhn->rsize;

                        wkhn->trflag = (Sint16)GDD_FS_TRANS_COMPLETE;

                    } else if (oldact == GDD_FS_HNDACT_GETSCD) {
                        Sint32 rv;
                        GD_DEC_SUBCODE scd;

                        rv = gdDecSubcode((Sint8 *)gd_wk->sctbuf, &scd);

                        if (rv != GDD_DEC_ERR_NOERR) {
                            wkhn->stat = (Sint16)GDD_STAT_ERR;
                            wkhn->err = (Sint16)GDD_ERR_READ;
                            wkhn->ex_errcode = 0;

                            goto _ErrCallBack;
                        } else {
                            ((GDFS_DAINFO *)wkhn->fad)->track = scd.Track;
                            ((GDFS_DAINFO *)wkhn->fad)->min = scd.Min;
                            ((GDFS_DAINFO *)wkhn->fad)->sec = scd.Sec;
                            ((GDFS_DAINFO *)wkhn->fad)->frame = scd.Frame;
                            ((GDFS_DAINFO *)wkhn->fad)->fad = scd.Toc & 0x00FFFFFF;
                        }
                    }
                }
            }
            break;

        case GDD_STAT_CONTINUE:
            {
                Sint32 size;
                Sint32 chk;

                chk = gd_wk->dcf->dcf_chkdmatrans(wkhn->gdchn, (Sint32 *)&size);

                if (chk == 0) {
                    /* finished transferring */
                    if (size > 0) wkhn->trflag = (Sint16)GDD_FS_TRANS_READY;
                    else wkhn->trflag = (Sint16)GDD_FS_TRANS_COMPLETE;

                    wkhn->trnsed = wkhn->trsize;

                } else if (chk == 1) {
                    /* transferring */
                    wkhn->trnsed = size;
                }
            }
            break;

        case GDD_STAT_BUSY:
            /* the gdc wait stat */
            wkhn->gdchn_wait = *(err + 2);

            if (wkhn->act == GDD_FS_HNDACT_READ) {
                wkhn->trnsed = *err;
            }
            break;

        case GDD_STAT_SMPBUSY:
            break;

        case GDD_STAT_ERR:
        case GDD_STAT_FATAL:
            wkhn->stat = (Sint16)ret;
            wkhn->err = (Sint16)*err;
            wkhn->ex_errcode = *(err + 1);
            wkhn->gdchn = 0;
            gd_wk->now_work = NULL;

            /* tray open */
            {
                if (wkhn->err == GDD_ERR_NOTREADY) {
                    if (wkhn->ex_errcode == 0x003a) {
                        Sint32 drvstat;

                        drvstat = gdFsGetDrvStatG();
                        if (drvstat == GDD_DRVSTAT_OPEN ||
                            drvstat == GDD_DRVSTAT_BUSY) {
                            wkhn->err = (Sint16)GDD_ERR_TRAYOPEND;
                        }

                    } else if (wkhn->ex_errcode == 0x0104) {
                        wkhn->err = (Sint16)GDD_ERR_CHECKBUSY;
                    }
                }
            }

_ErrCallBack:
            if (wkhn->err == GDD_ERR_TRAYOPEND || wkhn->err == GDD_ERR_UNITATTENT) {
                gd_wk->istray = true;
            }

            if (gd_wk->g_errcb != NULL) {
                gd_wk->g_errcb(gd_wk->g_errcb_1st, (Sint32)wkhn->err);
            }

            if (wkhn->errcb != NULL) {
                wkhn->errcb(wkhn->errcb_1st, (Sint32)wkhn->err);
            }

            break;

        default:
            /* illegal */
            wkhn->stat = (Uint8)ret;
            wkhn->gdchn = 0;
            gd_wk->now_work = NULL;

            break;
        }
    }

    /* end of critical path */
    gd_wk->f_svr = GDD_FS_SVR_NORMAL;

    return ret;
}

Sint32 gdFsReadWG(Sint32 fad, Sint32 nsct, void *buf)
{
    GDFS gdfs;
    Sint32 ret;

    gdfs = gdFsReopenHn(gd_wk->syshdl, (Sint32)0, fad, nsct * SCT_SIZE);
    if (gdfs == NULL) return (Sint32)GDD_ERR_BUSY;

    ret = gdFsRead(gdfs, nsct, buf);

    return ret;
}

STATIC void gdFsHdlG1DmaEnd(void *arg)
{
    GDFS wkhn;
    GDC_FUNC gdcf;
    void *obj;

    wkhn = ((GDFS_WORK *)arg)->now_work;
    gdcf = NULL;
    obj = NULL;

    if (wkhn != NULL) {
        if (wkhn->trendcb != NULL) {
            gdcf = (GDC_FUNC)wkhn->trendcb;
            obj = wkhn->trcb_1st;
        }
    }

    /* Sega's gdGdcG1DmaEnd */
    FUN_8c0a69e2(gdcf, obj);
}

STATIC void gdFsHdlExecServer(void *arg)
{
    if (((GDFS_WORK *)arg)->f_svr != GDD_FS_SVR_NOVSYNC) gdFsExecServerG();
}

STATIC Sint32 gdFsInitSub(void)
{
    Sint32 rv;
    int imask;

    do {
        Sint32 ret;

        /* start of critical path */
        imask = get_imask();
        set_imask(15);

        if (gdl_chid_vblk == (SYCHAIN)NULL)
            gdl_chid_vblk = syChainAddHandler((SY_CHAIN_EVENT)SYD_CHAIN_EVENT_IML6_VBLANK,
                        gdFsHdlExecServer, (Uint32)GDD_FS_PRIO_VBLNK, (Void *)gd_wk);
        if (gdl_chid_g1dmae == (SYCHAIN)NULL)
            gdl_chid_g1dmae = syChainAddHandler((SY_CHAIN_EVENT)SYD_CHAIN_EVENT_IML4_CDDMAE,
                        gdFsHdlG1DmaEnd, (Uint32)GDD_FS_PRIO_G1DMAE, (Void *)gd_wk);

        /* reset the device */
        {
            Sint32 gdch;
            Sint32 dstat[2];
            GDFS syhn;

            syhn = gdFsReopenHn(gd_wk->syshdl, (Sint32)0, (Sint32)0, (Sint32)0);
            if (syhn == NULL) { rv = GDD_ERR_RESET; break; }

            gdch = gd_wk->dcf->dcf_reset();
            if (gdch == 0) { rv = GDD_ERR_RESET; break; }

            syhn->gdchn = gdch;
            syhn->stat = (Sint16)GDD_STAT_BUSY;
            syhn->wk->now_work = syhn;

            ret = gdFsWaitCompleteReq(syhn);

            if (gd_wk->dcf->dcf_getdrvstat((void *)dstat) == FALSE) {
                rv = GDD_ERR_RESET; break;
            }

            if (ret != GDD_ERR_OK) {
                if (ret == GDD_ERR_NOTREADY && *dstat == GDD_DRVSTAT_OPEN) {
                    rv = GDD_ERR_TRAYOPEND;
                } else {
                    rv = ret;
                }
                break;
            }

            if (*(dstat + 1) != GDC_DISC_GDROM) {
                rv = GDD_ERR_DISC;
                break;
            }
        }

        /* get the version */
        {
            Sint32 gdch;
            GDFS syhn;

            syhn = gdFsReopenHn(gd_wk->syshdl, (Sint32)0, (Sint32)0, (Sint32)0);
            if (syhn == NULL) { rv = GDD_ERR_RESET; break; }

            gd_wk->gdc_ver = 0;
            gdch = gd_wk->dcf->dcf_getver((Sint8 *)gdg_gdcver);
            if (gdch != 0) {
                syhn->gdchn = gdch;
                syhn->stat = (Sint16)GDD_STAT_BUSY;
                syhn->wk->now_work = syhn;

                ret = gdFsWaitCompleteReq(syhn);
                if (ret == GDD_ERR_OK) {
                    gd_wk->gdc_ver |= (*(gdg_gdcver + 12) - '0') << 16;
                    gd_wk->gdc_ver |= (*(gdg_gdcver + 14) - '0') << 8;
                    gd_wk->gdc_ver |= (*(gdg_gdcver + 15) - '0');
                }
            }
        }

        /* read the PVD */
        ret = gdFsReadWG(gdg_fs_pvd, (Sint32)1, (void *)gd_wk->sctbuf);
        if (ret != GDD_ERR_OK) {
            rv = GDD_ERR_MOUNT; break;
        }

        if (gdFsCheckMedia((void *)gd_wk->sctbuf) == FALSE) {
            rv = GDD_ERR_DISC; break;
        }

        gd_wk->pathtbl_fad = gdFsGetLE4(((Uint8 *)gd_wk->sctbuf) + PVD_LOC_PATHTBL_L);
        gd_wk->pathtbl_fad += LSN_START;
        gd_wk->pathtbl_size = gdFsGetLE4(((Uint8 *)gd_wk->sctbuf) + PVD_PATHTBLSIZE_L);

        {
            Sint32 sct, rootsize;

            sct = gdFsGetLE4(((Uint8 *)gd_wk->sctbuf) + PVD_ROOTDIRREC_FADL);
            sct += LSN_START;
            rootsize = gdFsGetLE4(((Uint8 *)gd_wk->sctbuf) + PVD_ROOTDIRREC_LENL);

            /* invalidate the directory cache */
            gd_wk->curdir->dir_fad = 0;

            ret = gdFsGetDirEnt((void *)gd_wk->sctbuf, sct, gd_wk->curdir, rootsize);
            if (ret == GDD_ERR_DIROVER) {
                rv = ret;
                break;

            } else if (ret != GDD_ERR_OK) {
                rv = GDD_ERR_MOUNT;
                break;
            }
        }

        if (gd_wk->curdir->dir_num == (Uint32)0) {
            rv = GDD_ERR_DISC;
            break;
        }

        gd_wk->f_init = (Sint16)TRUE;
        rv = GDD_ERR_OK;

    } while (0);

    /* end of critical path */
    set_imask(imask);

    return rv;
}

Sint32 gdFsInit(Sint32 max_open, void *gdfs_work, Sint32 max_dirent, void *dirbuf)
{
    return gdFsInitOvl(max_open, gdfs_work, max_dirent, dirbuf);
}

STATIC Sint32 gdFsInitG(Sint32 max_open, void *gdfs_work, Sint32 max_dirent, void *dirbuf, GDFS_LIF *lif)
{
    Sint32 i;
    GD_DCF *g_dcf;

    /* already initialized? */
    if (gd_wk != NULL) {
        if (gd_wk->f_init == (Sint16)TRUE) {
            return (Sint32)GDD_ERR_OK;
        }
    }

    if (((Sint32)gdfs_work) & 0x1f) {
        return (Sint32)GDD_ERR_32ALIGN;
    }

    /* Sega's gdFsGetGdDcf */
    g_dcf = FUN_8c0a7084();

    g_dcf->dcf_init();

    {
        int imask;

        /* start of critical path */
        imask = get_imask();
        set_imask(15);

        gd_wk = gdfs_work;
        gd_wk->f_init = (Sint16)FALSE;
        gd_wk->f_svr = GDD_FS_SVR_NORMAL;
        gd_wk->max_open = max_open;
        gd_wk->curdir = gdFsCreateDirhn(dirbuf, max_dirent);
        gd_wk->dcf = g_dcf;
        gd_wk->now_work = NULL;
        gd_wk->daplayed = (Sint16)0;
        gd_wk->g_errcb = NULL;
        gd_wk->istray = false;
        gd_wk->liftbl = lif;
        {
            GDFS_HANDLE *hp;

            for (i = 0, hp = &gd_wk->hndlist[0]; i < gd_wk->max_open + 1; i++, hp++) {
                hp->used = (Sint16)OFF;
                hp->wk = gd_wk;
            }
        }
        gd_wk->syshdl = &gd_wk->hndlist[0];
        gd_wk->hndtbl = &gd_wk->hndlist[1];

        gdFsCreateHnG(gd_wk->syshdl, (Sint32)0, (Sint32)0, (Sint32)0);

        /* end of critical path */
        set_imask(imask);
    }

    return gdFsInitSub();
}

STATIC Sint32 gdFsReinitG(void)
{
    Sint32 i;

    if (gd_wk == NULL) {
        return (Sint32)GDD_ERR_INIT;
    }

    /* close every handle */
    {
        GDFS_HANDLE *hp;
        Sint32 i;

        for (i = 0, hp = &gd_wk->hndlist[0]; i < gd_wk->max_open + 1; i++) {
            gdFsClose((GDFS)hp);
            hp++;
        }
    }

    {
        int imask;

        /* start of critical path */
        imask = get_imask();
        set_imask(15);

        gd_wk->dcf->dcf_init();

        gd_wk->f_init = (Sint16)FALSE;
        gd_wk->f_svr = GDD_FS_SVR_NORMAL;
        gd_wk->now_work = NULL;
        gd_wk->daplayed = (Sint16)0;
        {
            GDFS_HANDLE *hp;

            for (i = 0, hp = &gd_wk->hndlist[0]; i < gd_wk->max_open + 1; i++, hp++) {
                hp->used = (Sint16)OFF;
                hp->wk = gd_wk;
            }
        }
        gd_wk->syshdl = &gd_wk->hndlist[0];
        gd_wk->hndtbl = &gd_wk->hndlist[1];

        gdFsCreateHnG(gd_wk->syshdl, (Sint32)0, (Sint32)0, (Sint32)0);

        /* end of critical path */
        set_imask(imask);
    }

    return gdFsInitSub();
}

STATIC void gdFsFinishG(void)
{
    if (gdl_chid_vblk != (SYCHAIN)NULL)
        syChainDeleteHandler(gdl_chid_vblk);
    if (gdl_chid_g1dmae != (SYCHAIN)NULL)
        syChainDeleteHandler(gdl_chid_g1dmae);

    gdl_chid_vblk = (SYCHAIN)NULL;
    gdl_chid_g1dmae = (SYCHAIN)NULL;

    /* close every handle */
    {
        GDFS_HANDLE *hp;
        Sint32 i;

        for (i = 0, hp = &gd_wk->hndlist[0]; i < gd_wk->max_open + 1; i++) {
            gdFsClose((GDFS)hp);
            hp++;
        }
    }

    gd_wk = NULL;
}

STATIC Sint32 gdFsLoadDirG(const char *dirname, GDFS_DIRREC gf_dirrec)
{
    Sint32 fad;
    Sint32 size;
    Sint32 ret;

    if (gf_dirrec == NULL) {
        gf_dirrec = gd_wk->curdir;
    }

    /* a full pathname? */
    if (*dirname == '/' || *dirname == '\\') {
        Sint32 sct;

        sct = gdFsSearchPath((void *)&gd_wk->sctbuf[16], gd_wk->pathtbl_fad,
                                gd_wk->pathtbl_size, dirname);
        if (sct == 0) {
            return (Sint32)GDD_ERR_NOTFOUND;
        }

        fad = sct + LSN_START;
        size = 0x800;

    } else {
        Sint32 fid;
        GDFS_DIRREC_ENT *pdent;

        fid = gdFsSearchName(dirname, gd_wk->curdir, (Sint32)0);
        if (fid == 0) {
            return (Sint32)GDD_ERR_NOTFOUND;
        }

        pdent = &gd_wk->curdir->dirrec_tbl[0];
        pdent += (fid - 1);

        if ((pdent->flag & GDD_FF_DIRECTORY) == 0) {
            return (Sint32)GDD_ERR_NOTDIR;
        }

        fad = pdent->fad + LSN_START;
        size = pdent->fsize;
    }

    ret = gdFsGetDirEnt((void *)gd_wk->sctbuf, fad, gf_dirrec, size);

    return ret;
}

STATIC Sint32 gdFsLoadDirFastG(const char *dirname, GDFS_DIRREC gf_dirrec)
{
    return gdFsLoadDirG(dirname, gf_dirrec);
}

STATIC Sint32 gdFsSetDirG(GDFS_DIRREC gf_dirrec)
{
    Sint32 i, maxs, maxd, max;
    GDFS_DIRREC src = gf_dirrec, dst = gd_wk->curdir;
    GDFS_DIRREC_ENT *sent, *dent;

    maxd = dst->max_ent;
    maxs = src->dir_num;
    max = (maxd > maxs) ? maxs : maxd;

    dst->dir_fad = src->dir_fad;

    for (i = 0, sent = &src->dirrec_tbl[0], dent = &dst->dirrec_tbl[0];
            i < max; i++) {

        gdFsMemcpy((void *)sent++, (void *)dent++,
                        (Sint32)sizeof(GDFS_DIRREC_ENT));
    }

    dst->dir_num = i;

    if (maxd < maxs) return (Sint32)GDD_ERR_DIROVER;

    return (Sint32)GDD_ERR_OK;
}

STATIC Sint32 gdFsGetDirInfoG(const char *name, GDFS_DIRINFO *dirinfo)
{
    Sint32 fid;
    GDFS_DIRREC_ENT *dirent;

    fid = gdFsSearchName(name, gd_wk->curdir, (Sint32)0);
    if (fid == 0) {
        return (Sint32)GDD_ERR_NOTFOUND;
    }

    dirent = &gd_wk->curdir->dirrec_tbl[0];
    dirent += (fid - 1);
    dirinfo->fad = dirent->fad + LSN_START;
    dirinfo->fsize = dirent->fsize;
    dirinfo->flag = dirent->flag;

    return (Sint32)GDD_ERR_OK;
}

STATIC GDFS gdFsCreateHnG(GDFS gdfs, Sint32 fid, Sint32 fad, Sint32 fsize)
{
    if (gdfs->used != OFF) return NULL;

    gdfs->fid = fid;
    gdfs->fad = fad;
    gdfs->fsize = fsize;
    gdfs->fsctsize = gdFsCalcSctSize(gdfs->fsize);
    gdfs->ofs = 0;
    gdfs->trnsed = 0;
    gdfs->rsize = 0;
    gdfs->trsize = 0;
    gdfs->rdendcb = NULL;
    gdfs->trendcb = NULL;
    gdfs->errcb = NULL;
    gdfs->gdchn = 0;
    gdfs->gdchn_wait = GDC_WAIT_INTERNAL;
    gdfs->ex_errcode = 0;
    gdfs->act = (Sint16)GDD_FS_HNDACT_IDLE;
    gdfs->trflag = (Sint16)GDD_FS_TRANS_READY;
    gdfs->used = (Sint16)ON;
    gdfs->tmode = (Sint16)gdg_fs_def_tmode;
    gdfs->stat = (Sint16)GDD_STAT_IDLE;
    gdfs->err = (Sint16)GDD_ERR_OK;

    return gdfs;
}

STATIC GDFS gdFsOpenG(const char *fname, GDFS_DIRREC gf_dirrec)
{
    Sint32 i;
    Sint32 fid;
    GDFS gfp;

    if (gf_dirrec == NULL) {
        gf_dirrec = gd_wk->curdir;
    }

    fid = gdFsSearchName(fname, gf_dirrec, (Sint32)0);
    if (fid == 0) {
        gdFsSetGlobalErrG((Sint32)GDD_ERR_NOTFOUND);
        return NULL;
    }

    for (i = 0, gfp = gd_wk->hndtbl; i < (Sint32)gd_wk->max_open; i++, gfp++) {
        if (gfp->used == OFF) {
            GDFS_DIRREC_ENT *pdent;

            pdent = &gf_dirrec->dirrec_tbl[0];
            pdent += (fid - 1);

            gdFsCreateHnG(gfp, fid, pdent->fad + LSN_START, pdent->fsize);

            gdFsSetGlobalErrG((Sint32)GDD_ERR_OK);
            return gfp;
        }
    }

    gdFsSetGlobalErrG((Sint32)GDD_ERR_NOHNDL);
    return NULL;
}

STATIC GDFS gdFsOpenFastG(const char *fname, GDFS_DIRREC gf_dirrec)
{
    return gdFsOpenG(fname, gf_dirrec);
}

STATIC GDFS gdFsOpenRangeG(Sint32 stsct, Sint32 nsct)
{
    Sint32 i;
    GDFS gfp;

    if (stsct < (FAD_OF_PVD - 0x10)) {
        gdFsSetGlobalErrG((Sint32)GDD_ERR_ILLREQ);
        return NULL;
    }

    for (i = 0, gfp = gd_wk->hndtbl; i < (Sint32)gd_wk->max_open; i++, gfp++) {
        if (gfp->used == OFF) {
            gdFsCreateHnG(gfp, (Sint32)0, stsct, nsct * SCT_SIZE);

            gdFsSetGlobalErrG((Sint32)GDD_ERR_OK);
            return gfp;
        }
    }

    gdFsSetGlobalErrG((Sint32)GDD_ERR_NOHNDL);
    return NULL;
}

STATIC void gdFsExecServerG(void)
{
    gd_wk->dcf->dcf_svr();

    if (gd_wk->now_work != 0) gdFsGetStatG();
}

STATIC Sint32 gdFsGetGlobalErrG(void)
{
    return gd_wk->errstat;
}

STATIC GDFS gdFsGetWorkHnG(void)
{
    return gd_wk->now_work;
}

STATIC GDFS gdFsGetSysHnG(void)
{
    return gd_wk->syshdl;
}

STATIC Sint32 gdFsGetDrvStatG(void)
{
    Sint32 dstat[2];
    Sint32 ret;

    ret = gd_wk->dcf->dcf_getdrvstat((void *)dstat);
    if (ret == FALSE) return (Sint32)-1;

    return *dstat;
}

/* A guess (review): NAOMI's own, the form of the ROM's. 1.07's asks the drive
 * for its subcode (GDD_FS_HNDACT_OTHER). */
STATIC Sint32 gdFsReqDrvStatG(void)
{
    GDFS syhn;

    syhn = gdFsReopenHn(gd_wk->syshdl, (Sint32)0, (Sint32)0, (Sint32)0);
    if (syhn == NULL) return (Sint32)GDD_ERR_BUSY;

    syhn->gdchn = 0;
    syhn->stat = (Sint16)GDD_STAT_COMPLETE;
    syhn->act = (Sint16)GDD_FS_HNDACT_IDLE;

    return (Sint32)GDD_ERR_OK;
}

STATIC void gdFsEntryErrFuncAllG(GDFS_ERRFUNC erfunc, void *obj)
{
    int imask;

    /* start of critical path */
    imask = get_imask();
    set_imask(15);

    gd_wk->g_errcb = erfunc;
    gd_wk->g_errcb_1st = obj;

    /* end of critical path */
    set_imask(imask);
}

STATIC Bool gdFsIsTrayOpenG(void)
{
    Sint32 dstat;

    if (gd_wk->istray == true) {
        return (Bool)true;
    }

    dstat = gdFsGetDrvStatG();
    if (dstat == GDD_DRVSTAT_OPEN) {
        gd_wk->istray = true;
        return (Bool)true;

    } else if (dstat == GDD_DRVSTAT_BUSY) {
        gdFsReqDrvStatG();
    }

    return (Bool)false;
}

/* Sega's #pragma section LH */
#pragma section SGLH

OVS_LIB_OBJ gdg_fs_libhdl = {
    (OVLIB_IF)&gdg_fs_lif_tbl,
    (Uint8)GDD_FS_VERSION_NO,
    (Uint8)GDD_FS_REVISION_NO,
    (Sint16)0,
    (Sint32)0,
    (Sint32)0,
    GDD_FS_LID,
};
