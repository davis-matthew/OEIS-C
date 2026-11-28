/*
 * A366259  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A366258(i) = A366258(j) for all i, j >= 1, where A366258 is
 *          Dirichlet inverse of gcd(n, A366275(n)).
 * https://oeis.org/A366259
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of A366258, the
 *            Dirichlet inverse of gcd(n, A366275(n)); computed by a divisor
 *            sieve with exact-equality hashing (mod 2^64 and mod 2^61-1)
 * Range:     u8 n <= 2969, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A366259_small_prime(unsigned k)
{
    unsigned cnt = 0;
    uint64_t c = 1;
    while (cnt < k) {
        ++c;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) ++cnt;
    }
    return c;
}

/* gcd(n, A366275(n)) computed via prime exponents (no overflow) */
static uint64_t A366259_f(uint64_t n, const uint64_t *pr)
{
    unsigned tz = 0;
    while (((n >> tz) & 1ULL) == 0ULL) ++tz;
    uint64_t m = n >> tz;
    uint64_t rev = 0;
    while (m) { rev = (rev << 1) | (m & 1ULL); m >>= 1; }
    m = rev << tz;
    unsigned pos[64];
    unsigned cnt = 0, bitpos = 1;
    uint64_t t = m;
    while (t) {
        if (t & 1ULL) pos[cnt++] = bitpos;
        ++bitpos;
        t >>= 1;
    }
    uint64_t g = 1;
    unsigned prev = 0;
    for (unsigned i = 0; i < cnt; ++i) {
        unsigned e = pos[i] - prev - 1;
        if (i + 1 == cnt) e += 1;
        prev = pos[i];
        uint64_t p = pr[i];
        uint64_t q = n;
        unsigned v = 0;
        while (v < e && q % p == 0) { q /= p; ++v; }
        for (unsigned j = 0; j < v; ++j) g *= p;
    }
    return g;
}

static uint64_t *A366259_rgs = 0;
static uint64_t A366259_cap = 0;

static void A366259_build(uint64_t N)
{
    const uint64_t P = (((uint64_t)1) << 61) - 1;
    uint64_t pr[65];
    for (unsigned i = 0; i < 64; ++i) pr[i] = A366259_small_prime(i + 1);

    uint64_t *f  = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    uint64_t *a1 = (uint64_t *)calloc(N + 1, sizeof(uint64_t));
    uint64_t *a2 = (uint64_t *)calloc(N + 1, sizeof(uint64_t));
    uint64_t *b1 = (uint64_t *)calloc(N + 1, sizeof(uint64_t));
    uint64_t *b2 = (uint64_t *)calloc(N + 1, sizeof(uint64_t));
    uint64_t *r  = (uint64_t *)calloc(N + 1, sizeof(uint64_t));
    uint64_t *h1 = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    uint64_t *h2 = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    uint64_t nd = 0;

    for (uint64_t i = 1; i <= N; ++i) f[i] = A366259_f(i, pr);

    for (uint64_t d = 1; d <= N; ++d) {
        if (d == 1) { b1[1] = 1; b2[1] = 1; }
        else {
            b1[d] = (uint64_t)0 - a1[d];
            b2[d] = (a2[d] == 0) ? 0 : P - a2[d];
        }
        for (uint64_t m = 2 * d, k = 2; m <= N; m += d, ++k) {
            a1[m] += b1[d] * f[k];
            a2[m] = (uint64_t)(((unsigned __int128)a2[m] + (unsigned __int128)b2[d] * f[k]) % P);
        }
        /* RGS */
        uint64_t found = 0;
        for (uint64_t j = 0; j < nd; ++j) {
            if (h1[j] == b1[d] && h2[j] == b2[d]) { found = j + 1; break; }
        }
        if (!found) {
            h1[nd] = b1[d];
            h2[nd] = b2[d];
            ++nd;
            found = nd;
        }
        r[d] = found;
    }
    free(f); free(a1); free(a2); free(b1); free(b2); free(h1); free(h2);
    if (A366259_rgs) free(A366259_rgs);
    A366259_rgs = r;
    A366259_cap = N;
}

seq_t a(idx_t n)
{
    if (n > A366259_cap) {
        uint64_t N = (uint64_t)n;
        uint64_t want = A366259_cap * 2;
        if (want < 1024) want = 1024;
        if (N < want) N = want;
        A366259_build(N);
    }
    return (seq_t)A366259_rgs[n];
}
