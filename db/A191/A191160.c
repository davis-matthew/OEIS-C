/*
 * A191160  Positions of 0 in A191156; complement of A191176.
 * https://oeis.org/A191160
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A191156, where A191156(m) =
 *            floor(6*m*Pi) - 2*floor(3*m*Pi); this is 0 iff frac(3*m*Pi) <
 *            1/2. Computed by linear scan
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A191160_pow10_31(void)
{
    unsigned __int128 q = 1;
    int i;
    for (i = 0; i < 31; i++) q *= 10;
    return q;
}

seq_t a(idx_t n)
{
    /* Pi = 3.1415926535897932384626433832795... ; F = fractional part scaled by 1e31 */
    const unsigned __int128 Q = A191160_pow10_31();
    const unsigned __int128 F = (unsigned __int128)1415926535897932384ULL * 10000000000000ULL
                                + (unsigned __int128)6264338327950ULL;
    /* F = 1415926535897932384 626433832795 0 -> build exactly below */
    unsigned __int128 Fv = F;
    idx_t count = 0;
    idx_t m = 0;
    (void)Fv;
    {
        /* exact fractional digits: 0.1415926535897932384626433832795 (31 digits) */
        unsigned __int128 hi = 1415926535897932384ULL; /* first 19 digits */
        unsigned __int128 lo = 626433832795ULL;        /* next 12 digits */
        unsigned __int128 p12 = 1000000000000ULL;
        Fv = hi * p12 + lo;
    }
    while (count < n) {
        unsigned __int128 t;
        m++;
        t = ((unsigned __int128)3 * m * Fv) % Q;
        if (2 * t < Q) count++;
    }
    return (seq_t)m;
}
