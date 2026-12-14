/* ENDING.EXE: CD file access (the same layer as MAIN's Cd_Open / Cd_Read / Cd_Seek in src/game/main/fileio.c).
 * 10 handles at 0x80084BB8 (CdHandle, game_types.h): CdlFILE, in-use flag, byte position. */
#include "common.h"
#include "gen/ending_globals.h"

#define ENDING_CD_HANDLES ((CdHandle*)0x80084BB8u)

/* PS1 0x8001C2E4 (MENU 0x800254F4): open an ISO 9660 file; names without a leading '\' are made absolute */
CdlFILE * ending_8001C2E4(char *name)
{
    char path[80];
    CdHandle* h = NULL;

    sprintf(path, name[0] == '\\' ? "%s;1" : "\\%s;1", name);
    for (int i = 0; i < 10; i++) {
        if (ENDING_CD_HANDLES[i].inUse == 0) { h = &ENDING_CD_HANDLES[i]; break; }
    }
    if (h != NULL) {
        for (int tries = 0; tries < 10; tries++) {
            CdlFILE f;
            if (CdSearchFile(&f, path) != NULL) {
                h->file.pos = f.pos;
                h->file.size = (u32)f.size;
                memcpy(h->file.name, f.name, sizeof h->file.name);
                h->inUse = 1;
                h->pos = 0;
                return (CdlFILE*)h;
            }
        }
    }
    puts("open:file not found");
    return NULL;
}

/* PS1 0x8001C3F0 (MENU 0x80025600) */
u32 ending_8001C3F0(int h)
{
    if (h == 0) { puts("close:invalid handle"); return 0xffffffff; }
    ((CdHandle*)P(h))->inUse = 0;
    return 0;
}

/* PS1 0x8001C428 (MENU 0x80025638): whence 0 = start, 1 = current, 2 = end; clamped to the file */
u32 ending_8001C428(int h_, u32 offset, int whence)
{
    CdHandle* h = P(h_);
    u32 pos = 0;
    if (h_ == 0) { puts("cd_seek:invalid handle"); return 0xffffffff; }
    if (whence == 1) pos = h->pos + offset;
    else if (whence == 0) pos = offset;
    else if (whence == 2) pos = h->file.size + offset;
    if (h->file.size < pos) pos = h->file.size;
    else if ((s32)pos < 0) pos = 0;
    h->pos = pos;
    return 0;
}

/* PS1 0x8001C4CC (MENU 0x800256DC): position */
u32 ending_8001C4CC(int h)
{
    if (h == 0) { puts("cd_tell:invalid handle"); return 0xffffffff; }
    return ((CdHandle*)P(h))->pos;
}

/* PS1 0x8001C504 (MENU 0x80025714): size */
u32 ending_8001C504(int h)
{
    if (h == 0) { puts("cd_getsize:invalid handle"); return 0xffffffff; }
    return ((CdHandle*)P(h))->file.size;
}

/* PS1 0x8001C53C (MENU 0x8002574C): copy `len` bytes starting `skip` bytes into sector `lba`.
 * The PS1 streams sectors with CdReady/CdGetSector polling; PsyCross reads synchronously, same result
 * (as MAIN's Cd_ReadSectors). */
void ending_8001C53C(u8 *dst, int lba, int skip, int len)
{
    static u32 sector[2048 / 4];
    while (len > 0) {
        CdlLOC loc;
        int n = 2048 - skip;
        if (n > len) n = len;
        CdIntToPos(lba, &loc);
        CdControlB(CdlSetloc, (u8*)&loc, NULL);
        CdRead(1, (u_long*)sector, CdlModeSpeed);
        while (CdReadSync(1, NULL) > 0) {}
        memcpy(dst, (u8*)sector + skip, n);
        dst += n; len -= n; skip = 0; lba++;
    }
}

/* PS1 0x8001C73C (MENU 0x8002594C): read at the handle's position (does not advance it; callers seek first) */
int ending_8001C73C(CdlLOC *h_, u8 *buf, int len)
{
    CdHandle* h = (CdHandle*)h_;
    if (h == NULL) { puts("cd_read:invalid handle"); return -1; }
    if (h->file.size < h->pos + len) len = (int)(h->file.size - h->pos);
    if (len <= 0) return 0;
    ending_8001C53C(buf, CdPosToInt(&h->file.pos) + (int)h->pos / 2048, (int)h->pos % 2048, len);
    return len;
}
