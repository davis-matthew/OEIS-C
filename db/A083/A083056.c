/*
 * A083056  a(n) = 3*A083055(n)-n.
 * https://oeis.org/A083056
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = 3*A083055(n) - n, where A083055(n) = #{k<=n :
 *            floor(k*sqrt(3)) mod 3 = 1}
 * Range:     i8 n <= 7, i16 n <= 104, i32 n <= 105, i64 n <= 105,
 *            i128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/isqrt_seq.h"

static seq_t A083054_a(idx_t n)
{
    if (n == 0) return 0;
    seq_t N = (seq_t)n;
    seq_t prod = N * N;
    prod = prod * ((seq_t)3);
    seq_t sq = isqrt_seq(prod);
    return sq % ((seq_t)3);
}

static seq_t A083055_a(idx_t n)
{
    seq_t count = 0;
    for (idx_t k = 1; k <= n; k++) {
        if (A083054_a(k) == (seq_t)1) count++;
    }
    return count;
}

seq_t a(idx_t n)
{
    return (seq_t)3 * A083055_a(n) - (seq_t)n;
}
