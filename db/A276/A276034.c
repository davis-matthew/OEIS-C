/*
 * A276034  a(n) is the number of decompositions of 2n into an unordered sum
 *          of two primes in A274987.
 * https://oeis.org/A276034
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, base, look
 * Formula:   a(n) = number of pairs p<=q with p+q=2n, both in A274987 (primes
 *            p with 2*3^floor(log_3(2p-1)) - p prime); direct search
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A276034_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if (x % 2 == 0 || x % 3 == 0) return false;
    for (uint64_t d = 5; d * d <= x; d += 6)
        if (x % d == 0 || x % (d + 2) == 0) return false;
    return true;
}

static bool A276034_inset(uint64_t p)
{
    if (!A276034_isp(p)) return false;
    uint64_t m = p * 2 - 1;
    uint64_t p3 = 1;
    while (p3 <= m / 3) p3 *= 3;
    return A276034_isp(p3 * 2 - p);
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n * 2;
    uint64_t cnt = 0;
    for (uint64_t p = 2; p <= (uint64_t)n; p++) {
        if (A276034_inset(p) && A276034_inset(N - p)) cnt++;
    }
    return (seq_t)cnt;
}
