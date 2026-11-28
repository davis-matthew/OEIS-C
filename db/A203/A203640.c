/*
 * A203640  Length of the cycle reached for the map x->A203639(x), starting at
 *          n.
 * https://oeis.org/A203640
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   cycle length reached by iterating f (multiplicative, f(p^e) = e p^(e-1)) from n
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-25)
 * Helpers:   factor_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/factor_u128.h"

/* f can grow (e > p), e.g. from 65536 the orbit passes 2^91; iterates are
   factored exactly in 128 bits; an iterate beyond 2^124 is not followed (the
   search would not end rather than answer wrongly) */
static fu128 f(fu128 x)
{
    fu128 pr[64], r = 1;
    int ex[64], c = factor_u128(x, pr, ex);
    for (int i = 0; i < c; i++) {
        r *= (fu128)ex[i];
        for (int j = 1; j < ex[i]; j++) r *= pr[i];
    }
    if (r >> 124) { volatile int spin = 1; while (spin) {} }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t power = 1, lam = 1;
    fu128 tort = (fu128)n, hare = f(tort);         /* Brent's cycle detection */
    while (tort != hare) {
        if (power == lam) { tort = hare; power *= 2; lam = 0; }
        hare = f(hare);
        lam++;
    }
    return (seq_t)lam;
}
