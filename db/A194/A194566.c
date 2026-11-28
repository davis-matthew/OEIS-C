/*
 * A194566  Centered cube numbers: (n+1)^100+n^100.
 * https://oeis.org/A194566
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (n+1)^100 + n^100
 * Range:     u8 n <= 0, u16 n <= 0, u32 n <= 0, u64 n <= 0, u128 n <= 1,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-20)
 * Helpers:   ipow
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/ipow.h"

seq_t a(idx_t n)
{
    /* Convert index to seq_t type for accurate arithmetic */
    seq_t sn  = (seq_t)n;
    seq_t pow_n  = ipow(sn,          (seq_t)100);  // n^100
    seq_t sn1  = sn + 1;
    seq_t pow_n1 = ipow(sn1,          (seq_t)100);  // (n+1)^100
    return pow_n + pow_n1;
}
