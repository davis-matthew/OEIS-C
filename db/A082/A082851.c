/*
 * A082851  Partial sums of A082850.
 * https://oeis.org/A082851
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{k=1..n} A082850(k), where S(m) = {S(m-1), S(m-1), m}
 *            has length 2^m-1 and sum T(m) = 2^(m+1)-m-2; a(n) is computed by
 *            peeling off the largest full block S(m) with 2^m-1 <= n and
 *            repeating on the remainder
 * Range:     u8 n <= 133, u16 n <= 16383, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16383 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t res = 0;
    while (n > 0) {
        idx_t u = n + 1;
        unsigned m = 0;
        while (m < 63 && (u >> (m + 1)) != 0) m++;
        idx_t len = (((idx_t)1) << m) - 1;
        res += (((seq_t)1) << (m + 1)) - (seq_t)m - 2;
        n -= len;
    }
    return res;
}
