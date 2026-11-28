/*
 * A085240  As exponents > 0 in powers of 2 or 3 (A006899) occur in A085238
 *          exactly twice, a self-inverse permutation of natural numbers is
 *          induced.
 * https://oeis.org/A085240
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-1 where k is the other position with A085238(k) =
 *            A085238(n+1) (exponent e>0 occurs for 2^e and 3^e); computed by
 *            merge simulation
 * Range:     u8 n <= 162, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <math.h>

static idx_t A085240_cnt_less(double lnb, double lna, idx_t e)
{
    /* number of i >= 1 with i*lnb < e*lna */
    double lim = (double)e * lna;
    idx_t i = 0;
    while ((double)(i + 1) * lnb < lim) i++;
    return i;
}

seq_t a(idx_t n)
{
    const double ln2 = log(2.0);
    const double ln3 = log(3.0);
    idx_t m = n + 1;
    idx_t i = 1, j = 1, cnt = 1;
    idx_t e = 0;
    int type = 0;

    while (cnt < m) {
        cnt++;
        if ((double)i * ln2 < (double)j * ln3) {
            e = i; type = 2; i++;
        } else {
            e = j; type = 3; j++;
        }
    }

    idx_t p;
    if (type == 2) {
        /* other is 3^e */
        p = 1 + e + A085240_cnt_less(ln2, ln3, e);
    } else {
        /* other is 2^e */
        p = 1 + e + A085240_cnt_less(ln3, ln2, e);
    }
    return (seq_t)(p - 1);
}
