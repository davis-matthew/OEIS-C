/*
 * A141835  a(n) = Sum of terms in A062901 which are below 10^n.
 * https://oeis.org/A141835
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sum of k < 10^n with 7|k and 7|reverse(k); computed by a
 *            digit DP over (k mod 7, reverse mod 7) on n-digit zero-padded
 *            strings
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 5, u64 n <= 10, u128 n <= 20,
 *            big any n
 * Validated: full, pass, 300 terms through n = 299 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static int A141835_p10(idx_t e)
{
    int r = 1;
    idx_t m = e % 6;
    for (idx_t i = 0; i < m; i++) r = (r * 10) % 7;
    return r;
}

seq_t a(idx_t n)
{
    seq_t *cnt  = mem_new(seq_t, 49);
    seq_t *sum  = mem_new(seq_t, 49);
    seq_t *ncnt = mem_new(seq_t, 49);
    seq_t *nsum = mem_new(seq_t, 49);
    cnt[0] = 1;
    seq_t pw = 1; /* 10^j, weight of the digit in k */
    for (idx_t j = 0; j < n; j++)
    {
        int wk = A141835_p10(j);
        int wr = A141835_p10(n - 1 - j);
        for (int s = 0; s < 49; s++) { ncnt[s] = 0; nsum[s] = 0; }
        for (int s = 0; s < 49; s++)
        {
            int km = s / 7, rm = s % 7;
            for (int d = 0; d < 10; d++)
            {
                int nk = (km + d * wk) % 7;
                int nr = (rm + d * wr) % 7;
                int ns = nk * 7 + nr;
                ncnt[ns] += cnt[s];
                nsum[ns] += sum[s] + cnt[s] * (seq_t)d * pw;
            }
        }
        seq_t *t;
        t = cnt; cnt = ncnt; ncnt = t;
        t = sum; sum = nsum; nsum = t;
        pw *= 10;
    }
    seq_t res = sum[0];
    mem_free(cnt); mem_free(sum); mem_free(ncnt); mem_free(nsum);
    return res;
}
