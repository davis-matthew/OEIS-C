/*
 * A182748  Triangle T(n,k) read by rows in which row n lists the first n
 *          terms of A002865, except the first term, in reverse order together
 *          with 0.
 * https://oeis.org/A182748
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A002865(n-k) for 0<=k<n, T(n,n) = 0; row n has n+1
 *            terms, a(n(n+1)/2 + k) = T(n,k)
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <math.h>
#include "../utils/mem.h"

static seq_t A002865_a(idx_t n) {
    if (n == 0) return 1;

    seq_t *p = mem_new(seq_t, (size_t)(n + 1));
    p[0] = 1;

    for (idx_t m = 1; m <= n; m++) {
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

    seq_t result = p[n] - p[n - 1];
    mem_free(p);
    return result;
}

seq_t a(idx_t n) {
    idx_t r = (idx_t)((sqrt(8.0 * (double)n + 1.0) - 1.0) / 2.0);
    while (r > 0 && r * (r + 1) / 2 > n) r--;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    if (k >= r) return 0;
    return A002865_a(r - k);
}
