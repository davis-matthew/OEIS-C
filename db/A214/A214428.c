/*
 * A214428  Carmichael numbers n such that A002322(n) = 2^k * p, where k is an
 *          integer and p is a prime.
 * https://oeis.org/A214428
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard
 * Formula:   finite search (Wright 2012). n = F*Q, where F is a nonempty
 *            product of Fermat primes {3,5,17,257,65537}, p is an odd prime
 *            dividing F-1, and Q is a product of distinct primes 2^j*p+1.
 *            Keep n if it is a Carmichael number with A002322(n) = 2^k*p
 *            (Korselt: n == 1 mod lcm). Search all such n <= 2^62...
 * Range:     u8 none, u16 n <= 3, u32 n <= 7, u64 n <= 8, u128 n <= 8,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

#define A214428_MAXRES 256
#define A214428_MAXQ 128

static uint64_t a214428_res[A214428_MAXRES];
static int a214428_nres = 0;
static bool a214428_done = false;

static void a214428_dfs(const uint64_t *Q, const int *J, int cnt, int start,
                        unsigned __int128 prod, int kmax, uint64_t F,
                        uint64_t p, uint64_t lim, int nonempty) {
    if (nonempty) {
        unsigned __int128 n = (unsigned __int128)F * prod;
        unsigned __int128 L = ((unsigned __int128)1 << kmax) * p;
        if ((n - 1) % L == 0 && a214428_nres < A214428_MAXRES)
            a214428_res[a214428_nres++] = (uint64_t)n;
    }
    for (int i = start; i < cnt; i++) {
        unsigned __int128 np = prod * Q[i];
        if (np > lim) break; /* Q sorted ascending */
        a214428_dfs(Q, J, cnt, i + 1, np, J[i] > kmax ? J[i] : kmax,
                    F, p, lim, 1);
    }
}

static void a214428_build(void) {
    static const uint64_t fp[5] = {3, 5, 17, 257, 65537};
    static const int fe[5] = {1, 2, 4, 8, 16};
    const uint64_t B = (uint64_t)1 << 62;
    uint64_t Q[A214428_MAXQ];
    int J[A214428_MAXQ];

    for (int mask = 1; mask < 32; mask++) {
        uint64_t F = 1;
        int kf = 0;
        for (int i = 0; i < 5; i++)
            if (mask & (1 << i)) {
                F *= fp[i];
                if (fe[i] > kf) kf = fe[i];
            }
        uint64_t m = F - 1;
        if (m == 0) continue;
        uint64_t lim = B / F;
        /* odd prime divisors of F-1 */
        while (m % 2 == 0) m /= 2;
        uint64_t d = 3;
        while (m > 1) {
            uint64_t p;
            if (d * d > m) {
                p = m;
            } else if (m % d == 0) {
                p = d;
            } else {
                d += 2;
                continue;
            }
            while (m % p == 0) m /= p;
            /* collect primes q = 2^j p + 1 <= lim */
            int cnt = 0;
            for (int j = 1; j < 62; j++) {
                if (lim < 1 || p > ((lim - 1) >> j)) break;
                uint64_t q = (p << j) + 1;
                if (is_prime_u64(q) && cnt < A214428_MAXQ) {
                    Q[cnt] = q;
                    J[cnt] = j;
                    cnt++;
                }
            }
            a214428_dfs(Q, J, cnt, 0, (unsigned __int128)1, kf, F, p, lim, 0);
            if (p == d) d += 2;
        }
    }

    /* sort and dedupe */
    for (int i = 1; i < a214428_nres; i++) {
        uint64_t v = a214428_res[i];
        int k = i - 1;
        while (k >= 0 && a214428_res[k] > v) {
            a214428_res[k + 1] = a214428_res[k];
            k--;
        }
        a214428_res[k + 1] = v;
    }
    int w = 0;
    for (int i = 0; i < a214428_nres; i++)
        if (w == 0 || a214428_res[w - 1] != a214428_res[i])
            a214428_res[w++] = a214428_res[i];
    a214428_nres = w;
    a214428_done = true;
}

seq_t a(idx_t n) {
    if (!a214428_done) a214428_build();
    if (n < 1 || n > (idx_t)a214428_nres) return (seq_t)0;
    return (seq_t)a214428_res[n - 1];
}
