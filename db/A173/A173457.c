/*
 * A173457  Number of cells turned "ON" at n-th stage of cellular automaton of
 *          A173456.
 * https://oeis.org/A173457
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(0)=0, a(1)=1, a(2)=8, a(3)=12; for n>=4, a(n) =
 *            m*A147610((n+2)/3) with m=36,4,28 for n mod 3 = 0,1,2;
 *            A147610(k)=3^(wt(k-1)-1)
 * Range:     u8 n <= 23, u16 n <= 767, u32 n <= 6000, u64 n <= 6000,
 *            u128 n <= 6000, big any n
 * Validated: full, pass, 6001 terms through n = 6000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A173457_A147610(idx_t k)
{
    idx_t m = k - 1;
    unsigned pop = 0;
    while (m != 0) {
        pop += (unsigned)(m & 1);
        m >>= 1;
    }
    seq_t r = 1;
    unsigned e = pop - 1;
    while (e--)
        r *= 3;
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n == 1) return (seq_t)1;
    if (n == 2) return (seq_t)8;
    if (n == 3) return (seq_t)12;
    seq_t m;
    switch (n % 3) {
        case 0: m = 36; break;
        case 1: m = 4; break;
        default: m = 28; break;
    }
    return m * A173457_A147610((n + 2) / 3);
}
