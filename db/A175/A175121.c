/*
 * A175121  a(n) = A175120(n+1) - A175120(n) - 1.
 * https://oeis.org/A175121
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A175120(n+1) - A175120(n) - 1, with A175120(1)=2 and
 *            A175120(k) = smallest prime p > A175120(k-1) such that
 *            p-A175120(k-1)-1 is composite; computed by direct search
 * Range:     u8 n <= 10, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static bool A175121_isprime(seq_t m)
{
    if (m < 2) return false;
    if (m < 4) return true;
    if (m % 2 == 0) return false;
    for (seq_t i = 3; i <= m / i; i += 2) {
        if (m % i == 0) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    seq_t prev = 2;
    seq_t d = 0;
    for (idx_t k = 1; k <= n; ++k) {
        seq_t p = prev + 1;
        for (;;) {
            ++p;
            if (!A175121_isprime(p)) continue;
            d = p - prev - 1;
            if (d >= 4 && !A175121_isprime(d)) break;
        }
        prev = p;
    }
    return d;
}
