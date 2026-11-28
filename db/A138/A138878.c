/*
 * A138878  First differences of A049384.
 * https://oeis.org/A138878
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A049384(n) - A049384(n-1), where A049384(0) = 1,
 *            A049384(k+1) = (k+1)^A049384(k)
 * Range:     u8 n <= 3, u16 n <= 3, u32 n <= 4, u64 n <= 4, u128 n <= 4,
 *            big any n
 * Validated: partial, pass, 4 terms through n = 4 (2026-11-21)
 * Helpers:   ipow
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/ipow.h"

static seq_t A049384_a(idx_t n)
{
    seq_t val = 1;
    for (idx_t k = 1; k <= n; ++k) {
        val = ipow((seq_t)k, val);
    }
    return val;
}

seq_t a(idx_t n)
{
    return A049384_a(n) - A049384_a(n - 1);
}
