/*
 * A359377  a(n) = 1 if 3*n is squarefree, otherwise 0.
 * https://oeis.org/A359377
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   a(n) = 1 if 3*n is squarefree, 0 otherwise
 * Range:     u8 n <= 86, u16 n <= 21845, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-20)
 * Helpers:   is_squarefree
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_squarefree.h"

seq_t a(idx_t n)
{
    /* 3*n fits into seq_t but n is idx_t; cast n to seq_t first */
    seq_t m = (seq_t)n * 3;
    return is_squarefree(m) ? (seq_t)1 : (seq_t)0;
}
