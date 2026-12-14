/* Included by every file of the port. */
#pragma once
#include "psx.h"
#include "game_types.h"
#include "ghidra.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

typedef int8_t s8;   typedef uint8_t u8;
typedef int16_t s16; typedef uint16_t u16;
typedef int32_t s32; typedef uint32_t u32;
typedef int64_t s64; typedef uint64_t u64;

/* Called by the stub of every game function that has not been ported yet (gen/<prog>_stubs.c). */
void port_unimplemented(const char* name, unsigned psx_addr);
#define UNIMPLEMENTED(name, addr) port_unimplemented(name, addr)

/* ---- PS1 memory (src/port/psxmem.c) ----
 * PS1 RAM is mapped at its own address, 0x80000000-0x80200000, and the EXE is loaded into it, so game data
 * keeps its PS1 layout and the addresses the game stores are valid pointers. Pointers inside game
 * structures are u32 (PSXPTR): convert with P() to use one and A() to store one. */
typedef u32 PSXPTR;
/* The PS1 scratchpad 0x1F800000 (1 KB) and the I/O pages after it are mapped at TENCHU_SCRATCHPAD_RELOC on
 * every platform: 0x1F800000 lies in ART's Java heap reservation in an Android app process. A literal
 * scratchpad address in the code is written SPAD(0x1F80xxxxu) (g2c emits it so); one computed at run time
 * is moved by P(). */
#ifndef TENCHU_SCRATCHPAD_RELOC
#define TENCHU_SCRATCHPAD_RELOC 0x81C00000u
#endif
#define SPAD(a) ((u32)(a) - 0x1F800000u + TENCHU_SCRATCHPAD_RELOC)
/* KUSEG (0x00000000-0x007FFFFF) and KSEG1 (0xA0000000-...) mirror the RAM at KSEG0 0x80000000 on the PS1:
 * games read through null pointers plus an offset (harmless there: low RAM), so those addresses are mapped
 * onto the same RAM here. 0 stays NULL, for the null checks. */
static inline void* psx_ptr(u32 x)
{
    if (x - 1u < 0x007FFFFFu) x |= 0x80000000u;
    else if ((x & 0xFF800000u) == 0xA0000000u) x ^= 0x20000000u;
    /* the scratchpad: see SPAD() */
    else if ((x & 0xFFFFC000u) == 0x1F800000u) x = x - 0x1F800000u + TENCHU_SCRATCHPAD_RELOC;
    return (void*)(uintptr_t)x;
}
/* g2c: a stack local at its PS1 frame offset (functions whose locals Ghidra split from one object) */
#define FRAME(T, o) (*(T *)(__frame + (o)))
#define FRAME_ARR(T, n, o) (*(T (*)[n])(__frame + (o)))
#define P(x) psx_ptr((u32)(x))

/* unaligned word access (the PS1's lwl/lwr and swl/swr pairs); both little-endian */
static inline u32 psx_ulw(const void* p) { u32 v; __builtin_memcpy(&v, p, 4); return v; }
static inline void psx_usw(void* p, u32 v) { __builtin_memcpy(p, &v, 4); }
#define A(p) ((u32)(uintptr_t)(p))
/* access at a PS1 address held in an integer, as in "*(int *)(x + 0x58)" */
#define M8(a)  (*(u8*)P(a))
#define MS8(a) (*(s8*)P(a))
#define M16(a) (*(u16*)P(a))
#define MS16(a) (*(s16*)P(a))
#define M32(a) (*(u32*)P(a))
#define MS32(a) (*(s32*)P(a))

/* 0x80010000-0x80011000: below the EXE, kept across MENU / MAIN / ENDING to pass state between them */
#define g_psx_shared ((u8*)0x80010000u)

/* Calls through code addresses the game stores (state tables, callbacks): address -> ported function or stub */
typedef void (*PsxFn)(void);
typedef struct { u32 addr; PsxFn fn; const char* name; } PsxFunc;
PsxFn psx_func(u32 addr);
#define PSX_CALL(ret, args, addr) ((ret (*) args)psx_func(addr))
/* a game code address given to a Sony callback API (VSyncCallback...): the PC function, NULL for 0 */
void* psx_cb(u32 addr);
#define PSX_CB(x) psx_cb((u32)(uintptr_t)(x))

void psx_mem_init(void);
void psx_set_functab(const PsxFunc* tab, int count);
void psx_run(void (*fn)(void));
/* PS1 LoadExec (via RUN.EXE): switch to another program (src/port/pc_main.c). Does not return. */
void psx_exec_program(const char* discPath, u32 stackAddr, u32 stackSize);
int  psx_load_exe(const char* discPath);     /* "\\TENCHU\\MAIN.EXE;1": copies its image into RAM (the caller clears BSS) */

/* The game's programs (all load at 0x80011000; each has its own src/game/<prog> and gen/<prog>_* files) */
typedef struct PsxProgram {
    const char* name;                        /* "MENU" */
    const char* exe;                         /* "\\TENCHU\\MENU.EXE;1" */
    u32 bssStart, bssEnd;                    /* cleared after loading, as the PsyQ start-up code does */
    const PsxFunc* functab;                  /* code address -> function, for PSX_CALL / psx_func */
    const int* functabCount;
    void (*main)(void);                      /* the program's main() */
} PsxProgram;
extern const PsxProgram g_prog_main, g_prog_menu, g_prog_ending, g_prog_slus;

/* An access to a fixed PS1 address outside the program (hardware, kernel, dev-kit RAM): reports and aborts */
void* psx_fixed_address(unsigned psx_addr);

/* Access a variable with the size the original code used (lb/lh/lw...), whatever its generated type. */
#define U8(x)  (*(u8*)&(x))
#define S8(x)  (*(s8*)&(x))
#define U16(x) (*(u16*)&(x))
#define S16(x) (*(s16*)&(x))
#define U32(x) (*(u32*)&(x))
#define S32(x) (*(s32*)&(x))
#define PTR(x) P(U32(x))   /* a pointer stored at x (4 bytes, as on the PS1) */
