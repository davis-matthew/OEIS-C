/*
 * A015050  Let m = A013929(n); then a(n) = smallest k such that m divides
 *          k^3.
 * https://oeis.org/A015050
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A019555(A013929(n)); m = n-th non-squarefree number
 *            (sieve), a(n) = product of p^ceil(e/3) over p^e || m
 * Range:     u8 n <= 199, u16 n <= 10491, u32 n <= 10491, u64 n <= 10491,
 *            u128 n <= 10491, big any n
 * Validated: full, pass, 10491 terms through n = 10491 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static unsigned char *A015050_ns = NULL;   /* 1 = not squarefree */
static idx_t A015050_lim = 0;

static void A015050_sieve(idx_t lim)
{
    if (A015050_ns) free(A015050_ns);
    A015050_ns = (unsigned char *)calloc((size_t)lim + 1, 1);
    A015050_lim = lim;
    for (idx_t i = 2; i * i <= lim; ++i) {
        idx_t s = i * i;
        for (idx_t j = s; j <= lim; j += s)
            A015050_ns[j] = 1;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    idx_t m = 0;
    for (;;) {
        if (A015050_lim < 3 * n + 100)
            A015050_sieve(3 * n + 100);
        idx_t cnt = 0;
        for (idx_t x = 1; x <= A015050_lim; ++x) {
            if (A015050_ns[x]) {
                if (++cnt == n) { m = x; break; }
            }
        }
        if (m) break;
        A015050_sieve(A015050_lim * 2);
    }

    seq_t res = (seq_t)1;
    idx_t t = m;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            int e = 0;
            while (t % p == 0) { t /= p; ++e; }
            int c = (e + 2) / 3;
            for (int i = 0; i < c; ++i) res *= (seq_t)p;
        }
    }
    if (t > 1) res *= (seq_t)t;
    return res;
}
