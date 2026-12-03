/* 8c0c3510: Shinobi's syMmu_.c (SG_MMU). */
#ifndef _0C3510_SYMMU_H
#define _0C3510_SYMMU_H

#include <shinobi.h>
#include <sg_mmu.h>

/* sg_mmu.h's, repeated for check_naming; the compiler holds them to it */
Void syMmuInit(Uint8 urb);
SYMMU syMmuAddEntry(Void *paddress, Void *vaddress, SY_MMU_PAGESIZE size);
Void syMmuDeleteEntry(SYMMU mmuPageNum);
Void syMmuCacheCtrl(SYMMU mmuPageNum, SY_MMU_CACHE cacheCtrl);

#endif /* _0C3510_SYMMU_H */
