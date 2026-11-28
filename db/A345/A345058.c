/*
 * A345058  Number of distinct k > 0 for which A011772(k) = n.
 * https://oeis.org/A345058
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..A000217(n)} [A011772(i) = A011772(n)]; computed
 *            as the number of divisors k of T(m), m = A011772(n), with
 *            A011772(k) = m (divisor enumeration, A011772 via CRT over splits
 *            of 2k)
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int fac_u64(uint64_t x, uint64_t *p, int *e, int c)
{
    for (uint64_t d = 2; d * d <= x; d += (d == 2 ? 1 : 2)) {
        if (x % d == 0) {
            int k = 0;
            while (x % d == 0) { x /= d; k++; }
            p[c] = d; e[c] = k; c++;
        }
    }
    if (x > 1) { p[c] = x; e[c] = 1; c++; }
    return c;
}

static uint64_t inv_mod_u64(uint64_t a, uint64_t m)
{
    /* a coprime to m, m > 1 */
    __int128 r0 = (__int128)m, r1 = (__int128)(a % m);
    __int128 t0 = 0, t1 = 1;
    while (r1 != 0) {
        __int128 q = r0 / r1;
        __int128 r2 = r0 - q * r1; r0 = r1; r1 = r2;
        __int128 t2 = t0 - q * t1; t0 = t1; t1 = t2;
    }
    if (t0 < 0) t0 += (__int128)m;
    return (uint64_t)t0;
}

/* smallest m>=1 with N | m(m+1) where N has factorization p^e (all e>0) */
static uint64_t smallest_m(const uint64_t *p, const int *e, int c)
{
    uint64_t pp[20];
    for (int i = 0; i < c; i++) {
        uint64_t v = 1;
        for (int j = 0; j < e[i]; j++) v *= p[i];
        pp[i] = v;
    }
    uint64_t best = 0;
    for (unsigned mask = 0; mask < (1u << c); mask++) {
        uint64_t a = 1, b = 1;
        for (int i = 0; i < c; i++) {
            if (mask >> i & 1) a *= pp[i]; else b *= pp[i];
        }
        uint64_t m;
        if (b == 1) m = a;
        else {
            uint64_t t = b - inv_mod_u64(a, b);
            if (t == b) t = 0;
            m = a * t;
            if (m == 0) m = a;
        }
        if (best == 0 || m < best) best = m;
    }
    return best;
}

static uint64_t A011772_u(uint64_t n)
{
    uint64_t p[20]; int e[20];
    int c = fac_u64(2 * n, p, e, 0);
    return smallest_m(p, e, c);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t m = A011772_u((uint64_t)n);
    uint64_t p[40]; int e[40];
    int c = fac_u64(m, p, e, 0);
    c = fac_u64(m + 1, p, e, c);
    int i2 = -1;
    for (int i = 0; i < c; i++) if (p[i] == 2) i2 = i;
    e[i2]--;
    int d[40];
    for (int i = 0; i < c; i++) d[i] = 0;
    uint64_t count = 0;
    for (;;) {
        uint64_t q[40]; int f[40]; int cc = 0;
        for (int i = 0; i < c; i++) {
            int ex = d[i] + (i == i2 ? 1 : 0);
            if (ex > 0) { q[cc] = p[i]; f[cc] = ex; cc++; }
        }
        if (smallest_m(q, f, cc) == m) count++;
        int i = 0;
        while (i < c) {
            if (d[i] < e[i]) { d[i]++; break; }
            d[i] = 0; i++;
        }
        if (i == c) break;
    }
    return (seq_t)count;
}
