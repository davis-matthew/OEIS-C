/*
 * A344881  Numbers such that A011772(k) > A011772(d) for all their proper
 *          divisors d.
 * https://oeis.org/A344881
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A011772(k) > A011772(d) for all proper
 *            divisors d; computed by scan, checking only d = k/p (p prime),
 *            with A011772 via CRT over coprime splits of 2k
 * Range:     u8 n <= 80, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A344881_inv(uint64_t a, uint64_t m)
{
    /* inverse of a modulo m, gcd(a,m)=1, m>1 */
    __int128 r0 = (__int128)m, r1 = (__int128)(a % m), t0 = 0, t1 = 1;
    while (r1 != 0) {
        __int128 q = r0 / r1, tmp;
        tmp = r0 - q * r1; r0 = r1; r1 = tmp;
        tmp = t0 - q * t1; t0 = t1; t1 = tmp;
    }
    if (t0 < 0) t0 += (__int128)m;
    return (uint64_t)t0;
}

/* smallest m>=1 with k | m(m+1)/2 */
static uint64_t A344881_S(uint64_t k)
{
    uint64_t N = 2 * k, pw[24];
    int w = 0;
    uint64_t x = N;
    for (uint64_t p = 2; p * p <= x; p += (p == 2 ? 1 : 2)) {
        if (x % p == 0) {
            uint64_t q = 1;
            while (x % p == 0) { x /= p; q *= p; }
            pw[w++] = q;
        }
    }
    if (x > 1) pw[w++] = x;
    uint64_t best = N;
    for (int mask = 0; mask < (1 << w); mask++) {
        uint64_t A = 1;
        for (int i = 0; i < w; i++)
            if (mask >> i & 1) A *= pw[i];
        uint64_t B = N / A, m;
        if (B == 1) continue;
        uint64_t t = (B - A344881_inv(A, B)) % B;
        m = A * t;
        if (m >= 1 && m < best) best = m;
    }
    return best;
}

static int A344881_ok(uint64_t k)
{
    if (k == 1) return 1;
    uint64_t sk = A344881_S(k), x = k;
    for (uint64_t p = 2; p * p <= x; p += (p == 2 ? 1 : 2)) {
        if (x % p == 0) {
            while (x % p == 0) x /= p;
            if (A344881_S(k / p) >= sk) return 0;
        }
    }
    if (x > 1 && A344881_S(k / x) >= sk) return 0;
    return 1;
}

static uint64_t *A344881_terms = NULL;
static uint64_t A344881_cnt = 0, A344881_cap = 0, A344881_next = 1;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A344881_cnt < (uint64_t)n) {
        if (A344881_ok(A344881_next)) {
            if (A344881_cnt == A344881_cap) {
                A344881_cap = A344881_cap ? A344881_cap * 2 : 1024;
                A344881_terms = (uint64_t *)realloc(A344881_terms, A344881_cap * sizeof(uint64_t));
            }
            A344881_terms[A344881_cnt++] = A344881_next;
        }
        A344881_next++;
    }
    return (seq_t)A344881_terms[n - 1];
}
