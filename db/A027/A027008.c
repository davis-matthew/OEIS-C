/*
 * A027008  a(n) = greatest number in row n of array T given by A026998.
 * https://oeis.org/A027008
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max_{0<=k<=n} T(n,k), where T(n,k) = Lucas(2k+1) if 2k <=
 *            n, else T(n,k) = Sum_{t=0..2(n-k)} Lucas(2(n-k)-t+1) *
 *            C(2k-n+t-1, t)
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 33, u64 n <= 65, u128 n <= 129,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    size_t sz = (size_t)n + 3;
    seq_t *L = mem_new(seq_t, sz);
    L[0] = (seq_t)2;
    L[1] = (seq_t)1;
    for (size_t i = 2; i < sz; ++i) L[i] = L[i - 1] + L[i - 2];

    seq_t best = (seq_t)0;
    for (idx_t k = 0; k <= n; ++k) {
        seq_t val;
        if (2 * k <= n) {
            val = L[2 * k + 1];
        } else {
            idx_t m = 2 * (n - k);
            idx_t p = 2 * k - n;
            seq_t sum = (seq_t)0;
            seq_t bin = (seq_t)1;            /* C(p-1+t, t) */
            for (idx_t t = 0; t <= m; ++t) {
                sum += L[m - t + 1] * bin;
                if (t < m) {
                    /* bin *= (p+t)/(t+1), exactly, without oversized intermediates */
                    seq_t num = (seq_t)(p + t);
                    seq_t den = (seq_t)(t + 1);
                    seq_t g = gcd(bin, den);
                    seq_t b1 = bin / g;
                    seq_t d1 = den / g;
                    bin = b1 * (num / d1);
                }
            }
            val = sum;
        }
        if (val > best) best = val;
    }
    mem_free(L);
    return best;
}
