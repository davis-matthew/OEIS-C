/*
 * A303708  Number of aperiodic factorizations of n using elements of A007916
 *          (numbers that are not perfect powers).
 * https://oeis.org/A303708
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d | A052409(n)} mu(d) * A303707(n^(1/d)); a(1) = 0.
 *            A303707(m) is computed by a knapsack DP over the divisors of m,
 *            using non-perfect-power divisors as the allowed factors
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static bool aper_pow_le(uint64_t r, int k, uint64_t x) {
    uint64_t p = 1;
    int i;
    for (i = 0; i < k; i++) {
        if (r != 0 && p > x / r) return false;
        p *= r;
    }
    return p <= x;
}

static uint64_t aper_iroot(uint64_t x, int k) {
    uint64_t lo = 1, hi;
    if (x == 0) return 0;
    if (k >= 64) return 1;
    hi = ((uint64_t)1 << (64 / k + 1 > 63 ? 63 : 64 / k + 1));
    if (hi > x) hi = x;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (aper_pow_le(mid, k, x)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

static bool aper_is_perfect_power(uint64_t x) {
    int k;
    if (x < 4) return x == 1;
    for (k = 2; k < 64; k++) {
        uint64_t r;
        if (((uint64_t)1 << k) > x) break;
        r = aper_iroot(x, k);
        if (r > 1 && aper_pow_le(r, k, x)) {
            /* check exact equality */
            uint64_t p = 1;
            int i;
            for (i = 0; i < k; i++) p *= r;
            if (p == x) return true;
        }
    }
    return false;
}

static int aper_mobius(int k) {
    int m = 1, p;
    for (p = 2; p * p <= k; p++) {
        if (k % p == 0) {
            k /= p;
            if (k % p == 0) return 0;
            m = -m;
        }
    }
    if (k > 1) m = -m;
    return m;
}

static int aper_cmp(const void *x, const void *y) {
    uint64_t a = *(const uint64_t *)x, b = *(const uint64_t *)y;
    return a < b ? -1 : (a > b ? 1 : 0);
}

/* number of factorizations of m into non-perfect-power factors (A303707) */
static seq_t aper_fact_count(uint64_t m) {
    size_t cnt = 0, i, j, D;
    uint64_t d;
    uint64_t *divs;
    seq_t *ways;
    seq_t res;
    if (m <= 1) return (seq_t)1;
    for (d = 1; d <= m / d; d++)
        if (m % d == 0) cnt += (d == m / d) ? 1 : 2;
    divs = (uint64_t *)malloc(cnt * sizeof(uint64_t));
    D = 0;
    for (d = 1; d <= m / d; d++)
        if (m % d == 0) {
            divs[D++] = d;
            if (d != m / d) divs[D++] = m / d;
        }
    qsort(divs, D, sizeof(uint64_t), aper_cmp);
    ways = mem_new(seq_t, D);
    ways[0] = 1;
    for (j = 1; j < D; j++) {
        uint64_t f = divs[j];
        if (aper_is_perfect_power(f)) continue;
        for (i = j; i < D; i++) {
            if (divs[i] % f == 0) {
                uint64_t q = divs[i] / f;
                size_t lo = 0, hi = i;
                while (lo < hi) {
                    size_t mid = (lo + hi) / 2;
                    if (divs[mid] < q) lo = mid + 1;
                    else hi = mid;
                }
                ways[i] += ways[lo];
            }
        }
    }
    res = ways[D - 1];
    mem_free(ways);
    free(divs);
    return res;
}

static uint64_t aper_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n) {
    uint64_t x, g = 0, p;
    seq_t pos = 0, neg = 0;
    uint64_t d;
    if (n <= 1) return (seq_t)0;
    x = (uint64_t)n;
    for (p = 2; p <= x / p; p++) {
        uint64_t c = 0;
        while (x % p == 0) { x /= p; c++; }
        if (c) g = g ? aper_gcd(g, c) : c;
    }
    if (x > 1) g = g ? aper_gcd(g, 1) : 1;
    for (d = 1; d <= g; d++) {
        int mu;
        if (g % d) continue;
        mu = aper_mobius((int)d);
        if (mu == 0) continue;
        {
            seq_t v = aper_fact_count(aper_iroot((uint64_t)n, (int)d));
            if (mu > 0) pos += v;
            else neg += v;
        }
    }
    return pos - neg;
}
