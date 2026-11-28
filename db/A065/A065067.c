/*
 * A065067  First differences of A065027.
 * https://oeis.org/A065067
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A065027(n+1) - A065027(n), where A065027(n) is the
 *            smallest k > 0 with n^k < k! (found by search)
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <math.h>
#include <stdint.h>

static uint64_t A065027_a(idx_t n)
{
    if (n == 0) return 1;
    long double ln_n = logl((long double)n);
    long double log_fact = 0.0L;
    for (uint64_t k = 1; ; ++k) {
        log_fact += logl((long double)k);
        if ((long double)k * ln_n < log_fact - 1e-12L)
            return k;
    }
}

seq_t a(idx_t n)
{
    uint64_t hi = A065027_a(n + 1);
    uint64_t lo = A065027_a(n);
    return (seq_t)(hi - lo);
}
