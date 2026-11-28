/*
 * A111363  a(n) = A108783(n) + 1.
 * https://oeis.org/A111363
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A108783(n) + 1, the 1-based position of the n-th 1 in
 *            A083952. A083952 (offset 0): b(0)=1, S_i = Sum_{k=1..i-1}
 *            b(k)*b(i-k), A083952(i) = 1 if S_i is odd, else 2, and b(i) =
 *            (A083952(i) - S_i)/2. Computed by scanning this recurrence and
 *            recording where the 1's occur
 * Range:     u8 n <= 45, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n) {
    static int64_t *b = NULL;
    static size_t bcap = 0;
    static uint64_t *ones = NULL;
    static size_t ocap = 0;
    static size_t nones = 0;
    static uint64_t next = 0; /* next index of A083952 to compute */

    while (nones < (size_t)n) {
        uint64_t i = next;
        if (i >= bcap) {
            size_t nc = bcap ? bcap * 2 : 1024;
            b = (int64_t *)realloc(b, nc * sizeof(int64_t));
            bcap = nc;
        }
        int ai;
        if (i == 0) {
            b[0] = 1;
            ai = 1;
        } else {
            uint64_t S = 0;
            uint64_t half = (i - 1) / 2; /* k from 1..half paired with i-k */
            for (uint64_t k = 1; k <= half; k++) {
                S += (uint64_t)b[k] * (uint64_t)b[i - k];
            }
            S *= 2;
            if ((i & 1) == 0) {
                S += (uint64_t)b[i / 2] * (uint64_t)b[i / 2];
            }
            ai = (S & 1) ? 1 : 2;
            int64_t diff = (int64_t)((uint64_t)ai - S);
            b[i] = diff >> 1;
        }
        if (ai == 1) {
            if (nones >= ocap) {
                size_t nc = ocap ? ocap * 2 : 256;
                ones = (uint64_t *)realloc(ones, nc * sizeof(uint64_t));
                ocap = nc;
            }
            ones[nones++] = i;
        }
        next++;
    }
    return (seq_t)(ones[(size_t)n - 1] + 1);
}
