/*
 * A299757  Weight of the strict integer partition with FDH number n.
 * https://oeis.org/A299757
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   n = Product f(s_i) over distinct Fermi-Dirac primes
 *            f(s)=A050376(s); a(n) = Sum s_i. The index of q=p^(2^k) is
 *            Sum_{j>=0} pi(floor(q^(1/2^j))). Computed by factoring n and
 *            using a prime-counting table
 * Range:     u8 n <= 1510, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/isqrt.h"

static uint32_t *A299757_pi = NULL;
static idx_t A299757_lim = 0;

static void A299757_ensure(idx_t limit)
{
    if (limit < 2) limit = 2;
    if (limit <= A299757_lim) return;
    uint32_t *t = (uint32_t *)calloc((size_t)limit + 1, sizeof(uint32_t));
    unsigned char *comp = (unsigned char *)calloc((size_t)limit + 1, 1);
    uint32_t cnt = 0;
    for (idx_t i = 2; i <= limit; ++i) {
        if (!comp[i]) {
            ++cnt;
            if (i <= limit / i)
                for (idx_t j = i * i; j <= limit; j += i) comp[j] = 1;
        }
        t[i] = cnt;
    }
    free(comp);
    free(A299757_pi);
    A299757_pi = t;
    A299757_lim = limit;
}

static idx_t A299757_fd_index(idx_t v)
{
    idx_t s = 0;
    while (v >= 2) {
        s += A299757_pi[v];
        v = isqrt(v);
    }
    return s;
}

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    A299757_ensure(n);
    seq_t sum = 0;
    idx_t m = n;
    for (idx_t p = 2; p <= m / p; ++p) {
        if (m % p) continue;
        idx_t e = 0;
        while (m % p == 0) { m /= p; ++e; }
        idx_t v = p;
        while (e) {
            if (e & 1) sum += (seq_t)A299757_fd_index(v);
            e >>= 1;
            if (e) v = v * v;
        }
    }
    if (m > 1) sum += (seq_t)A299757_fd_index(m);
    return sum;
}
