/* MAIN.EXE: the game's heap, a first-fit free list at 0x800DC000 in PS1 RAM (same layout as the PS1). */
#include "common.h"
#include "gen/main_globals.h"

#define HDR_WORDS   2u                            /* MemBlock: size, next */
#define USED        0x80000000u
#define HEAP_BASE   0x800DC000u
#define HEAP_WORDS  0x48000u                      /* to 0x801FC000 */

#define BLK(a) ((MemBlock*)P(a))

/* PS1 0x80016278: (base, bytes); base NULL = the default heap */
void Mem_InitHeap(void* base, u32 bytes)
{
    g_heapHead = base ? A(base) : HEAP_BASE;
    BLK(g_heapHead)->size = bytes ? (bytes >> 2) - HDR_WORDS : HEAP_WORDS - HDR_WORDS;
    BLK(g_heapHead)->next = 0;
}

/* PS1 0x800164BC: the PS1 shows nothing and loops forever */
void Fatal(const char* msg)
{
    fprintf(stderr, "FATAL: %s\n", msg ? msg : "(no message)");
    abort();
}

/* PS1 0x80015B9C */
void* Mem_Alloc(u32 bytes)
{
    char msg[1024];
    u32 words;

    if (g_heapHead == 0) Mem_InitHeap(NULL, 0);
    words = (bytes + 3) >> 2;
    for (u32 a = g_heapHead; a != 0; a = BLK(a)->next) {
        MemBlock* b = BLK(a);
        u32 size = b->size;
        if ((size & USED) == 0 && words <= size) {
            if (size - words < 0x13) {           /* too small to split: hand out the whole block */
                b->size = size | USED;
            } else {
                u32 rest = a + (HDR_WORDS + words) * 4;
                BLK(rest)->size = size - words - HDR_WORDS;
                BLK(rest)->next = b->next;
                b->size = words | USED;
                b->next = rest;
            }
            return P(a + HDR_WORDS * 4);
        }
    }
    sprintf(msg, "OUT OF MEMORY\nREQUEST=%d\nFREE=%d(%d)\n", (int)(words << 2), Mem_GetLargestFree(), Mem_GetFreeTotal());
    Fatal(msg);
    return NULL;
}

/* PS1 0x800163AC */
void Mem_Free(void* p)
{
    if (p == NULL) return;
    u32 a = A(p) - HDR_WORDS * 4;
    MemBlock* b = BLK(a);
    if ((b->size & USED) == 0) Fatal("DOUBLE MEMORY RELEASE");
    b->size &= ~USED;

    /* merge with the following block if it is free */
    if (b->next != 0 && (BLK(b->next)->size & USED) == 0) {
        b->size += HDR_WORDS + BLK(b->next)->size;
        b->next = BLK(b->next)->next;
    }
    /* merge into the preceding block if it is free */
    u32 prev = g_heapHead;
    while (prev != 0 && BLK(prev)->next != a) prev = BLK(prev)->next;
    if (prev != 0 && (BLK(prev)->size & USED) == 0) {
        BLK(prev)->size += HDR_WORDS + b->size;
        BLK(prev)->next = b->next;
    }
}

/* PS1 0x8001635C */
void* Mem_AllocFill(int bytes, u8 fill)
{
    void* p = Mem_Alloc(bytes);
    memset(p, fill, bytes);
    return p;
}

/* PS1 0x80016318: free bytes in total */
int Mem_GetFreeTotal(void)
{
    int words = 0;
    for (u32 a = g_heapHead; a != 0; a = BLK(a)->next)
        if ((BLK(a)->size & USED) == 0) words += BLK(a)->size;
    return words << 2;
}

/* PS1 0x800162CC: largest free block in bytes */
int Mem_GetLargestFree(void)
{
    u32 words = 0;
    for (u32 a = g_heapHead; a != 0; a = BLK(a)->next)
        if ((BLK(a)->size & USED) == 0 && words < BLK(a)->size) words = BLK(a)->size;
    return (int)(words << 2);
}
