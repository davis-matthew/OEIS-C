/*
 * A283524  a(n) is the smallest k such that there is no x with sigma(x) =
 *          k*n.
 * https://oeis.org/A283524
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k with no x such that sigma(x) = k n; the existence of
 *            x tested exactly over products of sigma(p^e) dividing k n
 * Range:     u8 n <= 119, u16 n <= 7559, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-24)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/is_prime_u64.h"

/* Is m = sigma(x) for some x? x = prod p^e, sigma(x) = prod sigma(p^e) over
   distinct primes, so collect the divisors s of m that are sigma(p^e) =
   1 + p + ... + p^e for a prime p, and search products of them over
   increasing p. (The old test missed solutions: it said 9260*2160 is not a
   value of sigma; a(2160) = 24509.) */
typedef struct { uint64_t p, s; } S283;
static S283 *S283_c = NULL;
static size_t S283_n = 0, S283_cap = 0;

static int S283_cmp(const void *a, const void *b)
{
    const S283 *x = (const S283 *)a, *y = (const S283 *)b;
    if (x->p != y->p) return x->p < y->p ? -1 : 1;
    return x->s < y->s ? -1 : (x->s > y->s);
}

static void S283_add(uint64_t p, uint64_t s)
{
    if (S283_n == S283_cap) {
        S283_cap = S283_cap ? 2 * S283_cap : 256;
        S283_c = (S283 *)realloc(S283_c, S283_cap * sizeof(S283));
        if (!S283_c) exit(EXIT_FAILURE);
    }
    S283_c[S283_n].p = p; S283_c[S283_n].s = s; S283_n++;
}


/* divisors of m = k N from the factorization of N (kept between calls) and
   of k (trial division) */
static uint64_t FD_N = 0, FD_np[64];
static int FD_ne[64], FD_nn = 0;
static uint64_t *FD_d = NULL;
static size_t FD_dn = 0, FD_dcap = 0;

static void FD_fac(uint64_t x, uint64_t *pr, int *ex, int *cnt)
{
    uint64_t q;
    *cnt = 0;
    for (q = 2; q * q <= x; q += (q == 2 ? 1 : 2))
        if (x % q == 0) {
            int e = 0;
            while (x % q == 0) { x /= q; e++; }
            pr[*cnt] = q; ex[(*cnt)++] = e;
        }
    if (x > 1) { pr[*cnt] = x; ex[(*cnt)++] = 1; }
}

static void FD_push(uint64_t d)
{
    if (FD_dn == FD_dcap) {
        FD_dcap = FD_dcap ? 2 * FD_dcap : 1024;
        FD_d = (uint64_t *)realloc(FD_d, FD_dcap * sizeof(uint64_t));
        if (!FD_d) exit(EXIT_FAILURE);
    }
    FD_d[FD_dn++] = d;
}

static void FD_divisors(uint64_t N, uint64_t k)
{
    uint64_t pr[128], kp[64];
    int ex[128], ke[64], c, kc, i, j;
    if (N != FD_N) { FD_fac(N, FD_np, FD_ne, &FD_nn); FD_N = N; }
    FD_fac(k, kp, ke, &kc);
    c = FD_nn;
    for (i = 0; i < c; i++) { pr[i] = FD_np[i]; ex[i] = FD_ne[i]; }
    for (j = 0; j < kc; j++) {
        for (i = 0; i < c; i++) if (pr[i] == kp[j]) { ex[i] += ke[j]; break; }
        if (i == c) { pr[c] = kp[j]; ex[c++] = ke[j]; }
    }
    FD_dn = 0;
    FD_push(1);
    for (i = 0; i < c; i++) {
        size_t old = FD_dn, t;
        uint64_t pw = 1;
        int e;
        for (e = 1; e <= ex[i]; e++) {
            pw *= pr[i];
            for (t = 0; t < old; t++) FD_push(FD_d[t] * pw);
        }
    }
}

static void S283_cands(uint64_t N, uint64_t k)
{
    uint64_t m = k * N, p;
    size_t i;
    S283_n = 0;
    FD_divisors(N, k);
    for (i = 0; i < FD_dn; i++) {
        uint64_t d = FD_d[i], r;
        if (d < 3) continue;
        if (is_prime_u64(d - 1)) S283_add(d - 1, d);              /* e = 1: d = p + 1 */
        r = (uint64_t)sqrtl((long double)(4 * d - 3));             /* e = 2: d = p^2 + p + 1 */
        while (r * r > 4 * d - 3) r--;
        while ((r + 1) * (r + 1) <= 4 * d - 3) r++;
        if (r * r == 4 * d - 3 && (r & 1) && is_prime_u64((r - 1) / 2))
            S283_add((r - 1) / 2, d);
    }
    for (p = 2; p * p * p < m; p++) {                    /* e >= 3: s > p^3 */
        unsigned __int128 q = (unsigned __int128)p * p * p, s = 1 + p + (uint64_t)p * p + q;
        if (!is_prime_u64(p)) continue;
        while (s <= m) {
            if (m % (uint64_t)s == 0) S283_add(p, (uint64_t)s);
            q *= p; s += q;
        }
    }
    qsort(S283_c, S283_n, sizeof(S283), S283_cmp);
}

static int S283_go(uint64_t m, uint64_t lastp, size_t i)
{
    if (m == 1) return 1;
    for (; i < S283_n; i++) {
        if (S283_c[i].p <= lastp) continue;
        if (m % S283_c[i].s == 0 && S283_go(m / S283_c[i].s, S283_c[i].p, i + 1)) return 1;
    }
    return 0;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, k;
    for (k = 1; ; k++) {
        uint64_t m = k * N;
        if (m == 1) continue;                     /* sigma(1) = 1 */
        S283_cands(N, k);
        if (!S283_go(m, 0, 0)) return (seq_t)k;
    }
}
