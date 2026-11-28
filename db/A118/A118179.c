/*
 * A118179  Numbers which occur only once in A005229.
 * https://oeis.org/A118179
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that k occurs exactly once in A005229, where
 *            A005229: b(1)=b(2)=1, b(n) = b(b(n-2)) + b(n-A) with A=b(n-2);
 *            computed by generating A005229 terms, counting values, doubling
 *            the range until enough
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    uint64_t N = 4 * (uint64_t)n + 64;
    for (;;) {
        uint32_t *b = (uint32_t *)malloc((size_t)(N + 1) * sizeof(uint32_t));
        uint32_t *cnt = (uint32_t *)calloc((size_t)(N + 2), sizeof(uint32_t));
        if (!b || !cnt) { free(b); free(cnt); return (seq_t)0; }
        b[0] = 0; b[1] = 1; b[2] = 1;
        for (uint64_t k = 3; k <= N; k++) {
            uint64_t t = b[k - 2];
            b[k] = (uint32_t)(b[t] + b[k - t]);
        }
        uint64_t T = N + 1;
        for (uint64_t k = N / 2 + 1; k <= N; k++)
            if (b[k] < T) T = b[k];
        for (uint64_t k = 1; k <= N; k++)
            if (b[k] <= N) cnt[b[k]]++;
        uint64_t found = 0;
        uint64_t res = 0;
        for (uint64_t v = 1; v < T; v++) {
            if (cnt[v] == 1) {
                found++;
                if (found == (uint64_t)n) { res = v; break; }
            }
        }
        free(b);
        free(cnt);
        if (res) return (seq_t)res;
        N *= 2;
    }
}
