/*
 * A015051  Let m = A013929(n); then a(n) = smallest k such that m divides
 *          k^4.
 * https://oeis.org/A015051
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A053166(A013929(n)); A013929(n) is found by a sieve for
 *            non-squarefree numbers, A053166(m) = Product_{p^e || m}
 *            p^ceil(e/4)
 * Range:     u8 n <= 199, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    uint64_t limit = (uint64_t)n * 3 + 10;
    uint64_t m = 0;
    for (;;) {
        unsigned char *ns = (unsigned char *)calloc((size_t)(limit + 1), 1);
        if (!ns) return 0;
        for (uint64_t i = 2; i * i <= limit; i++)
            for (uint64_t j = i * i; j <= limit; j += i * i)
                ns[j] = 1;
        uint64_t cnt = 0;
        for (uint64_t k = 4; k <= limit; k++) {
            if (ns[k]) {
                cnt++;
                if (cnt == (uint64_t)n) { m = k; break; }
            }
        }
        free(ns);
        if (m) break;
        limit *= 2;
    }

    seq_t res = 1;
    uint64_t tmp = m;
    for (uint64_t p = 2; p * p <= tmp; p++) {
        if (tmp % p == 0) {
            int c = 0;
            while (tmp % p == 0) { tmp /= p; c++; }
            int e = (c + 3) / 4;
            for (int i = 0; i < e; i++) res *= (seq_t)p;
        }
    }
    if (tmp > 1) res *= (seq_t)tmp;
    return res;
}
