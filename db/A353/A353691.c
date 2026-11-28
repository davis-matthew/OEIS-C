/*
 * A353691  a(n) is the least number k > n such that h(k)/h(n) is an integer,
 *          where h(n) is the harmonic mean of the divisors of n, or -1 if no
 *          such k exists.
 * https://oeis.org/A353691
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k > n such that h(k)/h(n) is an integer, h(m) =
 *            m d(m)/sigma(m) the harmonic mean of the divisors: n d(n) sigma(k)
 *            divides k d(k) sigma(n)
 * Range:     u8 n <= 5, u16 n <= 31, u32 n <= 255, u64 n <= 255,
 *            u128 n <= 255, big n <= 255
 * Validated: full, timeout, 255 terms through n = 255 (2026-11-24)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* k runs through blocks [L, L + B), each factored by the primes up to
   sqrt(L + B) to give d(k) and sigma(k); the test is exact in 128 bits.
   (The old code sieved smallest prime factors up to 2k and aborted when
   a(64) = 523100160 asked for a 4 GB table.) */
#define A353691_B 65536

static uint32_t *A353691_pr = NULL;
static size_t A353691_np = 0;
static uint64_t A353691_plim = 0;

static void A353691_primes(uint64_t lim)          /* all primes <= lim */
{
    uint64_t i, j;
    unsigned char *c;
    if (lim <= A353691_plim) return;
    lim = lim < 2 * A353691_plim ? 2 * A353691_plim : lim;
    c = (unsigned char *)calloc(lim + 1, 1);
    free(A353691_pr);
    A353691_pr = (uint32_t *)malloc((lim / 2 + 2) * sizeof(uint32_t));
    if (!c || !A353691_pr) exit(EXIT_FAILURE);
    A353691_np = 0;
    for (i = 2; i <= lim; i++) {
        if (c[i]) continue;
        A353691_pr[A353691_np++] = (uint32_t)i;
        for (j = i * i; j <= lim; j += i) c[j] = 1;
    }
    free(c);
    A353691_plim = lim;
}

static void A353691_dsig(uint64_t m, uint64_t *d, uint64_t *s)
{
    uint64_t p, dd = 1, ss = 1;
    for (p = 2; p * p <= m; p++) {
        uint64_t e = 0, q = 1, t = 1;
        while (m % p == 0) { m /= p; e++; q *= p; t += q; }
        if (e) { dd *= e + 1; ss *= t; }
    }
    if (m > 1) { dd *= 2; ss *= m + 1; }
    *d = dd; *s = ss;
}

static unsigned __int128 A353691_gcd(unsigned __int128 x, unsigned __int128 y)
{
    while (y) { unsigned __int128 t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t n)
{
    static uint64_t rem[A353691_B], dk[A353691_B], sk[A353691_B];
    uint64_t N = (uint64_t)n, dn, sn, L;
    unsigned __int128 num, den, g;
    A353691_dsig(N, &dn, &sn);
    num = (unsigned __int128)sn;                  /* h(k)/h(n) = k d(k) sn / (N dn s(k)) */
    den = (unsigned __int128)N * dn;
    g = A353691_gcd(num, den); num /= g; den /= g;
    for (L = N + 1;; L += A353691_B) {
        uint64_t H = L + A353691_B, j;               /* block [L, H) */
        size_t i;
        uint64_t r = 1;
        while ((r + 1) * (r + 1) < H) r++;
        A353691_primes(r + 1);
        for (j = 0; j < A353691_B; j++) { rem[j] = L + j; dk[j] = 1; sk[j] = 1; }
        for (i = 0; i < A353691_np; i++) {
            uint64_t p = A353691_pr[i], m;
            if (p * p >= H) break;
            for (m = (L + p - 1) / p * p; m < H; m += p) {
                uint64_t e = 0, q = 1, t = 1;
                j = m - L;
                while (rem[j] % p == 0) { rem[j] /= p; e++; q *= p; t += q; }
                dk[j] *= e + 1; sk[j] *= t;
            }
        }
        for (j = 0; j < A353691_B; j++) {
            unsigned __int128 lhs;
            if (rem[j] > 1) { dk[j] *= 2; sk[j] *= rem[j] + 1; }
            /* integer iff den s(k) | k d(k) num */
            lhs = (unsigned __int128)(L + j) * dk[j] % ((unsigned __int128)den * sk[j]);
            lhs = lhs * num % ((unsigned __int128)den * sk[j]);
            if (lhs == 0) return (seq_t)(L + j);
        }
    }
}
