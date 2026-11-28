/*
 * A138414  A bisection of A000957.
 * https://oeis.org/A138414
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A000957(2*n+1), where A000957 is Fine's sequence:
 *            A000957(0) = 0, A000957(1) = 1, A000957(k+1) = (Catalan(k) -
 *            A000957(k))/2
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 10, u64 n <= 18, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static int A000957_fixed(void) {
    seq_t z = 0;
    z = z - 1;
    return z > 0;
}

static seq_t A000957_a(idx_t n) {
    if (n == 0) return 0;
    if (!A000957_fixed()) {
        seq_t av = 1, c = 1;
        idx_t k;
        for (k = 1; k < n; k++) {
            av = (c - av) / 2;
            c = c * (seq_t)(4 * k + 2) / (seq_t)(k + 2);
        }
        return av;
    }
    {
        idx_t m = n - 1, i, k;
        seq_t *r = mem_new(seq_t, (size_t)(m + 1));
        seq_t pos = 0, neg = 0;
        r[0] = 1;
        for (i = 1; i <= m; i++) {
            for (k = 1; k < i; k++) r[k] += r[k - 1];
            r[i] = r[i - 1];
        }
        for (k = 0; k <= m; k++) {
            if (((m - k) & 1) == 0) pos += r[k];
            else neg += r[k];
        }
        mem_free(r);
        return pos - neg;
    }
}

seq_t a(idx_t n) {
    return A000957_a(2 * n + 1);
}
