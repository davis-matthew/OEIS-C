/*
 * A182845  a(n) = A002865(2*n-1)+A002865(2*n).
 * https://oeis.org/A182845
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A002865(2*n-1) + A002865(2*n) = p(2n) - p(2n-2), where p
 *            = A000041 (partition numbers, Euler pentagonal recurrence)
 * Range:     u8 n <= 10, u16 n <= 25, u32 n <= 72, u64 n <= 226,
 *            u128 n <= 771, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t N = 2 * n;
    seq_t *p = mem_new(seq_t, (size_t)(N + 1));
    p[0] = 1;
    for (idx_t m = 1; m <= N; m++) {
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            if (g1 > m) break;
            idx_t g2 = k * (3 * k + 1) / 2;
            if (k & 1) {
                pos += p[m - g1];
                if (g2 <= m) pos += p[m - g2];
            } else {
                neg += p[m - g1];
                if (g2 <= m) neg += p[m - g2];
            }
        }
        p[m] = pos - neg;
    }
    seq_t result = p[N] - p[N - 2];
    mem_free(p);
    return result;
}
