/* HUD / in-game 2D set-up, hand-ported (the drafts lost the stack copies and arrays). */
#include "common.h"
#include "gen/main_globals.h"

#define SPRITE_SIZE 36      /* GsSPRITE */

/* PS1 0x800317D8: makes the in-game sprites and the 2D objects from the loaded images */
void func_800317D8(void)
{
    u8 ids[8];
    int i;

    memcpy(ids, (const void*)P(0x800956F0u), 8);          /* two unaligned word copies on the PS1 */

    for (i = 0; i < 4; i++) {
        u8* a = (u8*)P(0x800BC5B0u + i * SPRITE_SIZE);
        u8* b = (u8*)P(0x800BC640u + i * SPRITE_SIZE);
        func_8004DC40(func_8004E430(ids[i * 2]), a);
        *(u32*)a = 0x50000000u;
        func_8004DC40(func_8004E430(ids[i * 2 + 1]), b);
        *(u32*)b = 0x60000000u;
    }

    func_8004DC40(func_8004E430(0xE), (u8*)P(0x800BC6D0u));
    *(u32*)P(0x800BC6D0u) = 0x50000000u;
    *(u16*)P(0x800BC6EAu) = *(u16*)P(0x800BC6DAu);        /* my = h */

    for (i = 0; i < 4; i++) {
        u8* sp = (u8*)P(0x80088134u + i * SPRITE_SIZE);
        func_8004DC40(func_8004E430(((u32*)P(0x80088124u))[i]), sp);
        *(u32*)sp = 0x50000000u;
    }
    for (i = 0; i < 5; i++) {
        u8* sp = (u8*)P(0x800BC700u + i * SPRITE_SIZE);
        func_8004DC40(func_8004E430(((u8*)P(0x800956F8u))[i]), sp);     /* a byte table (lbu) */
        *(u32*)sp = 0x50000000u;
    }

    *(u8*)P(0x800BC7D3u) = 5;        /* POLY_F4 at 0x800BC7D0: length */
    *(u8*)P(0x800BC7D7u) = 0x28;     /* code */

    {
        static const u32 objIds[2] = { 6, 0x3A };
        for (i = 0; i < 2; i++) {
            u32 obj = A(func_80017048(NULL, (u16*)P(func_8004E430(objIds[i]))));
            ((u32*)P(0x80095718u))[i] = obj;
            *(u32*)P(obj + 0x68) = 0x50000000u;
        }
    }
    for (i = 0; i < 3; i++) {
        u32 id = ((u32*)P(0x80011C28u))[i];
        u32 obj = A(func_80017048(NULL, (u16*)P(func_8004E430(id))));
        ((u32*)P(0x800BC7C0u))[i] = obj;
        *(u32*)P(obj + 0x68) = 0x50000000u;
    }

    *(u32*)P(0x80095B8Cu) = A(func_80017A78(func_8004E530(0x19)));
    *(u32*)P(0x80095B90u) = A(func_80017A78(func_8004E530(0x1F)));
    *(u32*)P(0x80095B94u) = (u32)func_8004E430(10);
    *(u32*)P(0x80095B80u) = A(func_80017A78(func_8004E530(0x1A)));

    {
        u32 obj = A(func_80017048(NULL, (u16*)P(func_8004E430(0x37))));
        *(u32*)P(0x80095B84u) = obj;
        *(u32*)P(obj + 0x68) = 0x50000000u;
    }
    *(u16*)P(0x80095B88u) = 0x340;
    *(u16*)P(0x80095B8Au) = 0x100;
    func_80039268();
}
