/*
 * A151852  If A151851 is regarded as a triangle then the rows converge to
 *          this sequence.
 * https://oeis.org/A151852
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A151851(n) + 2*A151851(n+1), where A151851(0..2)=0 and
 *            for n>=3, n=2^i+j with 0<=j<2^i:
 *            A151851(n)=A151851(j)+2*A151851(j+1) (+1 if j=2^i-1)
 * Range:     u8 n <= 85, u16 n <= 85, u32 n <= 85, u64 n <= 85, u128 n <= 85,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 85 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* Fill out[0..m-1] with A151851(lo .. lo+m-1); m <= 80 */
static void A151852_fill(idx_t lo, int m, seq_t *out)
{
    int k = 0;
    while (k < m) {
        idx_t idx = lo + (idx_t)k;
        if (idx <= 2) {
            out[k] = 0;
            k++;
            continue;
        }
        idx_t p = 1;
        while (p <= (idx >> 1))
            p <<= 1;
        idx_t seg = p - (idx - p); /* elements left in this power-of-two block */
        int L = m - k;
        if ((idx_t)L > seg)
            L = (int)seg;
        idx_t j0 = idx - p;
        seq_t tmp[80];
        for (int t = 0; t < 80; ++t)
            tmp[t] = 0;
        A151852_fill(j0, L + 1, tmp);
        for (int t = 0; t < L; ++t) {
            seq_t val = tmp[t] + tmp[t + 1] * 2;
            if (j0 + (idx_t)t == p - 1)
                val += 1;
            out[k + t] = val;
        }
        k += L;
    }
}

seq_t a(idx_t n)
{
    seq_t out[80];
    for (int t = 0; t < 80; ++t)
        out[t] = 0;
    A151852_fill(n, 2, out);
    return out[0] + out[1] * 2;
}
