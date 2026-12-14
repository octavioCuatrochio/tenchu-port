/* Game structures recovered so far. They live in PS1 RAM, so they keep the PS1 layout: pointers are PSXPTR (u32). */
#pragma once
#include "psx.h"
#include <stdint.h>

/* ---- heap (Mem_Alloc / Mem_Free): first-fit free list, 0x800DC000 ---- */
typedef struct MemBlock {
    uint32_t size;             /* in 4-byte words, header excluded; bit 31 = in use */
    uint32_t next;             /* MemBlock* */
} MemBlock;

/* ---- CdlFILE as the PS1 lays it out (PsyCross's has a 64-bit size) ---- */
typedef struct PsxCdlFILE {
    CdlLOC pos;
    uint32_t size;
    char name[16];
} PsxCdlFILE;

/* ---- CD files (Cd_Open / Cd_Read / Cd_Seek): 10 handles, PS1 0x800C0978 ---- */
typedef struct CdHandle {
    PsxCdlFILE file;           /* position on disc and size, from CdSearchFile */
    uint32_t inUse;
    uint32_t pos;              /* byte position for Cd_Read */
} CdHandle;

/* ---- Afs: Acquire's archive (TENCHU\DATA.VOL, header "AFS_VOL_200") ---- */
#define AFS_FILE 1
#define AFS_DIR  2
typedef struct AfsEntry {      /* 0x24 bytes, built from the 0x24-byte big-endian records on disc */
    uint16_t flags;            /* AFS_FILE / AFS_DIR */
    uint16_t pad;
    uint32_t offset;           /* byte offset in the volume */
    uint32_t size;
    uint32_t size2;            /* second size field; equal to size in the USA disc */
    char name[0x14];           /* "@<dir index>_NAME", NUL at [0x13] */
} AfsEntry;

typedef struct AfsFile {
    uint32_t inUse;
    uint32_t pos;
    uint32_t entry;            /* AfsEntry* */
} AfsFile;

#define AFS_MAX_FILES 5
typedef struct AfsVolume {
    uint32_t cd;               /* CdHandle* */
    uint32_t unused4;
    uint32_t indexOffset;
    uint32_t entries;          /* AfsEntry* */
    uint32_t count;            /* entries in the index (header) */
    uint32_t loaded;           /* entries read */
    uint32_t files;            /* AfsFile*: AFS_MAX_FILES open-file slots */
} AfsVolume;

/* ---- a GsCOORDINATE2 plus the rotation it is built from (+0x50) ---- */
typedef struct GameCoord {
    GsCOORDINATE2 coord;
    SVECTOR rot;
} GameCoord;
