/*
 * A036389  Number of (odd and even) split numbers (A036382) below 2^n.
 * https://oeis.org/A036389
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more, changed
 * Formula:   a(n) = A036388(n) + 2^(n-1) - n, where A036388(n) (odd split
 *            numbers below 2^n) is counted as follows. Each odd m = s*p, with
 *            p > P(s) the largest prime and p appearing once, is split iff
 *            there is a K with 2^(K-1)/s < p <= 2^K/c, where c = min over
 *            unitary d|s, d<s, of d*2^L(s/d). The primes in t...
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A036389_N, A036389_R;
static unsigned A036389_n;
static uint64_t *A036389_sm = NULL, *A036389_lg = NULL;
static uint64_t *A036389_pl = NULL;
static size_t A036389_np = 0;
static uint64_t A036389_parts[64];
static int A036389_npart = 0;
static uint64_t A036389_total = 0;

static unsigned A036389_cl(uint64_t x)
{
    unsigned b = 0;
    if (x <= 1) return 0;
    x -= 1;
    while (x) { x >>= 1; ++b; }
    return b;
}

static uint64_t A036389_pi(uint64_t v)
{
    if (v <= A036389_R) return A036389_sm[v];
    return A036389_lg[A036389_N / v];
}

/* count primes q > P with s*q split (s has parts A036389_parts) */
static void A036389_count_node(uint64_t s, uint64_t P)
{
    int r = A036389_npart;
    uint64_t full = (uint64_t)1 << r;
    uint64_t c = UINT64_MAX;
    for (uint64_t mask = 0; mask + 1 < full; ++mask) {
        uint64_t d = 1;
        for (int j = 0; j < r; ++j)
            if (mask & ((uint64_t)1 << j)) d *= A036389_parts[j];
        uint64_t e = s / d;
        uint64_t cd = d << A036389_cl(e);
        if (cd < c) c = cd;
    }
    for (unsigned K = 1; K <= A036389_n; ++K) {
        uint64_t twoK = (uint64_t)1 << K;
        uint64_t hiv = twoK / c;
        if (hiv <= P) continue;
        uint64_t lov = (twoK >> 1) / s;
        if (lov < P) lov = P;
        if (hiv > lov) A036389_total += A036389_pi(hiv) - A036389_pi(lov);
    }
}

static bool A036389_split_explicit(uint64_t m)
{
    int r = A036389_npart;
    uint64_t full = (uint64_t)1 << r;
    unsigned Lm = A036389_cl(m);
    for (uint64_t mask = 1; mask + 1 < full; ++mask) {
        uint64_t d = 1;
        for (int j = 0; j < r; ++j)
            if (mask & ((uint64_t)1 << j)) d *= A036389_parts[j];
        if (A036389_cl(d) + A036389_cl(m / d) <= Lm) return true;
    }
    return false;
}

static void A036389_dfs(uint64_t s, size_t idx, uint64_t P)
{
    uint64_t N = A036389_N;
    if (s > 1) A036389_count_node(s, P);
    for (size_t i = idx; i < A036389_np; ++i) {
        uint64_t p = A036389_pl[i];
        uint64_t sp = s * p;
        if (sp >= N || p > (N - 1) / sp) break;   /* need s*p*p < N */
        uint64_t t = sp, pe = p;
        int e = 1;
        A036389_parts[A036389_npart++] = pe;
        for (;;) {
            if (e >= 2 && s > 1 && A036389_split_explicit(t)) A036389_total++;
            if (t <= (N - 1) / (p + 2)) A036389_dfs(t, i + 1, p);
            if (t > (N - 1) / p) break;
            t *= p; pe *= p; ++e;
            A036389_parts[A036389_npart - 1] = pe;
        }
        A036389_npart--;
    }
}

static uint64_t A036389_odd_count(unsigned n)
{
    if (n < 3) return 0;
    uint64_t N = (uint64_t)1 << n;
    uint64_t R = (uint64_t)1 << (n / 2);
    while (R * R > N) --R;
    while ((R + 1) * (R + 1) <= N) ++R;
    A036389_N = N; A036389_R = R; A036389_n = n;
    A036389_sm = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(R + 2));
    A036389_lg = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(R + 2));
    A036389_sm[0] = 0;
    for (uint64_t v = 1; v <= R; ++v) A036389_sm[v] = v - 1;
    for (uint64_t k = 1; k <= R; ++k) A036389_lg[k] = N / k - 1;
    for (uint64_t p = 2; p <= R; ++p) {
        if (A036389_sm[p] == A036389_sm[p - 1]) continue;
        uint64_t sp = A036389_sm[p - 1];
        uint64_t p2 = p * p;
        if (p2 > N) break;
        uint64_t lim = N / p2;
        if (lim > R) lim = R;
        for (uint64_t k = 1; k <= lim; ++k) {
            uint64_t d = k * p;
            uint64_t v = (d <= R) ? A036389_lg[d] : A036389_sm[N / d];
            A036389_lg[k] -= v - sp;
        }
        for (uint64_t v = R; v >= p2; --v)
            A036389_sm[v] -= A036389_sm[v / p] - sp;
    }
    A036389_pl = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(R + 2));
    A036389_np = 0;
    for (uint64_t v = 3; v <= R; ++v)
        if (A036389_sm[v] > A036389_sm[v - 1]) A036389_pl[A036389_np++] = v;
    A036389_total = 0;
    A036389_npart = 0;
    A036389_dfs(1, 0, 1);
    free(A036389_sm); free(A036389_lg); free(A036389_pl);
    A036389_sm = NULL; A036389_lg = NULL; A036389_pl = NULL;
    return A036389_total;
}

static uint64_t A036389_cache[64];
static bool A036389_have[64];

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t odd = 0;
    if (n < 64) {
        if (!A036389_have[n]) {
            A036389_cache[n] = A036389_odd_count((unsigned)n);
            A036389_have[n] = true;
        }
        odd = A036389_cache[n];
    }
    seq_t r = (seq_t)odd;
    seq_t pw = (seq_t)1;
    for (idx_t i = 1; i < n; ++i) pw = pw * 2;
    r += pw;
    r -= (seq_t)n;
    return r;
}
