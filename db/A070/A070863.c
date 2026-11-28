/*
 * A070863  Sum of numbers in n-th row of A070861.
 * https://oeis.org/A070863
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k in row n of A070861} k, where row n is the sorted
 *            set of distinct products of subsets of {1..n}; built row by row
 *            with a sorted merge
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 20, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *row = mem_new(seq_t, 1);
    size_t sz = 1;
    row[0] = (seq_t)1;
    for (idx_t r = 1; r <= n; r++) {
        seq_t f = (seq_t)r;
        seq_t *next = mem_new(seq_t, 2 * sz);
        size_t i = 0, j = 0, k = 0;
        while (i < sz || j < sz) {
            seq_t v;
            if (j >= sz) {
                v = row[i++];
            } else if (i >= sz) {
                v = row[j] * f;
                j++;
            } else {
                seq_t x = row[i];
                seq_t y = row[j] * f;
                if (x <= y) { v = x; i++; }
                else { v = y; j++; }
            }
            if (k == 0 || !(next[k - 1] == v)) {
                next[k++] = v;
            }
        }
        mem_free(row);
        row = next;
        sz = k;
    }
    seq_t sum = (seq_t)0;
    for (size_t i = 0; i < sz; i++) sum += row[i];
    mem_free(row);
    return sum;
}
