/*
 * A162943  a(n) = 2^(1-A002321(n)).
 * https://oeis.org/A162943
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2^(1-M(n)), where M(n) = Sum_{k=1..n} mu(k) (Mertens's
 *            function A002321)
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 77 (2026-11-21)
 * Helpers:   mobius_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mobius_u64.h"

seq_t a(idx_t n) {
    long long m = 0;
    for (idx_t k = 1; k <= n; k++) {
        m += (long long)mobius_u64((uint64_t)k);
    }
    long long e = 1 - m;
    seq_t result = 1;
    for (long long i = 0; i < e; i++) {
        result *= 2;
    }
    return result;
}
