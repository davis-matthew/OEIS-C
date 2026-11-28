/*
 * A049378  Row sums of triangle A049353.
 * https://oeis.org/A049378
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} |Stirling1(n,k)| * A004213(k), where
 *            A004213(0)=1, A004213(n+1) = Sum_{k=0..n}
 *            binomial(n,k)*4^(n-k)*A004213(k)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 16, u128 n <= 28,
 *            big any n
 * Validated: full, pass, 422 terms through n = 421 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    seq_t *av = mem_new(seq_t, N + 2);
    seq_t *prev = mem_new(seq_t, N + 2);
    seq_t *cur = mem_new(seq_t, N + 2);
    seq_t *c = mem_new(seq_t, N + 2);

    /* A004213 via Bell-like triangle */
    av[0] = 1;
    prev[0] = 1;
    av[1] = 1;
    for (size_t m = 1; m < N; m++) {
        cur[0] = prev[m - 1];
        for (size_t j = 1; j <= m; j++) {
            cur[j] = cur[j - 1] + prev[j - 1] * 4;
        }
        av[m + 1] = cur[m];
        for (size_t j = 0; j <= m; j++) prev[j] = cur[j];
    }

    /* unsigned Stirling numbers of the first kind, row n */
    c[0] = 1;
    for (size_t i = 1; i <= N; i++) {
        for (size_t k = i; k >= 1; k--) {
            c[k] = c[k - 1] + (seq_t)(i - 1) * c[k];
        }
        c[0] = 0;
    }

    seq_t sum = 0;
    for (size_t k = 0; k <= N; k++) sum += c[k] * av[k];

    mem_free(av);
    mem_free(prev);
    mem_free(cur);
    mem_free(c);
    return sum;
}
