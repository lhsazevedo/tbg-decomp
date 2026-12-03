/* @library */
/* 8c0a0d50: Shinobi's syIntCtrl_.c (SG_INT), the raw interrupt handler setup. */
#include <shinobi.h>
#include "0a0d50_syIntCtrl.h"
#include "includes.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

#define MIN_VECT 0x0040
#define MAX_VECT 0x0820

/* ====================
 * Type Declarations
 * ====================
 */

typedef struct {
    Sint8 m_MajorVer;
    Sint8 m_MinorVer;
    Sint8 m_DebugVer;
    Sint8 rsv;
} SYS_VERSION;

/* ====================
 * Initialized Globals
 * ====================
 */

const char * const sygIntBuild = "\nsyInt Ver 1.50 Build:May 31 1999 16:38:10\n";

const SYS_VERSION sygIntVer = {1, 5, 0, 0};

/* ====================
 * Forward Declarations
 * ====================
 */

/* shinobi.lib(syIntIsr_): the handlers copied to VBR and their state */
extern Uint32 syIntNestCount;
extern Uint32 syIntIntStack;
extern Uint32 syIntISRRTE;
extern Uint32 syIntISRRTE_Bottom;
extern Uint32 syIntExpISRTop;
extern Uint32 syIntExpISRBottom;
extern Void (*syIntExpMastISR)(Uint32);
extern Uint32 syIntISRTop;
extern Uint32 syIntISRBottom;
extern Void (*syIntMastISR)(Uint32);
extern Void syIntMasterISR_2(Uint32 intevt);
extern Void syIntMasterISR(Uint32 intevt);

/* shinobi.lib(syIntChkIsr_) */
extern Void syIntBrkRteRte(Void);

/* ====================
 * Functions
 * ====================
 */

/* Clears SR.BL */
#pragma inline_asm(ChBL)
static void ChBL(void)
{
  STC SR,R0
  MOV.L ?SRMASK,R1
  AND R1,R0
  LDC R0,SR
  BRA ?END
  NOP
  .ALIGN 4
?SRMASK:
  .DATA.L H'EFFFFFFF
?END:
}

/* Sets IMASK and clears SR.BL, letting interrupts nest */
#pragma inline_asm(syIntEnableInt)
Void syIntEnableInt(Uint32 imask)
{
  SHLL  R4
  SHLL  R4
  SHLL  R4
  SHLL  R4
  STC   SR, R0
  MOV.L ?SRMASK,R1
  AND   R1, R0
  OR    R4, R0
  LDC   R0,SR
  RTS
  NOP
  .ALIGN 4
?SRMASK:
  .DATA.L H'EFFFFF0F
}

/* Purges the operand cache over size bytes, plus one line */
#pragma inline_asm(cacheOCBP)
static void cacheOCBP(void *address, int size)
{
  SHLR2 R5
  SHLR2 R5
  SHLR  R5
  ADD   #1,R5
?LOOP:
  OCBP  @R4
  DT    R5
  BF/S  ?LOOP
  ADD  #H'20, R4
}

/* Copies the RTE stub to VBR+0x000, the master ISR to VBR+0x100/0x400/0x600
   and points every user vector at syIntBrkRteRte (for CodeScape). */
Void syIntInit(SY_INT_MODE mode, Void *stack) {
    Uint32 *srcPtr;
    Uint32 *destPtr;
    int i;
    Uint32 orgmask;

    orgmask = get_imask();
    set_imask(15);

    *(unsigned int *)0xFF00001C |= 0x00000800; /* CCR.ICI */

    if (mode == SYD_INT_MODE_INTSTACK) {
        syIntExpMastISR = syIntMasterISR_2;
        syIntMastISR = syIntMasterISR_2;
        syIntNestCount = 0;
        syIntIntStack = (Uint32)stack;
    } else {
        syIntExpMastISR = syIntMasterISR;
        syIntMastISR = syIntMasterISR;
        syIntNestCount = 0;
        syIntIntStack = 0;
    }

    destPtr = (Uint32 *)((Uint32)get_vbr() + 0x00000000);
    for (srcPtr = &syIntISRRTE; srcPtr <= &syIntISRRTE_Bottom;) {
        *destPtr++ = *srcPtr++;
    }
    cacheOCBP(get_vbr() + 0x00000000, (Uint32)destPtr - ((Uint32)get_vbr() + 0x00000000));

    destPtr = (Uint32 *)((Uint32)get_vbr() + 0x00000100);
    for (srcPtr = &syIntExpISRTop; srcPtr <= &syIntExpISRBottom;) {
        *destPtr++ = *srcPtr++;
    }
    cacheOCBP(get_vbr() + 0x00000100, (Uint32)destPtr - ((Uint32)get_vbr() + 0x00000100));

    destPtr = (Uint32 *)((Uint32)get_vbr() + 0x00000400);
    for (srcPtr = &syIntExpISRTop; srcPtr <= &syIntExpISRBottom;) {
        *destPtr++ = *srcPtr++;
    }
    cacheOCBP(get_vbr() + 0x00000400, (Uint32)destPtr - ((Uint32)get_vbr() + 0x00000400));

    destPtr = (Uint32 *)((Uint32)get_vbr() + 0x00000600);
    for (srcPtr = &syIntISRTop; srcPtr <= &syIntISRBottom;) {
        *destPtr++ = *srcPtr++;
    }
    cacheOCBP(get_vbr() + 0x00000600, (Uint32)destPtr - ((Uint32)get_vbr() + 0x00000600));

    set_imask(orgmask);
    for (i = MIN_VECT; i < MAX_VECT; i += 0x20) {
        USER_VECT(i) = (Uint32)syIntBrkRteRte;
    }
    ChBL();
}
