/*
 * A166866  Interleave the fractals A158405, A002260.
 * https://oeis.org/A166866
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   rows of lengths 1,1,2,2,3,3,... (A008619); row 2m is
 *            1,3,5,...,2m+1 (A158405 row), row 2m+1 is 1,2,...,m+1 (A002260
 *            row). Row 2m starts at index m*(m+1)
 * Range:     u8 n <= 89, u16 n <= 89, u32 n <= 89, u64 n <= 89, u128 n <= 89,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 89 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u64.h"

seq_t a(idx_t n) {
    uint64_t nn = (uint64_t)n;
    uint64_t m = isqrt_u64(nn);
    while (m > 0 && m * (m + 1) > nn) m--;
    uint64_t off = nn - m * (m + 1);
    if (off < m + 1) {
        return (seq_t)2 * (seq_t)off + (seq_t)1;
    }
    off -= m + 1;
    return (seq_t)off + (seq_t)1;
}
