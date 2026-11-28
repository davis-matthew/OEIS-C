/*
 * A191165  Integers in (2+A191120)/4; contains A191120 as a proper
 *          subsequence.
 * https://oeis.org/A191165
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   A = A191120 is the increasing sequence with 1 in A and, if x is
 *            in A, then 3x-1 and 4x-2 in A; a(n) = (x+2)/4 for the n-th x in
 *            A with x == 2 (mod 4). Computed by a sorted two-pointer merge
 * Range:     u8 n <= 15, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t cap = 256, len = 1, i3 = 0, i4 = 0;
    idx_t found = 0;
    seq_t result = 0;
    seq_t *A = mem_new(seq_t, cap);
    A[0] = 1;
    while (found < n) {
        seq_t c3 = A[i3] * 3 - 1;
        seq_t c4 = A[i4] * 4 - 2;
        seq_t nxt = (c3 < c4) ? c3 : c4;
        if (c3 == nxt) i3++;
        if (c4 == nxt) i4++;
        if (len == cap) {
            cap *= 2;
            A = mem_resize(seq_t, A, cap);
        }
        A[len++] = nxt;
        if (nxt % 4 == 2) {
            found++;
            if (found == n) result = (nxt + 2) / 4;
        }
    }
    mem_free(A);
    return result;
}
