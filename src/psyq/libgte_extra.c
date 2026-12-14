/* libgte functions PsyCross does not provide. */
#include <types.h>
#include <libgte.h>

/* Normalize a short vector to length 4096 (1.0 in 4.12): PsyQ VectorNormalSS. A null vector stays null. */
void VectorNormalSS(SVECTOR* v0, SVECTOR* v1)
{
    long long x = v0->vx, y = v0->vy, z = v0->vz;
    long long sq = x * x + y * y + z * z;
    if (sq == 0) { v1->vx = v1->vy = v1->vz = 0; return; }
    /* integer square root */
    long long r = 0, b = 1LL << 32;
    while (b > sq) b >>= 2;
    while (b) {
        if (sq >= r + b) { sq -= r + b; r = (r >> 1) + b; } else r >>= 1;
        b >>= 2;
    }
    if (r == 0) r = 1;
    v1->vx = (short)(x * 4096 / r);
    v1->vy = (short)(y * 4096 / r);
    v1->vz = (short)(z * 4096 / r);
}
