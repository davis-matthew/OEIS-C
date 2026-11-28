/*
 * A252737  Row sums of irregular tables A005940, A163511, and A332977.
 * https://oeis.org/A252737
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k = 2^(n-1) .. (2^n)-1} A163511(k).
 *            Computed by DP over the bit patterns: f_j(i) = Sum over n-bit
 *            row prefixes ending with popcount i, with f_j(i) =
 *            f_{j-1}(i)*p(i) + f_{j-1}(i-1); then a(n) = Sum_{i=1..n}
 *            f_n(i)*p(i), where p(i) is the i-th prime
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 20, u128 n <= 33,
 *            big any n
 * Validated: full, pass, 451 terms through n = 450 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    size_t N = (size_t)n;
    uint32_t *pr = (uint32_t *)malloc((N + 2) * sizeof(uint32_t));
    size_t cnt = 0;
    uint32_t c = 2;
    while (cnt < N + 1) {
        bool ok = true;
        for (size_t t = 0; t < cnt && (uint64_t)pr[t] * pr[t] <= c; t++) {
            if (c % pr[t] == 0) { ok = false; break; }
        }
        if (ok) pr[cnt++] = c;
        c++;
    }
    seq_t *f = mem_new(seq_t, N + 2);
    f[0] = 1;
    for (size_t j = 1; j <= N; j++) {
        for (size_t i = j; i >= 1; i--) {
            f[i] = f[i] * (seq_t)pr[i - 1] + f[i - 1];
        }
        f[0] = 0;
    }
    seq_t res = 0;
    for (size_t i = 1; i <= N; i++) {
        res += f[i] * (seq_t)pr[i - 1];
    }
    mem_free(f);
    free(pr);
    return res;
}
