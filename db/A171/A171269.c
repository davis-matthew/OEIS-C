/*
 * A171269  Intersection of A171267 and A171268.
 * https://oeis.org/A171269
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, more, nonn, bref
 * Formula:   a(n) = n-th prime p such that p^A007953(p) == p and p^A007954(p)
 *            == p (mod 10^digits(p)); computed by a bounded search (only 3
 *            terms are known below prime(10^8))
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 3, u64 n <= 3, u128 n <= 3,
 *            big any n
 * Validated: partial, pass, 3 terms through n = 3 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A171269_isprime(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t A171269_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    static uint64_t found[16];
    static int cnt = 0;
    static uint64_t next = 2;
    const uint64_t LIMIT = 2000000ULL;

    while ((idx_t)cnt < n && next < LIMIT) {
        uint64_t p = next++;
        if (!A171269_isprime(p)) continue;
        uint64_t mod = 10, t = p / 10, s = 0, prod = 1;
        while (t) { mod *= 10; t /= 10; }
        t = p;
        while (t) {
            uint64_t d = t % 10;
            s += d;
            prod *= d;
            t /= 10;
        }
        if (A171269_powmod(p, s, mod) == p % mod &&
            A171269_powmod(p, prod, mod) == p % mod) {
            if (cnt < 16) found[cnt] = p;
            cnt++;
        }
    }
    if (n >= 1 && (idx_t)cnt >= n && n <= 16)
        return (seq_t)found[n - 1];
    return 0;
}
