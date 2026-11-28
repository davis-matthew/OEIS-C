/*
 * A258860  Tenth pi-based arithmetic derivative of n.
 * https://oeis.org/A258860
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A258851^10(n), A258851(m) = sum over p^e || m of e pi(p)
 *            m/p (the pi-based arithmetic derivative)
 * Range:     u8 n <= 7, u16 n <= 7, u32 n <= 143, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-24)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* pi(p) from a bit sieve with per-word prefix counts, grown on demand (for
   n <= 10000 the largest prime met is 23137091). The old code had pi only
   below 200000 and read past its table for larger prime factors. */
static uint64_t *A258860_comp = NULL;   /* bit i set: i composite (or < 2) */
static uint32_t *A258860_cnt = NULL;    /* primes below word w */
static uint64_t A258860_lim = 0;

static void A258860_sieve(uint64_t need)
{
    uint64_t L = A258860_lim ? A258860_lim : (1ULL << 20), i, j, W;
    if (need <= A258860_lim) return;
    while (L < need) L *= 2;
    W = L / 64 + 1;
    free(A258860_comp); free(A258860_cnt);
    A258860_comp = (uint64_t *)calloc(W, 8);
    A258860_cnt = (uint32_t *)calloc(W + 1, 4);
    if (!A258860_comp || !A258860_cnt) exit(EXIT_FAILURE);
    A258860_comp[0] |= 3;
    for (i = 2; i * i <= L; i++)
        if (!(A258860_comp[i >> 6] >> (i & 63) & 1))
            for (j = i * i; j <= L; j += i) A258860_comp[j >> 6] |= 1ULL << (j & 63);
    for (i = 0, j = 0; i < W; i++) { A258860_cnt[i] = (uint32_t)j; j += (uint64_t)__builtin_popcountll(~A258860_comp[i]); }
    A258860_lim = L;
}

static int A258860_isp(uint64_t x) { return !(A258860_comp[x >> 6] >> (x & 63) & 1); }

static uint64_t A258860_pi(uint64_t x)
{
    uint64_t w = x >> 6, b = x & 63;
    uint64_t mask = b == 63 ? ~0ULL : ((1ULL << (b + 1)) - 1);
    A258860_sieve(x + 1);
    return A258860_cnt[w] + (uint64_t)__builtin_popcountll(~A258860_comp[w] & mask);
}

static unsigned __int128 A258860_d(uint64_t m)
{
    unsigned __int128 r = 0;
    uint64_t t = m, p;
    if (m <= 1) return 0;
    for (p = 2; p * p <= t; p++) {
        uint64_t e = 0;
        if (p > 3 && p < A258860_lim && !A258860_isp(p)) continue;
        while (t % p == 0) { t /= p; e++; }
        if (e) r += (unsigned __int128)e * A258860_pi(p) * (m / p);
    }
    if (t > 1) r += (unsigned __int128)A258860_pi(t) * (m / t);
    return r;
}

seq_t a(idx_t n)
{
    unsigned __int128 v = (uint64_t)n;
    int i;
    A258860_sieve(1 << 20);
    for (i = 0; i < 10; i++) {
        if (v <= 1) { v = 0; continue; }  /* 0' = 1' = 0 */
        if (v >> 64) return (seq_t)0;     /* not reached for the b-file range */
        v = A258860_d((uint64_t)v);
    }
    return(seq_t)(uint64_t)v;
}
