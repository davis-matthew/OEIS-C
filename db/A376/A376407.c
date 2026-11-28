/*
 * A376407  a(0) = 0, and for n > 0, a(n) = a(n-1) + A019565(a(n-1)), where
 *          A019565 is the base-2 exp-function.
 * https://oeis.org/A376407
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0, a(n) = a(n-1) + A019565(a(n-1)) for n > 0, where
 *            A019565(m) = Product_{k in bits of m} prime(k+1)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 7, u64 n <= 8, u128 n <= 8,
 *            big any n
 * Validated: full, pass, 11 terms through n = 10 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A376407_isp(uint64_t n)
{
    if (n < 2) return false;
    if (n < 4) return true;
    if ((n & 1) == 0 || n % 3 == 0) return false;
    for (uint64_t d = 5; d * d <= n; d += 6)
        if (n % d == 0 || n % (d + 2) == 0) return false;
    return true;
}

static seq_t A376407_exp(seq_t m)
{
    seq_t result = 1;
    uint64_t p = 2;
    while (m != 0) {
        if ((m & 1) != 0) result *= (seq_t)p;
        m >>= 1;
        if (m == 0) break;
        do { ++p; } while (!A376407_isp(p));
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t cur = 0;
    for (idx_t i = 1; i <= n; ++i) {
        cur = cur + A376407_exp(cur);
    }
    return cur;
}
