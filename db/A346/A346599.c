/*
 * A346599  Smallest k such that A344005(k) = n.
 * https://oeis.org/A346599
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest k such that A344005(k) = n, where A344005(k) =
 *            least m>0 with k | m*(m+1). Found by searching the divisors k of
 *            n*(n+1)
 * Range:     u8 n <= 36, u16 n <= 396, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned __int128 u128_a346599;

static uint64_t A346599_inv(uint64_t a, uint64_t mod)
{
    int64_t t = 0, nt = 1;
    int64_t r = (int64_t)mod, nr = (int64_t)(a % mod);
    while (nr != 0) {
        int64_t q = r / nr, tmp;
        tmp = t - q * nt; t = nt; nt = tmp;
        tmp = r - q * nr; r = nr; nr = tmp;
    }
    if (t < 0) t += (int64_t)mod;
    return (uint64_t)t;
}

static uint64_t A346599_pp(uint64_t k, uint64_t *pp)
{
    int c = 0;
    uint64_t t = k;
    if ((t & 1ULL) == 0) {
        uint64_t p = 1;
        while ((t & 1ULL) == 0) { t >>= 1; p <<= 1; }
        pp[c++] = p;
    }
    for (uint64_t p = 3; p * p <= t; p += 2) {
        if (t % p == 0) {
            uint64_t q = 1;
            while (t % p == 0) { t /= p; q *= p; }
            pp[c++] = q;
        }
    }
    if (t > 1) pp[c++] = t;
    return (uint64_t)c;
}

/* A344005(k) */
static uint64_t A346599_A344005(uint64_t k)
{
    if (k == 1) return 1;
    uint64_t pp[64];
    int c = (int)A346599_pp(k, pp);
    uint64_t best = k - 1;
    if (c == 1) return best;
    for (uint64_t mask = 1; mask < (1ULL << c) - 1; mask++) {
        uint64_t u = 1, v = 1;
        for (int i = 0; i < c; i++) {
            if (mask & (1ULL << i)) u *= pp[i]; else v *= pp[i];
        }
        /* m = u*t, u*t ≡ -1 mod v */
        uint64_t iv = A346599_inv(u % v, v);
        uint64_t t = (uint64_t)(((u128_a346599)(v - 1) * iv) % v);
        uint64_t m = u * t;
        if (m == 0) m = k;
        if (m < best) best = m;
    }
    return best;
}

static void A346599_factor(uint64_t x, uint64_t *ps, int *es, int *c)
{
    for (uint64_t p = 2; p * p <= x; p += (p == 2 ? 1 : 2)) {
        if (x % p == 0) {
            int e = 0;
            while (x % p == 0) { x /= p; e++; }
            ps[*c] = p; es[*c] = e; (*c)++;
        }
    }
    if (x > 1) { ps[*c] = x; es[*c] = 1; (*c)++; }
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t ps[64];
    int es[64];
    int c = 0;
    A346599_factor(N, ps, es, &c);
    A346599_factor(N + 1, ps, es, &c);

    size_t cnt = 1;
    for (int i = 0; i < c; i++) cnt *= (size_t)(es[i] + 1);
    uint64_t *divs = (uint64_t *)malloc(cnt * sizeof(uint64_t));
    size_t len = 1;
    divs[0] = 1;
    for (int i = 0; i < c; i++) {
        size_t cur = len;
        uint64_t pw = 1;
        for (int e = 1; e <= es[i]; e++) {
            pw *= ps[i];
            for (size_t j = 0; j < cur; j++) divs[len++] = divs[j] * pw;
        }
    }
    uint64_t best = N * (N + 1);
    for (size_t j = 0; j < len; j++) {
        uint64_t k = divs[j];
        if (k >= best) continue;
        if (A346599_A344005(k) == N) best = k;
    }
    free(divs);
    return (seq_t)best;
}
