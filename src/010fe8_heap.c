/* @unit Heap */
#include <shinobi.h>
#include "010fe8_heap.h"
#include "includes.h" /* STATIC */

#define HEAP_FLAG_USED  1

typedef struct HeapChunk {
    struct HeapChunk* prev_0x00;
    struct HeapChunk* next_0x04;
    int units_0x08;
    int flags_0x0c;
    /* Padding to the 0x20 allocation unit; never touched. */
    int reserved_0x10;
    int reserved_0x14;
    int reserved_0x18;
    int reserved_0x1c;
} HeapChunk;

STATIC HeapChunk *var_heapHead_8c157a58;
STATIC HeapChunk *var_heapTail_8c157a5c;

#ifdef UNIT_TESTING
void heapAllocOutOfMemoryHook_8c01102a(void) {}
#endif

void HeapInit_8c010fe8(void *start, void *end)
{
    HeapChunk *tail = (HeapChunk *)((char *)end - sizeof(HeapChunk));

    var_heapHead_8c157a58 = (HeapChunk *)start;
    var_heapHead_8c157a58->flags_0x0c = 0;
    var_heapHead_8c157a58->units_0x08 = ((char *)tail - (char *)start) / sizeof(HeapChunk);
    var_heapHead_8c157a58->prev_0x00 = var_heapHead_8c157a58;
    var_heapHead_8c157a58->next_0x04 = tail;
    var_heapTail_8c157a5c = var_heapHead_8c157a58->next_0x04;
    var_heapTail_8c157a5c->flags_0x0c = 0;
    var_heapTail_8c157a5c->units_0x08 = 0;
    var_heapTail_8c157a5c->prev_0x00 = var_heapHead_8c157a58;
    var_heapTail_8c157a5c->next_0x04 = NULL;
}

void *HeapAlloc_8c01102a(Uint32 size)
{
    HeapChunk *chunk;
    HeapChunk *oldNext;
    HeapChunk *remainder;
    HeapChunk *next;
    HeapChunk *result;

    size = ((size + 0x1f) >> 5) + 1;

    for (chunk = var_heapHead_8c157a58; chunk != var_heapTail_8c157a5c; chunk = chunk->next_0x04) {
        if ((chunk->flags_0x0c & HEAP_FLAG_USED) != 0) {
            continue;
        }
        if (chunk->units_0x08 < size) {
            continue;
        }
        oldNext = chunk->next_0x04;
        chunk->units_0x08 = size;
        chunk->next_0x04 = (HeapChunk *)((char *)chunk + size * sizeof(HeapChunk));
        chunk->flags_0x0c = HEAP_FLAG_USED;
        result = chunk;
        remainder = chunk->next_0x04;
        if (oldNext != remainder) {
            remainder->prev_0x00 = result;
            remainder->next_0x04 = oldNext;
            remainder->units_0x08 = ((int)oldNext - (int)remainder) / (int)sizeof(HeapChunk);
            remainder->flags_0x0c = 0;
            next = remainder->next_0x04;
            next->prev_0x00 = remainder;
            if (next != var_heapTail_8c157a5c && (next->flags_0x0c & HEAP_FLAG_USED) == 0) {
                remainder->next_0x04 = next->next_0x04;
                remainder->units_0x08 += next->units_0x08;
                next = remainder->next_0x04;
                next->prev_0x00 = remainder;
            }
        }
        return (void *)(result + 1);
    }

#ifdef UNIT_TESTING
    heapAllocOutOfMemoryHook_8c01102a();
#endif
    while (1) {
    }
}

int HeapFree_8c0110c4(void *ptr)
{
    HeapChunk *chunk;
    HeapChunk *next;
    HeapChunk *prev;

    chunk = (HeapChunk *)((char *)ptr - sizeof(HeapChunk));

    chunk->flags_0x0c &= ~1;

    next = chunk->next_0x04;
    if ((next != var_heapTail_8c157a5c) && ((next->flags_0x0c & 1) == 0)) {
        chunk->next_0x04 = next->next_0x04;
        chunk->units_0x08 += next->units_0x08;
        next = chunk->next_0x04;
        next->prev_0x00 = chunk;
    }

    prev = chunk->prev_0x00;
    if ((chunk != var_heapHead_8c157a58) && ((prev->flags_0x0c & 1) == 0)) {
        prev->next_0x04 = chunk->next_0x04;
        prev->units_0x08 += chunk->units_0x08;
        next = chunk->next_0x04;
        next->prev_0x00 = prev;
    }

    return 0;
}
