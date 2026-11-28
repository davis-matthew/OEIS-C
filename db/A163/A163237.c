/*
 * A163237  a(i,j) = bits of binary expansion of A003188(i) interleaved with
 *          that of A003188(j), then converted with A163241.
 * https://oeis.org/A163237
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   antidiagonal read of a(i,j) = A163241(interleave(A003188(i),
 *            A003188(j))), i = d-k, j = k for n = d(d+1)/2 + k, A003188(m) =
 *            m XOR floor(m/2)
 * Range:     u8 n <= 135, u16 n <= 2079, u32 n <= 2079, u64 n <= 2079,
 *            u128 n <= 2079, big any n
 * Validated: full, pass, 2080 terms through n = 2079 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A163237_swap23(seq_t t) {
    seq_t res = 0;
    seq_t pw = 1;
    while (t != 0) {
        unsigned d = (unsigned)(long long)(t & 3);
        t >>= 2;
        if (d == 2) d = 3;
        else if (d == 3) d = 2;
        res += (seq_t)d * pw;
        pw *= 4;
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t d = 0;
    idx_t start = 0;
    while (start + d + 1 <= n) {
        start += d + 1;
        d++;
    }
    idx_t k = n - start;
    idx_t i = d - k;
    idx_t j = k;
    idx_t gi = i ^ (i >> 1);
    idx_t gj = j ^ (j >> 1);
    seq_t raw = 0;
    seq_t pw = 1;
    while (gi != 0 || gj != 0) {
        if (gi & 1) raw += pw;
        pw *= 2;
        if (gj & 1) raw += pw;
        pw *= 2;
        gi >>= 1;
        gj >>= 1;
    }
    return A163237_swap23(raw);
}
