/*
 * A180613  The number of palindromic primes in the first n terms of A006530.
 * https://oeis.org/A180613
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn, less
 * Formula:   a(n) = #{ i<=n : A006530(i) is in A002385 }, computed by direct
 *            counting (A006530(i) is the greatest prime factor of i, a(1)=1;
 *            A002385 = palindromic primes)
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A180613_gpf(uint64_t m)
{
    uint64_t g = 1;
    while (m % 2 == 0) { g = 2; m /= 2; }
    for (uint64_t i = 3; i * i <= m; i += 2) {
        while (m % i == 0) { g = i; m /= i; }
    }
    if (m > 1) g = m;
    return g;
}

static bool A180613_pal(uint64_t x)
{
    uint64_t r = 0, t = x;
    while (t) { r = r * 10 + t % 10; t /= 10; }
    return r == x;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0;
    for (uint64_t i = 2; i <= (uint64_t)n; i++) {
        uint64_t g = A180613_gpf(i);
        if (A180613_pal(g)) cnt++;
    }
    return (seq_t)cnt;
}
