/*
 * A133735  A000012 * A133734.
 * https://oeis.org/A133735
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = (n-k+1)*A002865(k) for 0<=k<=n, read by rows (A000012 *
 *            A133734); A002865(k)=p(k)-p(k-1), p = partition numbers via
 *            Euler's pentagonal recurrence
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;

    seq_t *p = mem_new(seq_t, (size_t)(k + 1));
    p[0] = 1;
    for (idx_t m = 1; m <= k; m++) {
        seq_t pos = 0, neg = 0;
        for (idx_t j = 1;; j++) {
            idx_t g1 = j * (3 * j - 1) / 2;
            if (g1 > m) break;
            idx_t g2 = j * (3 * j + 1) / 2;
            if (j & 1) {
                pos += p[m - g1];
                if (g2 <= m) pos += p[m - g2];
            } else {
                neg += p[m - g1];
                if (g2 <= m) neg += p[m - g2];
            }
        }
        p[m] = pos - neg;
    }
    seq_t q = (k == 0) ? (seq_t)1 : (p[k] - p[k - 1]);
    mem_free(p);
    return q * (seq_t)(r - k + 1);
}
