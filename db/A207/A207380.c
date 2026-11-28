/*
 * A207380  Total area of the shadows of the three views of a
 *          three-dimensional version of the modular table of partitions with
 *          n sections.
 * https://oeis.org/A207380
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n*A000041(n) + n*(n+1)/2 + A006128(n), where A006128(n) =
 *            Sum_{m=1..n} d(m)*A000041(n-m)
 * Range:     u8 n <= 7, u16 n <= 24, u32 n <= 87, u64 n <= 324,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static idx_t A207380_divcount(idx_t m) {
    idx_t c = 0;
    for (idx_t i = 1; i * i <= m; i++) {
        if (m % i == 0) c += (i * i == m) ? 1 : 2;
    }
    return c;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t *P = mem_new(seq_t, (size_t)n + 1);
    P[0] = 1;
    for (idx_t i = 1; i <= n; i++) {
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            if (g1 > i) break;
            idx_t g2 = k * (3 * k + 1) / 2;
            if (k & 1) {
                pos += P[i - g1];
                if (g2 <= i) pos += P[i - g2];
            } else {
                neg += P[i - g1];
                if (g2 <= i) neg += P[i - g2];
            }
        }
        P[i] = pos - neg;
    }
    seq_t parts = 0;
    for (idx_t m = 1; m <= n; m++) {
        parts += (seq_t)A207380_divcount(m) * P[n - m];
    }
    seq_t tri = ((seq_t)n * ((seq_t)n + 1)) / 2;
    seq_t res = (seq_t)n * P[n] + tri + parts;
    mem_free(P);
    return res;
}
