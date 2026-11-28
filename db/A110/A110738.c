/*
 * A110738  a(n) = common ratio for row n in A112668.
 * https://oeis.org/A110738
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(1)=1; for n>=2, a(n) = smallest b>=2 such that (b^n-1)/(b-1)
 *            is divisible by n (search)
 * Range:     u8 n <= 80, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A110738_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    unsigned __int128 r = 1 % m, x = b % m;
    while (e) {
        if (e & 1) r = (r * x) % m;
        x = (x * x) % m;
        e >>= 1;
    }
    return (uint64_t)r;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    for (uint64_t b = 2; ; ++b) {
        uint64_t m = (uint64_t)n * (b - 1);
        uint64_t p = A110738_powmod(b, (uint64_t)n, m);
        uint64_t t = (p + m - 1) % m;          /* (b^n - 1) mod n(b-1) */
        if ((t / (b - 1)) % (uint64_t)n == 0)
            return (seq_t)b;
    }
}
