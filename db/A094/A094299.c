/*
 * A094299  a(0) = 1; for n>0, if gcd(a(n-1),n) = 1 then a(n) = n*a(n-1) else
 *          a(n) = least integer multiple of a(n-1)/n.
 * https://oeis.org/A094299
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(0) = 1; a(n) = n a(n-1) if gcd(a(n-1), n) = 1, else a(n-1)/gcd(a(n-1), n)
 *            (kept as prime exponents)
 * Range:     u8 n <= 7, u16 n <= 18, u32 n <= 31, u64 n <= 72, u128 n <= 128,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint32_t *E = NULL;
static uint64_t ecap = 0, done = 0;

static void need(uint64_t m)
{
    if (m < ecap) return;
    uint64_t nc = ecap ? ecap : 1024;
    while (nc <= m) nc *= 2;
    E = (uint32_t *)realloc(E, nc * sizeof(uint32_t));
    for (uint64_t i = ecap; i < nc; i++) E[i] = 0;
    ecap = nc;
}

/* gcd(a, n) = Prod p^min(E[p], v_p(n)); dividing by it lowers each E[p] by
   that minimum.  The value is a product (exact mod 2^w in fixed widths). */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N < done) { for (uint64_t i = 0; i < ecap; i++) E[i] = 0; done = 0; }
    need(N + 1);
    for (uint64_t i = done + 1; i <= N; i++) {
        uint64_t pr[64], ex[64], m = i;
        int c = 0, coprime = 1;
        for (uint64_t p = 2; p * p <= m; p++)
            if (m % p == 0) { pr[c] = p; ex[c] = 0; while (m % p == 0) { m /= p; ex[c]++; } c++; }
        if (m > 1) { pr[c] = m; ex[c] = 1; c++; }
        for (int k = 0; k < c; k++) if (E[pr[k]]) coprime = 0;
        for (int k = 0; k < c; k++) {
            if (coprime) E[pr[k]] += (uint32_t)ex[k];
            else E[pr[k]] -= (E[pr[k]] < ex[k] ? E[pr[k]] : (uint32_t)ex[k]);
        }
    }
    done = N;
    seq_t v = 1;
    for (uint64_t p = 2; p <= N; p++) for (uint32_t j = 0; j < E[p]; j++) v *= (seq_t)p;
    return v;
}
