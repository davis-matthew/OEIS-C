/*
 * A191184  Integers in (A191130)/3; contains A191130 as a proper subsequence.
 * https://oeis.org/A191184
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   terms x of A191130 (a(1)=1; x in a => 3x and 4x+2 in a) with 3 |
 *            x, divided by 3, in increasing order
 * Range:     u8 n <= 15, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    /* A191130 terms generated so far */
    static seq_t *A = NULL;
    static size_t A_cap = 0, A_size = 0;
    /* results: multiples of 3 in A191130, divided by 3 */
    static seq_t *R = NULL;
    static size_t R_cap = 0, R_size = 0;
    static size_t p3 = 0, p4 = 0;

    if (n == 0) return (seq_t)0;

    while (R_size < (size_t)n) {
        if (A_size == 0) {
            A_cap = 16;
            A = mem_new(seq_t, A_cap);
            R_cap = 16;
            R = mem_new(seq_t, R_cap);
            if (!A || !R) return (seq_t)0;
            A[0] = (seq_t)1;
            A_size = 1;
            continue;
        }
        if (A_size == A_cap) {
            seq_t *t = mem_resize(seq_t, A, A_cap << 1);
            if (!t) return (seq_t)0;
            A = t;
            A_cap <<= 1;
        }
        seq_t c3 = (seq_t)3 * A[p3];
        seq_t c4 = (seq_t)4 * A[p4] + (seq_t)2;
        seq_t next;
        if (c3 < c4) { next = c3; p3++; }
        else if (c4 < c3) { next = c4; p4++; }
        else { next = c3; p3++; p4++; }
        A[A_size++] = next;

        if (next % 3 == 0) {
            if (R_size == R_cap) {
                seq_t *t = mem_resize(seq_t, R, R_cap << 1);
                if (!t) return (seq_t)0;
                R = t;
                R_cap <<= 1;
            }
            R[R_size++] = next / 3;
        }
    }
    return R[(size_t)n - 1];
}
