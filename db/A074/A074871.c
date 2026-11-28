/*
 * A074871  Start with n and repeatedly apply the map k -> T(k) = A053837(k) +
 *          A171765(k); a(n) is the number of steps (at least one) until a
 *          prime is reached, or 0 if no prime is ever reached.
 * https://oeis.org/A074871
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, base
 * Formula:   a(n) = number of iterations of T(k) = (digit sum of k mod 10) +
 *            (0 if k<=10 else product of digits of k) needed to reach a
 *            prime, starting at n (at least one step); 0 if never. Computed
 *            by direct iteration
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t t_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)((unsigned __int128)a * b % m);
}

static uint64_t t_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = t_mulmod(r, b, m);
        b = t_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool t_isprime(uint64_t n)
{
    static const uint64_t bases[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
    if (n < 2) return false;
    for (int i = 0; i < 12; i++) {
        if (n == bases[i]) return true;
        if (n % bases[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        uint64_t x = t_powmod(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = t_mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static uint64_t t_step(uint64_t k)
{
    uint64_t sum = 0, prod = 1, m = k;
    while (m > 0) {
        unsigned d = (unsigned)(m % 10);
        sum += d;
        prod *= d;
        m /= 10;
    }
    if (k <= 10) prod = 0;
    return (sum % 10) + prod;
}

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)n;
    for (int steps = 1; steps <= 500; steps++) {
        k = t_step(k);
        if (t_isprime(k)) return (seq_t)steps;
    }
    return (seq_t)0;
}
