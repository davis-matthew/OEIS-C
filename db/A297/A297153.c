/*
 * A297153  Reversing binary representation of A083254(n), 2*phi(n) - n.
 * https://oeis.org/A297153
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A065621(A083254(n)) if A083254(n) > 0, else
 *            A048724(-A083254(n)), where A083254(n) = 2*phi(n) - n
 * Range:     u8 n <= 130, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/totient.h"

static seq_t A297153_a(idx_t n)
{
    seq_t nn = (seq_t)n;
    seq_t two_phi = totient(n) * 2;
    if (two_phi >= nn) {
        seq_t d = two_phi - nn;
        if (d == 0) return 0;
        /* A065621: d XOR ((d - lowbit(d)) << 1); d - lowbit(d) = d & (d-1) */
        return d ^ ((d & (d - 1)) << 1);
    } else {
        seq_t m = nn - two_phi;
        /* A048724: m XOR (m << 1) */
        return m ^ (m << 1);
    }
}

seq_t a(idx_t n)
{
    return A297153_a(n);
}
