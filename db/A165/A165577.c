/*
 * A165577  Partial sums of A011626.
 * https://oeis.org/A165577
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} LegendreSymbol(k,227); the sum over each
 *            period of 227 is 0, so a(n) = a(n mod 227)
 * Range:     i8 n <= 59701, i16 n <= 59701, i32 n <= 59701, i64 n <= 59701,
 *            i128 n <= 59701, big any n
 * Validated: full, pass, 59702 terms through n = 59701 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A165577_pow227(uint64_t a)
{
    const uint64_t mod = 227ULL;
    uint64_t result = 1ULL;
    uint64_t base = a % mod;
    uint64_t exp = 113ULL;
    while (exp != 0ULL) {
        if (exp & 1ULL) result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1ULL;
    }
    return result;
}

static int A165577_leg(uint64_t k)
{
    if (k % 227ULL == 0ULL) return 0;
    return A165577_pow227(k) == 1ULL ? 1 : -1;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)(n % 227ULL);
    int s = 0;
    for (uint64_t k = 1; k <= m; k++) s += A165577_leg(k);
    return (seq_t)s;
}
