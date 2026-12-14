/* MAIN.EXE: CD file access and Acquire's archive file system (Afs, TENCHU\DATA.VOL). */
#include "common.h"
#include "gen/main_globals.h"

/* ------------------------------------------------------------------ CD files */

/* PS1 0x8005DA84 */
void Cd_InitHandles(void)
{
    for (int i = 9; i >= 0; i--) g_cdHandles[i].inUse = 0;
}

/* PS1 0x8005D5EC: open an ISO 9660 file; names without a leading '\' are made absolute */
CdHandle* Cd_Open(const char* name)
{
    char path[80];
    CdHandle* h = NULL;

    sprintf(path, name[0] == '\\' ? "%s;1" : "\\%s;1", name);
    for (int i = 0; i < 10; i++) {
        if (g_cdHandles[i].inUse == 0) { h = &g_cdHandles[i]; break; }
    }
    if (h == NULL) { puts("open:out of handle"); return NULL; }
    for (int tries = 0; tries < 10; tries++) {
        CdlFILE f;                                   /* PsyCross layout -> PS1 layout */
        if (CdSearchFile(&f, path) != NULL) {
            h->file.pos = f.pos;
            h->file.size = (u32)f.size;
            memcpy(h->file.name, f.name, sizeof h->file.name);
            h->inUse = 1;
            h->pos = 0;
            return h;
        }
    }
    puts("open:file not found");
    return NULL;
}

/* PS1 0x8005D6F4: copy `len` bytes starting `skip` bytes into sector `lba`.
 * The PS1 streams sectors with CdReady/CdGetSector polling; PsyCross reads synchronously, same result. */
void Cd_ReadSectors(u8* dst, int lba, int skip, int len)
{
    static u32 sector[2048 / 4];
    while (len > 0) {
        CdlLOC loc;
        int n = 2048 - skip;
        if (n > len) n = len;

        /* the PS1 sets double speed first (CdlSetmode); PsyCross reads from the image at any speed */
        CdIntToPos(lba, &loc);
        CdControlB(CdlSetloc, (u8*)&loc, NULL);
        CdRead(1, (u_long*)sector, CdlModeSpeed);
        while (CdReadSync(1, NULL) > 0) {}

        memcpy(dst, (u8*)sector + skip, n);
        dst += n; len -= n; skip = 0; lba++;
    }
}

/* PS1 0x8005D904: read at the handle's position (does not advance it; callers seek first) */
int Cd_Read(CdHandle* h, void* buf, int len)
{
    if (h == NULL) { puts("cd_read:invalid handle"); return -1; }
    if (h->file.size < h->pos + len) len = (int)(h->file.size - h->pos);
    if (len <= 0) return 0;
    Cd_ReadSectors(buf, CdPosToInt(&h->file.pos) + (int)h->pos / 2048, (int)h->pos % 2048, len);
    return len;
}

/* PS1 0x8005D9A8: whence 0 = start, 1 = current, 2 = end; clamped to the file */
int Cd_Seek(CdHandle* h, u32 offset, int whence)
{
    u32 pos = 0;
    if (h == NULL) { puts("cd_seek:invalid handle"); return -1; }
    if (whence == 1) pos = h->pos + offset;
    else if (whence == 0) pos = offset;
    else if (whence == 2) pos = h->file.size + offset;
    if (h->file.size < pos) pos = h->file.size;
    else if ((s32)pos < 0) pos = 0;
    h->pos = pos;
    return 0;
}

/* ------------------------------------------------------------------ Afs archive */

static u32 be32(const u8* p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }

/* PS1 0x8005D1F4 */
void AfsInit(AfsVolume* vol)
{
    vol->cd = 0;
    vol->count = 0;
    vol->loaded = 0;
    vol->entries = 0;
    vol->files = A(Mem_Alloc(0x3C));                 /* 5 x 12 bytes */
    if (vol->files == 0) AdtPrintf("AfsInit: not enough memory!");
    else memset(P(vol->files), 0, 0x3C);
}

/* PS1 0x8005D534: returns non-zero if the header is not "AFS_VOL_200" */
int AfsReadHeader(AfsVolume* vol)
{
    u8 hdr[0x28];
    int bad;
    Cd_Seek(P(vol->cd), 0, 0);
    Cd_Read(P(vol->cd), hdr, 0x28);
    bad = strcmp((char*)hdr, "AFS_VOL_200");
    if (!bad) {
        vol->count = be32(hdr + 12);
        vol->unused4 = 0;
        vol->indexOffset = be32(hdr + 16);
    }
    return bad != 0;
}

/* PS1 0x8005CCC4: read the index (0x24-byte big-endian records tagged "IX") */
int AfsGetEntry(AfsVolume* vol)
{
    AfsEntry* entries;
    u8* raw;

    if (vol->count == 0) { AdtPrintf("AfsGetEntry: empty index"); return 0; }
    entries = Mem_Alloc(vol->count * sizeof(AfsEntry));
    if (entries == NULL) { AdtPrintf("AfsGetEnty: memory not enough!"); Mem_Free(NULL); return 1; }
    raw = Mem_Alloc(vol->count * 0x24);
    if (raw == NULL) { AdtPrintf("AfsGetEntry: memory not enough!"); return 1; }

    Cd_Seek(P(vol->cd), vol->indexOffset, 0);
    Cd_Read(P(vol->cd), raw, vol->count * 0x24);
    for (u32 i = 0; i < vol->count; i++) {
        const u8* r = raw + i * 0x24;
        AfsEntry* e = &entries[i];
        e->flags  = (u16)(r[2] << 8 | r[3]);
        e->offset = be32(r + 4);
        e->size   = be32(r + 12);
        e->size2  = be32(r + 8);
        strncpy(e->name, (const char*)r + 0x10, 0x13);
        e->name[0x13] = 0;
        if ((r[0] << 8 | r[1]) != 0x4958) {            /* "IX" */
            AdtPrintf("Illigal index data\n");
            return 1;
        }
    }
    vol->entries = A(entries);
    vol->loaded = vol->count;
    Mem_Free(raw);
    return 0;
}

static int afs_lookup(AfsVolume* vol, const char* name, u16 mask)
{
    AfsEntry* e = P(vol->entries);
    for (u32 i = 0; i < vol->count; i++)
        if (strncmp(name, e[i].name, 0x14) == 0 && (e[i].flags & mask))
            return (int)i;
    return -1;
}

/* PS1 0x8005CEF8: "DIR\SUB\FILE" -> entry; each directory becomes an "@<index>_" prefix */
AfsEntry* AfsFindEntry(AfsVolume* vol, const char* path, u16 mask)
{
    char s[200], rest[200];
    int i, j = 0;

    strncpy(s, path, 199);
    s[199] = 0;
    for (char* c = s; *c; c++) *c = (char)toupper(*c);

    while (s[j] != 0) {
        if (s[j] == '\\') {
            s[j] = 0;
            i = afs_lookup(vol, s, AFS_DIR);
            if (i < 0) return NULL;
            strcpy(rest, s + j + 1);
            sprintf(s, "@%d_%.195s", i, rest);
            j = 0;
        } else {
            j++;
        }
    }
    i = afs_lookup(vol, s, mask);
    return i < 0 ? NULL : (AfsEntry*)P(vol->entries) + i;
}

/* PS1 0x8005D128: 0 ok, 1 open error, 2 bad header, 3 bad index */
int AfsOpenVolume(AfsVolume* vol, const char* name)
{
    char path[80];
    AfsInit(vol);
    if (strlen(name) >= 0x4C) return 1;
    strcpy(path, name);
    strcat(path, ".VOL");
    vol->cd = A(Cd_Open(path));
    if (vol->cd == 0) { AdtPrintf("AfsOpenVolume: %s open err\n", path); return 1; }
    if (AfsReadHeader(vol) != 0) { AdtPrintf("AfsOpenVolume: Header error"); return 2; }
    if (AfsGetEntry(vol) != 0) { AdtPrintf("AfsOpenVolume: Entry error"); return 3; }
    return 0;
}

/* PS1 0x8005D2A8 */
AfsFile* AfsOpen(AfsVolume* vol, const char* path)
{
    AfsEntry* e = AfsFindEntry(vol, path, AFS_FILE);
    if (e == NULL) { AdtPrintf("AfsOpen: %s not found\n", path); return NULL; }
    for (int i = 0; i < AFS_MAX_FILES; i++) {
        AfsFile* f = (AfsFile*)P(vol->files) + i;
        if (f->inUse == 0) {
            f->entry = A(e);
            f->pos = 0;
            f->inUse = 1;
            return f;
        }
    }
    AdtPrintf("AfsOpen: no more handle\n[%s]", path);
    return NULL;
}

/* PS1 0x8005D344 */
int AfsClose(AfsFile* f)
{
    if (f == NULL) { AdtPrintf("AfsClose: invalid handle"); return -1; }
    f->inUse = 0;
    return 0;
}

/* PS1 0x8005D37C */
u32 AfsFileSize(AfsVolume* vol, AfsFile* f)
{
    (void)vol;
    if (f == NULL) { AdtPrintf("AfsFileSize: invalid handle"); return 0; }
    return ((AfsEntry*)P(f->entry))->size;
}

/* PS1 0x8005D3BC: read from the file's position, advancing it; returns bytes read */
int AfsRead(AfsVolume* vol, AfsFile* f, void* buf, int len)
{
    if (f == NULL) { AdtPrintf("AfsRead: invalid handle"); return 0; }
    AfsEntry* e = P(f->entry);
    Cd_Seek(P(vol->cd), e->offset + f->pos, 0);
    if (e->size < (u32)len + f->pos) {
        len = (int)(e->size - f->pos);
        if (len == 0) return 0;
    }
    Cd_Read(P(vol->cd), buf, len);
    f->pos += len;
    return len;
}
