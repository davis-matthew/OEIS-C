/*
 * A182923  a(n) = n$ / A055773(n), where n$ denotes the swinging factorial
 *          (A056040).
 * https://oeis.org/A182923
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n$ / A055773(n), n$ = n!/(floor(n/2)!)^2; computed as the
 *            product over primes p<=n of p^e, e = v_p(n!) -
 *            2*v_p(floor(n/2)!) - [p > n/2]
 * Range:     u8 n <= 14, u16 n <= 34, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 42 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static idx_t A182923_leg(idx_t m, idx_t p)
{
    idx_t e = 0;
    while (m) {
        m /= p;
        e += m;
    }
    return e;
}

seq_t a(idx_t n)
{
    seq_t res = 1;
    if (n < 2) return res;
    idx_t h = n / 2;
    char *comp = (char *)calloc((size_t)n + 1, 1);
    if (!comp) abort();
    for (idx_t p = 2; p <= n; ++p) {
        if (comp[p]) continue;
        for (idx_t q = p * p; q <= n && q > p; q += p) comp[q] = 1;
        idx_t e = A182923_leg(n, p) - 2 * A182923_leg(h, p);
        if (p > h) e -= 1;
        for (idx_t i = 0; i < e; ++i) res *= (seq_t)p;
    }
    free(comp);
    return res;
}
