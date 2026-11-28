/*
 * A188586  a(n) is the smallest m for which A188550(m)=n, or a(n)=0 if no
 *          such m exists.
 * https://oeis.org/A188586
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min{ m : A188550(m) = n }, else 0. Found by a sieve-style
 *            search. A188550(m) = max_{2<=k<=floor(sqrt(m))} c(m-k,k), where
 *            c(N,k) = #{ d | N, d > 1 : k | N - d }. We go through N in
 *            increasing order. When c(N,k) >= n, the value is added to m =
 *            N+k. If k divides at least n-1 of the s proper...
 * Range:     u8 n <= 10, u16 n <= 33, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define A188586_LIMIT ((uint64_t)1 << 26)
#define A188586_RING 16384
#define A188586_FMAX 4096
#define A188586_KMAX 8200

static uint32_t *A188586_spf = NULL;      /* odd-only smallest prime factor */
static uint64_t A188586_L = 0;
static uint64_t A188586_first[A188586_FMAX];
static uint16_t A188586_best[A188586_RING];
static uint32_t A188586_stamp[A188586_KMAX];
static uint64_t A188586_T = 0, A188586_pos = 2;
static bool A188586_exhausted = false;

static uint64_t A188586_D[8192], A188586_TD[8192], A188586_cand[A188586_KMAX];

static uint64_t A188586_isqrt(uint64_t n)
{
    uint64_t r = 0, b = (uint64_t)1 << 62;
    while (b > n) b >>= 2;
    while (b) {
        if (n >= r + b) { n -= r + b; r = (r >> 1) + b; }
        else r >>= 1;
        b >>= 2;
    }
    return r;
}

static int A188586_grow(uint64_t need)
{
    uint64_t L, i, j;
    if (need <= A188586_L) return 1;
    if (need > A188586_LIMIT) return 0;
    L = A188586_L ? A188586_L : 65536;
    while (L < need) L <<= 1;
    if (L > A188586_LIMIT) L = A188586_LIMIT;
    free(A188586_spf);
    A188586_spf = (uint32_t *)calloc((size_t)(L >> 1) + 1, sizeof(uint32_t));
    if (!A188586_spf) { A188586_L = 0; return 0; }
    for (i = 3; i * i <= L; i += 2)
        if (A188586_spf[i >> 1] == 0)
            for (j = i * i; j <= L; j += 2 * i)
                if (A188586_spf[j >> 1] == 0) A188586_spf[j >> 1] = (uint32_t)i;
    A188586_L = L;
    return 1;
}

static int A188586_factor(uint64_t x, uint64_t *P, int *E)
{
    int c = 0;
    if ((x & 1) == 0) {
        int e = 0;
        while ((x & 1) == 0) { x >>= 1; e++; }
        P[c] = 2; E[c++] = e;
    }
    while (x > 1) {
        uint64_t p = A188586_spf[x >> 1];
        int e = 0;
        if (!p) p = x;
        while (x % p == 0) { x /= p; e++; }
        P[c] = p; E[c++] = e;
    }
    return c;
}

/* divisors of x (all, or only those <= bound when bound != 0) into buf; returns count */
static size_t A188586_divs(uint64_t x, uint64_t bound, uint64_t *buf)
{
    uint64_t P[64];
    int E[64];
    int c = A188586_factor(x, P, E), i, e;
    size_t cnt = 1, j, cur;
    buf[0] = 1;
    for (i = 0; i < c; i++) {
        cur = cnt;
        for (j = 0; j < cur; j++) {
            uint64_t v = buf[j];
            for (e = 1; e <= E[i]; e++) {
                v *= P[i];
                if (bound && v > bound) break;
                buf[cnt++] = v;
            }
        }
    }
    return cnt;
}

static void A188586_update(uint64_t m, uint64_t c)
{
    uint16_t *s = &A188586_best[m & (A188586_RING - 1)];
    if (c > *s) *s = (uint16_t)c;
}

static void A188586_restart(uint64_t T)
{
    memset(A188586_best, 0, sizeof(A188586_best));
    memset(A188586_stamp, 0, sizeof(A188586_stamp));
    A188586_T = T;
    A188586_pos = 2;
    A188586_exhausted = false;
}

static int A188586_step(void)
{
    uint64_t N = A188586_pos, K, T = A188586_T, m, v;
    size_t tau, s, i, j, ncand = 0;
    long need;
    if (!A188586_grow(N)) return 0;

    K = A188586_isqrt(N);
    while ((K + 1) * K <= N) K++;
    while (K * (K - 1) > N) K--;

    tau = A188586_divs(N, 0, A188586_D);
    /* keep proper divisors 1 < d < N */
    s = 0;
    for (i = 0; i < tau; i++)
        if (A188586_D[i] > 1 && A188586_D[i] < N) A188586_D[s++] = A188586_D[i];
    need = (long)T - 1;

    if (K >= 2) {
        if (need <= 0) {
            uint64_t k;
            for (k = 2; k <= K; k++) {
                uint64_t h = 0;
                for (i = 0; i < s; i++)
                    if ((N - A188586_D[i]) % k == 0) h++;
                A188586_update(N + k, h + 1);
            }
        } else if ((size_t)need <= s) {
            size_t r = s - (size_t)need + 1, allowed = s - (size_t)need;
            for (i = 0; i < r; i++) {
                size_t nt = A188586_divs(N - A188586_D[i], K, A188586_TD);
                for (j = 0; j < nt; j++) {
                    uint64_t k = A188586_TD[j];
                    if (k >= 2 && A188586_stamp[k] != (uint32_t)N) {
                        A188586_stamp[k] = (uint32_t)N;
                        A188586_cand[ncand++] = k;
                    }
                }
            }
            for (j = 0; j < ncand; j++) {
                uint64_t k = A188586_cand[j];
                size_t h = 0, miss = 0;
                for (i = 0; i < s; i++) {
                    if ((N - A188586_D[i]) % k == 0) h++;
                    else if (++miss > allowed) break;
                }
                if (miss <= allowed && h >= (size_t)need)
                    A188586_update(N + k, (uint64_t)h + 1);
            }
        }
    }

    /* m = N + 2 is now final */
    m = N + 2;
    v = A188586_best[m & (A188586_RING - 1)];
    A188586_best[m & (A188586_RING - 1)] = 0;
    if (v >= T && v > 0 && v < A188586_FMAX && A188586_first[v] == 0)
        A188586_first[v] = m;
    A188586_pos++;
    return 1;
}

seq_t a(idx_t n)
{
    if (n < 1 || n >= A188586_FMAX) return 0;
    if (A188586_first[n]) return (seq_t)A188586_first[n];
    if (A188586_T != 0 && A188586_T <= n && A188586_exhausted) return 0;
    if (A188586_T != n) A188586_restart(n);
    while (!A188586_first[n]) {
        if (!A188586_step()) { A188586_exhausted = true; break; }
    }
    return (seq_t)A188586_first[n];
}
