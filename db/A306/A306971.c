/*
 * A306971  The number of initial values <= 10^n whose trajectory under the
 *          iteration x -> A306938(x) reaches 1.
 * https://oeis.org/A306971
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = number of x <= 10^n whose trajectory under x ->
 *            A306938(x) reaches 1; computed by reverse search from 1
 *            (predecessors of y: 3y, and the non-multiple of 3 x with
 *            floor(x*sqrt(3)) = y when 3 | y), bounded by 2*10^n
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 9, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

typedef unsigned __int128 A306971_u128;

static A306971_u128 A306971_isqrt(A306971_u128 v)
{
    A306971_u128 r = (A306971_u128)sqrtl((long double)v);
    while (r * r > v) r--;
    while ((r + 1) * (r + 1) <= v) r++;
    return r;
}

seq_t a(idx_t n)
{
    A306971_u128 lim = 1;
    for (idx_t i = 0; i < n; i++) lim *= 10;
    A306971_u128 big = lim * 2;

    size_t cap = 1024, sp = 0;
    A306971_u128 *st = (A306971_u128 *)malloc(cap * sizeof(A306971_u128));
    seq_t count = 0;
    st[sp++] = 1;
    while (sp > 0) {
        A306971_u128 y = st[--sp];
        if (y <= lim) count++;
        if (sp + 3 >= cap) {
            cap *= 2;
            st = (A306971_u128 *)realloc(st, cap * sizeof(A306971_u128));
        }
        if (3 * y <= big) st[sp++] = 3 * y;
        if (y > 1 && y % 3 == 0) {
            A306971_u128 x = A306971_isqrt(y * y / 3) + 1;
            if (x % 3 != 0 && x <= big && A306971_isqrt(3 * x * x) == y)
                st[sp++] = x;
        }
    }
    free(st);
    return count;
}
