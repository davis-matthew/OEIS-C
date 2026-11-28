/*
 * A008339  a(1)=1; for n >= 1, a(n+1) = lcm(a(n),n) / gcd(a(n),n).
 * https://oeis.org/A008339
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n+1) = lcm(a(n),n)/gcd(a(n),n): v_p(a(n+1)) = |v_p(a(n)) - v_p(n)|
 * Range:     u8 n <= 8, u16 n <= 17, u32 n <= 32, u64 n <= 65, u128 n <= 128,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* a(n) is kept as its prime exponent vector E[p] (p <= current index), and
   the value is the product Prod p^E[p] taken in seq_t, which is exact in the
   big build and exact mod 2^w in fixed widths (multiplications only). */
static uint32_t *E = NULL;
static uint64_t ecap = 0, done = 1;

static void need(uint64_t m)
{
    if (m < ecap) return;
    uint64_t nc = ecap ? ecap : 1024;
    while (nc <= m) nc *= 2;
    E = (uint32_t *)realloc(E, nc * sizeof(uint32_t));
    for (uint64_t i = ecap; i < nc; i++) E[i] = 0;
    ecap = nc;
}

static seq_t value(uint64_t upto)
{
    seq_t v = 1;
    for (uint64_t p = 2; p <= upto && p < ecap; p++)
        for (uint32_t j = 0; j < E[p]; j++) v *= (seq_t)p;
    return v;
}

/* exponents of m: pr[i]^ex[i] */
static int factor(uint64_t m, uint64_t *pr, uint32_t *ex)
{
    int c = 0;
    for (uint64_t p = 2; p * p <= m; p++)
        if (m % p == 0) { pr[c] = p; ex[c] = 0; while (m % p == 0) { m /= p; ex[c]++; } c++; }
    if (m > 1) { pr[c] = m; ex[c] = 1; c++; }
    return c;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N < done) {
        for (uint64_t i = 0; i < ecap; i++) E[i] = 0;
        done = 1;
    }
    need(N + 1);
    for (; done < N; done++) {
        uint64_t pr[64]; uint32_t ex[64];
        int c = factor(done, pr, ex);
        for (int i = 0; i < c; i++) {
            uint32_t e = E[pr[i]];
            E[pr[i]] = e > ex[i] ? e - ex[i] : ex[i] - e;
        }
    }
    return value(N);
}
