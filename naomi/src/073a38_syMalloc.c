/* @library */
/* 8c073a38: Shinobi's syMalloc_.c (SG_MALOC), K&R's malloc over one heap. */
#include <shinobi.h>
#include "073a38_syMalloc.h"
#include "includes.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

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

/* Every block starts 32-byte aligned */
typedef struct {
    char dummy[0x20];
} Align;

union header {
    struct {
        union header *ptr; /* the next block, on the free list */
        unsigned size;     /* in Headers, this one included */
    } s;
    Align x;
};

typedef union header Header;

/* ====================
 * Non-initialized Globals
 * ====================
 */

SYS_MALLOC_IF *sygMallocIFPtr;

Header sygMallocBase;
Header *sygMallocFreep;

STATIC char *brk;
STATIC Uint32 heapSize;
STATIC char *heapStart;

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC void *syMalloc_default_malloc(size_t nbytes);
STATIC void syMalloc_default_free(void *ap);
STATIC void *syMalloc_default_calloc(size_t nobj, size_t size);
STATIC void *syMalloc_default_realloc(void *op, size_t nbytes);

/* ====================
 * Initialized Globals
 * ====================
 */

const char * const sygMallocBuild = "\nsyMalloc Ver 1.50 Build:May 31 1999 16:39:06\n";

const SYS_VERSION sygMallocVer = {1, 5, 0, 0};

const SYS_MALLOC_IF sygMallocIF = {
    syMalloc_default_malloc,
    syMalloc_default_free,
    syMalloc_default_calloc,
    syMalloc_default_realloc
};

/* ====================
 * Functions
 * ====================
 */

/* The whole heap goes on the free list as one block */
Void syMallocInit(Void *heap, Uint32 size) {
    heapStart = brk = (char *)(((unsigned int)heap + sizeof(Align) - 1) & 0xFFFFFFE0);
    size &= 0xFFFFFFE0;
    heapSize = size;
    sygMallocBase.s.ptr = sygMallocFreep = &sygMallocBase;
    sygMallocBase.s.size = 0;

    syMallocChangeIF(NULL);
    {
        Header *up;

        up = (Header *)brk;
        up->s.size = size / sizeof(Header);
        free((void *)(up + 1));
    }
}

/* NULL reverts to the default interface */
SYS_MALLOC_IF *syMallocChangeIF(SYS_MALLOC_IF *mallocIF) {
    SYS_MALLOC_IF *prevIF;

    prevIF = sygMallocIFPtr;
    if (mallocIF == NULL) {
        sygMallocIFPtr = &sygMallocIF;
    } else {
        sygMallocIFPtr = mallocIF;
    }
    return prevIF;
}

Void syMallocFinish(Void) {
}

Void syMallocStat(Uint32 *wholeFreeSize, Uint32 *biggestFreeBlockSize) {
    Uint32 biggest; /* in Headers */
    Uint32 whole;   /* in Headers */
    Header *p, *prevp;
    Uint16 orgmask;

    orgmask = get_imask();
    set_imask(15);

    prevp = sygMallocFreep;
    whole = 0;
    biggest = 0;

    for (p = prevp->s.ptr; ; prevp = p, p = p->s.ptr) {
        if (p->s.size > 0) {
            whole += (p->s.size - 1);
            if (biggest < (p->s.size - 1)) {
                biggest = (p->s.size - 1);
            }
        }
        if (p == sygMallocFreep) {
            break;
        }
    }
    *wholeFreeSize = whole * sizeof(Header);
    *biggestFreeBlockSize = biggest * sizeof(Header);
    set_imask(orgmask);
    return;
}

Void *syMalloc(Uint32 nbytes) {
    return sygMallocIFPtr->malloc(nbytes);
}

Void *malloc(size_t nbytes) {
    return sygMallocIFPtr->malloc(nbytes);
}

/* First fit from the free list's rover, allocated from a block's tail */
STATIC void *syMalloc_default_malloc(size_t nbytes) {
    Header *p, *prevp;
    unsigned nunits;
    Uint16 orgmask;

    orgmask = get_imask();
    set_imask(15);
    nunits = (nbytes + sizeof(Header) - 1) / sizeof(Header) + 1;
    prevp = sygMallocFreep;
    for (p = prevp->s.ptr; ; prevp = p, p = p->s.ptr) {
        if (p->s.size >= nunits) {
            if (p->s.size == nunits) {
                prevp->s.ptr = p->s.ptr;
            } else {
                p->s.size -= nunits;
                p += p->s.size;
                p->s.size = nunits;
            }
            sygMallocFreep = prevp;
            set_imask(orgmask);
            return (void *)(p + 1);
        }
        if (p == sygMallocFreep) {
            set_imask(orgmask);
            return NULL;
        }
    }
    /* Unreachable; without it the code differs */
    set_imask(orgmask);
}

void syFree(void *ap) {
    sygMallocIFPtr->free(ap);
}

void free(void *ap) {
    sygMallocIFPtr->free(ap);
}

/* Back into the address-ordered free list, merged with its neighbours */
STATIC void syMalloc_default_free(void *ap) {
    Header *bp, *p;
    Uint16 orgmask;

    orgmask = get_imask();
    set_imask(15);
    if (ap == NULL) {
        set_imask(orgmask);
        return;
    }
    bp = (Header *)ap - 1;
    for (p = sygMallocFreep; !(bp > p && bp < p->s.ptr); p = p->s.ptr) {
        if (p >= p->s.ptr && (bp > p || bp < p->s.ptr)) {
            break;
        }
    }
    if (bp + bp->s.size == p->s.ptr) {
        bp->s.size += p->s.ptr->s.size;
        bp->s.ptr = p->s.ptr->s.ptr;
    } else {
        bp->s.ptr = p->s.ptr;
    }
    if (p + p->s.size == bp) {
        p->s.size += bp->s.size;
        p->s.ptr = bp->s.ptr;
    } else {
        p->s.ptr = bp;
    }
    sygMallocFreep = p;
    set_imask(orgmask);
}

void *syRealloc(void *op, Uint32 nbytes) {
    return sygMallocIFPtr->realloc(op, nbytes);
}

void *realloc(void *op, size_t nbytes) {
    return sygMallocIFPtr->realloc(op, nbytes);
}

/* Frees the block, allocates again and moves the data over. A block that
   fails to fit is left freed. */
STATIC void *syMalloc_default_realloc(void *op, size_t nbytes) {
    Header *bp, *cp, *prevp, *p;
    unsigned nunits, osize;
    Uint16 orgmask;

    orgmask = get_imask();
    set_imask(15);
    nunits = (nbytes + sizeof(Header) - 1) / sizeof(Header) + 1;

    bp = (Header *)op - 1;
    if (nunits <= bp->s.size) {
        osize = nunits;
    } else {
        osize = bp->s.size;
    }
    if (0) {
        /* Sega's dead shrink-in-place arm; without it the code differs */
        bp->s.size = nunits;
        cp = (bp + nunits);
        cp->s.size = (osize - nunits);
        free((void *)(cp + 1));
        return op;
    } else {
        cp = (Header *)op;
        free((void *)op);
        prevp = sygMallocFreep;

        for (p = prevp->s.ptr; ; prevp = p, p = p->s.ptr) {
            if (p->s.size >= nunits) {
                if (p->s.size == nunits) {
                    prevp->s.ptr = p->s.ptr;
                } else {
                    p->s.size -= nunits;
                    p += p->s.size;
                }
                if (cp == p + 1) {
                } else if (cp < (p + 1)) {
                    for (bp = p + 1 + osize; bp > p + 1; ) {
                        *bp-- = *cp--;
                    }
                } else if (cp > (p + 1)) {
                    for (bp = p + 1; bp < p + 1 + osize; ) {
                        *bp++ = *cp++;
                    }
                }
                p->s.size = nunits; /* only now: the free list held it until here */
                sygMallocFreep = prevp;
                set_imask(orgmask);
                return (void *)(p + 1);
            }
            if (p == sygMallocFreep) {
                set_imask(orgmask);
                return NULL;
            }
        }
    }
}

void *syCalloc(Uint32 nobj, Uint32 size) {
    return sygMallocIFPtr->calloc(nobj, size);
}

void *calloc(size_t nobj, size_t size) {
    return sygMallocIFPtr->calloc(nobj, size);
}

STATIC void *syMalloc_default_calloc(size_t nobj, size_t size) {
    Uint8 *mp;
    Uint32 i;
    Uint16 orgmask;

    orgmask = get_imask();
    set_imask(15);

    size *= nobj;
    if ((mp = malloc(size)) != NULL) {
        /* mp is 32-byte aligned */
        for (i = 0; i < size; i += 4) {
            *(Uint32 *)(mp + i) = 0;
        }
        for (i -= 4; i < (size & 0x03); i++) {
            *(mp + i) = 0;
        }
        set_imask(orgmask);
        return mp;
    } else {
        set_imask(orgmask);
        return NULL;
    }
}
