/*
 * A117877  Least p=prime(k) for which A118123(k)=n.
 * https://oeis.org/A117877
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   search over consecutive primes p < q (segmented sieve): A118123
 *            value for p is #{ d | (2p - q) : d > q - p }; a(n) = least p
 *            whose value equals n
 * Range:     u8 n <= 8, u16 n <= 32, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 40 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define A117877_MAXN 1024
#define A117877_SEG  (1u << 18)
#define A117877_W    2048u

static uint32_t *A117877_bp = NULL;   /* base primes */
static size_t    A117877_nbp = 0;
static uint64_t  A117877_blim = 0;

static void A117877_ensure_base(uint64_t need)
{
    if (A117877_blim >= need) return;
    uint64_t lim = A117877_blim * 2;
    if (lim < need) lim = need;
    if (lim < 65536) lim = 65536;
    unsigned char *s = (unsigned char *)malloc((size_t)lim + 1);
    if (!s) abort();
    memset(s, 1, (size_t)lim + 1);
    s[0] = 0; s[1] = 0;
    for (uint64_t i = 2; i * i <= lim; ++i)
        if (s[i])
            for (uint64_t j = i * i; j <= lim; j += i) s[j] = 0;
    size_t cnt = 0;
    for (uint64_t i = 2; i <= lim; ++i) if (s[i]) ++cnt;
    free(A117877_bp);
    A117877_bp = (uint32_t *)malloc(cnt * sizeof(uint32_t));
    if (!A117877_bp) abort();
    size_t k = 0;
    for (uint64_t i = 2; i <= lim; ++i) if (s[i]) A117877_bp[k++] = (uint32_t)i;
    A117877_nbp = cnt;
    A117877_blim = lim;
    free(s);
}

static uint64_t A117877_isqrt(uint64_t x)
{
    uint64_t r = 0;
    while ((r + 1) * (r + 1) <= x) {
        uint64_t step = 1;
        while ((r + step * 2) * (r + step * 2) <= x) step *= 2;
        r += step;
    }
    return r;
}

static uint64_t A117877_found[A117877_MAXN];
static bool     A117877_has[A117877_MAXN];
static uint64_t A117877_L = 2;

static unsigned char *A117877_isp = NULL;
static unsigned char *A117877_need = NULL;
static uint64_t      *A117877_rem = NULL;
static uint32_t      *A117877_tau = NULL;
static uint64_t      *A117877_P = NULL;
static uint64_t      *A117877_G = NULL;
static uint64_t      *A117877_M = NULL;

static void A117877_segment(void)
{
    const uint64_t S = A117877_SEG, W = A117877_W;
    uint64_t L = A117877_L;
    uint64_t hp = L + S + W;               /* prime sieve range [L, hp) */
    size_t psz = (size_t)(S + W);

    if (!A117877_isp) {
        A117877_isp  = (unsigned char *)malloc(psz);
        A117877_need = (unsigned char *)malloc(psz);
        A117877_rem  = (uint64_t *)malloc(psz * sizeof(uint64_t));
        A117877_tau  = (uint32_t *)malloc(psz * sizeof(uint32_t));
        A117877_P    = (uint64_t *)malloc((size_t)S * sizeof(uint64_t));
        A117877_G    = (uint64_t *)malloc((size_t)S * sizeof(uint64_t));
        A117877_M    = (uint64_t *)malloc((size_t)S * sizeof(uint64_t));
        if (!A117877_isp || !A117877_need || !A117877_rem || !A117877_tau ||
            !A117877_P || !A117877_G || !A117877_M) abort();
    }
    A117877_ensure_base(A117877_isqrt(hp) + 2);

    unsigned char *isp = A117877_isp;
    memset(isp, 1, psz);
    for (size_t i = 0; i < A117877_nbp; ++i) {
        uint64_t r = A117877_bp[i];
        if (r * r >= hp) break;
        uint64_t st = ((L + r - 1) / r) * r;
        if (st < r * r) st = r * r;
        for (uint64_t j = st; j < hp; j += r) isp[j - L] = 0;
    }

    uint64_t lo = L > W ? L - W : 1;
    uint64_t hi = L + S;                    /* factor range [lo, hi) */
    size_t fsz = (size_t)(hi - lo);
    memset(A117877_need, 0, fsz);

    size_t np = 0;
    size_t nxt = 0;
    for (size_t i = 0; i < (size_t)S; ++i) {
        if (!isp[i]) continue;
        if (nxt <= i) {
            nxt = i + 1;
            while (nxt < psz && !isp[nxt]) ++nxt;
        }
        if (nxt >= psz) continue;          /* gap too large: not reachable */
        uint64_t p = L + i, q = L + nxt;
        uint64_t m = 2 * p - q;
        if (m < lo) continue;               /* not reachable in practice */
        A117877_P[np] = p; A117877_G[np] = q - p; A117877_M[np] = m;
        ++np;
        size_t idx = (size_t)(m - lo);
        A117877_need[idx] = 1;
        A117877_rem[idx] = m;
        A117877_tau[idx] = 1;
    }

    for (size_t i = 0; i < A117877_nbp; ++i) {
        uint64_t r = A117877_bp[i];
        if (r * r >= hi) break;
        uint64_t st = ((lo + r - 1) / r) * r;
        for (uint64_t j = st; j < hi; j += r) {
            size_t idx = (size_t)(j - lo);
            if (!A117877_need[idx]) continue;
            uint64_t v = A117877_rem[idx];
            uint32_t e = 0;
            while (v % r == 0) { v /= r; ++e; }
            A117877_rem[idx] = v;
            A117877_tau[idx] *= (e + 1);
        }
    }

    for (size_t k = 0; k < np; ++k) {
        uint64_t m = A117877_M[k], g = A117877_G[k];
        size_t idx = (size_t)(m - lo);
        uint64_t t = A117877_tau[idx];
        if (A117877_rem[idx] > 1) t *= 2;
        uint64_t small = 0;
        for (uint64_t d = 1; d <= g && d <= m; ++d)
            if (m % d == 0) ++small;
        uint64_t c = t - small;
        if (c < A117877_MAXN && !A117877_has[c]) {
            A117877_has[c] = true;
            A117877_found[c] = A117877_P[k];
        }
    }

    A117877_L = L + S;
}

seq_t a(idx_t n)
{
    if (n >= A117877_MAXN) return 0;
    while (!A117877_has[n]) A117877_segment();
    return (seq_t)A117877_found[n];
}
