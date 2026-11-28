/*
 * A015049  Let m = A013929(n); then a(n) = smallest k such that m divides
 *          k^2.
 * https://oeis.org/A015049
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A019554(A013929(n)); A013929(n) found by sieving
 *            non-squarefree numbers, A019554(m) = Product p^ceil(e/2) over
 *            p^e || m
 * Range:     u8 n <= 199, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A013929_nth(uint64_t n)
{
    uint64_t L = 3 * n + 100;
    for (;;) {
        unsigned char *mark = (unsigned char *)calloc((size_t)(L + 1), 1);
        if (!mark) return 0;
        for (uint64_t i = 2; i * i <= L; ++i)
            for (uint64_t j = i * i; j <= L; j += i * i)
                mark[j] = 1;
        uint64_t cnt = 0;
        for (uint64_t k = 4; k <= L; ++k) {
            if (mark[k] && ++cnt == n) {
                free(mark);
                return k;
            }
        }
        free(mark);
        L *= 2;
    }
}

seq_t a(idx_t n)
{
    uint64_t m = A013929_nth((uint64_t)n);
    seq_t result = 1;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) {
                m /= p;
                ++e;
            }
            for (int i = 0; i < (e + 1) / 2; ++i)
                result = result * (seq_t)p;
        }
    }
    if (m > 1)
        result = result * (seq_t)m;
    return result;
}
