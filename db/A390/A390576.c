/*
 * A390576  Smallest integer greater than 1 and coprime to A013929(n) whose
 *          radix-A013929(n) congruence speed never stabilizes.
 * https://oeis.org/A390576
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard, changed
 * Formula:   a(n) = least m>1 with gcd(m,N)=1, N=A013929(n), such that the
 *            minimum over primes p|N of s_p/e_p is a non-integer, where
 *            e_p=v_p(N), s_p=v_p(m^ord_p(m)-1) (p odd), s_2=v_2(m^2-1)-1;
 *            computed by search over m
 * Range:     u8 n <= 28, u16 n <= 194, u32 n <= 194, u64 n <= 194,
 *            u128 n <= 194, big any n
 * Validated: full, pass, 194 terms through n = 194 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned __int128 A390576_u128;

static uint64_t A390576_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((A390576_u128)a * b) % m);
}

static uint64_t A390576_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A390576_mulmod(r, b, m);
        b = A390576_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static uint64_t A390576_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

/* count of non-squarefree numbers <= x */
static uint64_t A390576_count(uint64_t x)
{
    uint64_t cnt = 0;
    for (uint64_t k = 4; k <= x; k++) {
        bool nsf = false;
        for (uint64_t d = 2; d * d <= k; d++)
            if (k % (d * d) == 0) { nsf = true; break; }
        if (nsf) cnt++;
    }
    return cnt;
}

static uint64_t A390576_nth_nonsf(uint64_t n)
{
    uint64_t cnt = 0;
    for (uint64_t k = 4;; k++) {
        bool nsf = false;
        for (uint64_t d = 2; d * d <= k; d++)
            if (k % (d * d) == 0) { nsf = true; break; }
        if (nsf) { cnt++; if (cnt == n) return k; }
    }
}

/* v_p(m^ord_p(m) - 1) for odd p (capped), or v_2(m^2-1)-1 for p=2 */
static uint64_t A390576_s(uint64_t m, uint64_t p)
{
    if (p == 2) {
        A390576_u128 v = (A390576_u128)m * m - 1;
        uint64_t c = 0;
        while ((v & 1) == 0) { v >>= 1; c++; }
        return c - 1;
    }
    uint64_t ord = 1, x = m % p;
    uint64_t t = x;
    while (t != 1) { t = (uint64_t)(((A390576_u128)t * x) % p); ord++; }
    uint64_t pk = p, K = 1;
    while ((A390576_u128)pk * p < ((A390576_u128)1 << 62)) { pk *= p; K++; }
    uint64_t y = A390576_powmod(m, ord, pk);
    if (y == 1) return K;
    y -= 1;
    uint64_t c = 0;
    while (y % p == 0) { y /= p; c++; }
    return c;
}

seq_t a(idx_t n)
{
    (void)A390576_count;
    uint64_t N = A390576_nth_nonsf((uint64_t)n);
    uint64_t ps[20], es[20];
    int cnt = 0;
    uint64_t t = N;
    for (uint64_t p = 2; p * p <= t; p++) {
        if (t % p == 0) {
            uint64_t e = 0;
            while (t % p == 0) { t /= p; e++; }
            ps[cnt] = p; es[cnt] = e; cnt++;
        }
    }
    if (t > 1) { ps[cnt] = t; es[cnt] = 1; cnt++; }

    for (uint64_t m = 2;; m++) {
        if (A390576_gcd(m, N) != 1) continue;
        uint64_t bs = 0, be = 0;
        for (int i = 0; i < cnt; i++) {
            uint64_t s = A390576_s(m, ps[i]);
            if (i == 0 || (A390576_u128)s * be < (A390576_u128)bs * es[i]) {
                bs = s; be = es[i];
            }
        }
        if (bs % be != 0) return (seq_t)m;
    }
}
