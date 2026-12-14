/* SLUS_007.06: CD file access (the same layer as MAIN's Cd_Open / Cd_Read / Cd_Seek in src/game/main/fileio.c).
 * 10 handles at 0x800826C8 (CdHandle, game_types.h): CdlFILE, in-use flag, byte position. */
#include "common.h"
#include "gen/slus_globals.h"

#define SLUS_CD_HANDLES ((CdHandle*)0x800826C8u)

/* PS1 0x800195E0 (ENDING 0x8001C2E4): open an ISO 9660 file; names without a leading '\' are made absolute */
CdlFILE * slus_800195E0(char *name)
{
    char path[80];
    CdHandle* h = NULL;

    sprintf(path, name[0] == '\\' ? "%s;1" : "\\%s;1", name);
    for (int i = 0; i < 10; i++) {
        if (SLUS_CD_HANDLES[i].inUse == 0) { h = &SLUS_CD_HANDLES[i]; break; }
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

/* PS1 0x80019724 (ENDING 0x8001C428): whence 0 = start, 1 = current, 2 = end; clamped to the file */
u32 slus_80019724(int h_, u32 offset, int whence)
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

/* PS1 0x80019838 (ENDING 0x8001C53C): copy `len` bytes starting `skip` bytes into sector `lba`.
 * The PS1 streams sectors with CdReady/CdGetSector polling; PsyCross reads synchronously, same result
 * (as MAIN's Cd_ReadSectors). */
void slus_80019838(u8 *dst, int lba, int skip, int len)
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

/* PS1 0x80019A38 (ENDING 0x8001C73C): read at the handle's position (does not advance it; callers seek first) */
int slus_80019A38(CdlLOC *h_, u8 *buf, int len)
{
    CdHandle* h = (CdHandle*)h_;
    if (h == NULL) { puts("cd_read:invalid handle"); return -1; }
    if (h->file.size < h->pos + len) len = (int)(h->file.size - h->pos);
    if (len <= 0) return 0;
    slus_80019838(buf, CdPosToInt(&h->file.pos) + (int)h->pos / 2048, (int)h->pos % 2048, len);
    return len;
}
