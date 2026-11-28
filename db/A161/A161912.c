/*
 * A161912  a(n) = A040976(n+1) - A006218(n).
 * https://oeis.org/A161912
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, less
 * Formula:   a(n) = prime(n+1) - 2 - Sum_{k=1..n} floor(n/k)
 * Range:     u8 n <= 80, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A161912_pr = NULL;
static size_t A161912_cnt = 0, A161912_cap = 0;

static void A161912_ensure(size_t m) {
    while (A161912_cnt < m) {
        uint64_t c = A161912_cnt == 0 ? 2ULL : A161912_pr[A161912_cnt - 1] + 1ULL;
        for (;; ++c) {
            int ok = 1;
            for (size_t i = 0; i < A161912_cnt && A161912_pr[i] * A161912_pr[i] <= c; ++i) {
                if (c % A161912_pr[i] == 0) { ok = 0; break; }
            }
            if (ok) break;
        }
        if (A161912_cnt == A161912_cap) {
            size_t nc = A161912_cap ? A161912_cap * 2 : 64;
            uint64_t *p = (uint64_t *)realloc(A161912_pr, nc * sizeof(uint64_t));
            if (!p) exit(EXIT_FAILURE);
            A161912_pr = p;
            A161912_cap = nc;
        }
        A161912_pr[A161912_cnt++] = c;
    }
}

seq_t a(idx_t n) {
    A161912_ensure((size_t)n + 1);
    seq_t p = (seq_t)A161912_pr[n];
    seq_t d = 0;
    uint64_t s = 0;
    while ((s + 1) * (s + 1) <= n) s++;
    for (uint64_t i = 1; i <= s; i++) d += (seq_t)(n / i);
    d = d * 2 - (seq_t)s * (seq_t)s;
    return p - 2 - d;
}
