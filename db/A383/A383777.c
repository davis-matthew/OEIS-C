/*
 * A383777  a(n) is the number of steps that n requires to reach 0 under the
 *          map: x -> 2*x + 1 if x is even; 0 if x = 1; x - lpf(x) otherwise
 *          where lpf(x) is the least prime factor of x. a(n) = -1 if 0 is
 *          never reached.
 * https://oeis.org/A383777
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   steps to reach 0 under x -> 2x+1 (x even), 0 (x = 1), x -
 *            lpf(x) (x odd > 1), followed in 128 bits (trajectories from n
 *            <= 10^4 reach 79 bits, e.g. from 2992); lpf by trial division to
 *            2^20, then Miller-Rabin with the first 13 prime bases
 *            (deterministic below 3.3e24) and Pollard rho if composite
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

/* The old code kept x in 64 bits; from n = 2992 the trajectory passes
   2^64 and 2x+1 wrapped (a(2992) came out 122, not 134). */
typedef unsigned __int128 A383777_u;

static A383777_u A383777_mulmod(A383777_u a, A383777_u b, A383777_u m)
{
    A383777_u r = 0;
    a %= m;
    if ((m >> 63) == 0) return (A383777_u)((uint64_t)a * (unsigned __int128)(uint64_t)(b % m) % (uint64_t)m);
    while (b) {                 /* m < 2^127 here, so r + a does not wrap */
        if (b & 1) { r += a; if (r >= m) r -= m; }
        a += a; if (a >= m) a -= m;
        b >>= 1;
    }
    return r;
}

static A383777_u A383777_powmod(A383777_u b, A383777_u e, A383777_u m)
{
    A383777_u r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = A383777_mulmod(r, b, m);
        b = A383777_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

/* Miller-Rabin with the first 13 prime bases: deterministic for n < 3.3e24 */
static bool A383777_isprime(A383777_u n)
{
    static const unsigned B[13] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41};
    A383777_u d = n - 1;
    int s = 0, i, r;
    if (n < 2) return false;
    for (i = 0; i < 13; i++) if (n % B[i] == 0) return n == B[i];
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (i = 0; i < 13; i++) {
        A383777_u x = A383777_powmod(B[i], d, n);
        if (x == 1 || x == n - 1) continue;
        for (r = 1; r < s; r++) { x = A383777_mulmod(x, x, n); if (x == n - 1) break; }
        if (r == s) return false;
    }
    return true;
}

static A383777_u A383777_gcd(A383777_u a, A383777_u b)
{
    while (b) { A383777_u t = a % b; a = b; b = t; }
    return a;
}

/* a nontrivial factor of the odd composite m (Pollard rho, Floyd) */
static A383777_u A383777_rho(A383777_u m)
{
    A383777_u c;
    for (c = 1;; c++) {
        A383777_u x = 2, y = 2, g = 1;
        while (g == 1) {
            x = (A383777_mulmod(x, x, m) + c) % m;
            y = (A383777_mulmod(y, y, m) + c) % m;
            y = (A383777_mulmod(y, y, m) + c) % m;
            g = A383777_gcd(x > y ? x - y : y - x, m);
        }
        if (g != m) return g;
    }
}

/* least prime factor of m (m odd, no factor below 2^20) */
static A383777_u A383777_lpf_big(A383777_u m)
{
    A383777_u d, a, b;
    if (A383777_isprime(m)) return m;
    d = A383777_rho(m);
    a = A383777_lpf_big(d);
    b = A383777_lpf_big(m / d);
    return a < b ? a : b;
}

static A383777_u A383777_lpf(A383777_u x)
{
    uint64_t d;
    if ((x & 1) == 0) return 2;
    for (d = 3; d < (1u << 20); d += 2) {
        if ((A383777_u)d * d > x) return x;
        if (x % d == 0) return d;
    }
    return A383777_lpf_big(x);
}

seq_t a(idx_t n)
{
    A383777_u x = (A383777_u)n;
    uint64_t steps = 0;
    while (x != 0) {
        if (x == 1) { steps++; break; }
        if ((x & 1) == 0) x = 2 * x + 1;
        else x -= A383777_lpf(x);
        steps++;
    }
    return (seq_t)steps;
}
