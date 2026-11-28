/*
 * A271590  First differences of column n of A271589 for arbitrarily large n.
 * https://oeis.org/A271590
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   block k = [2^k-1, 2^(k+1)-2], i = n-(2^k-1), E = 2^(k-1)-k-1:
 *            a(1..6) = 3,4,2,3,4,11; for k>=3: a = a(i+1) if i<E; 1 if i=E; 2
 *            if i=E+1; a(i) if E+1<i<=2^k-3; 4*3^(k-2) if i=2^k-2;
 *            a(2^k-2)+5*3^(k-2) if i=2^k-1
 * Range:     u8 n <= 124, u16 n <= 4092, u32 n <= 16368, u64 n <= 16368,
 *            u128 n <= 16368, big any n
 * Validated: full, pass, 16368 terms through n = 16368 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A271590_p3(unsigned e)
{
    seq_t r = 1;
    unsigned j;
    for (j = 0; j < e; j++) r *= 3;
    return r;
}

seq_t a(idx_t n)
{
    static const unsigned char base[7] = {0, 3, 4, 2, 3, 4, 11};
    unsigned k;
    idx_t i, E, top;
    if (n <= 6) return (seq_t)base[n];
    k = 0;
    while (k < 63 && (((idx_t)1 << (k + 1)) - 1) <= n) k++;
    /* now 2^k-1 <= n < 2^(k+1)-1 */
    i = n - (((idx_t)1 << k) - 1);
    E = ((idx_t)1 << (k - 1)) - k - 1;
    top = ((idx_t)1 << k);
    if (i < E) return a(i + 1);
    if (i == E) return (seq_t)1;
    if (i == E + 1) return (seq_t)2;
    if (i <= top - 3) return a(i);
    if (i == top - 2) return (seq_t)4 * A271590_p3(k - 2);
    return a(top - 2) + (seq_t)5 * A271590_p3(k - 2);
}
