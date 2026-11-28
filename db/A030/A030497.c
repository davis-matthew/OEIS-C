/*
 * A030497  Position of n-th 1 in A030496.
 * https://oeis.org/A030497
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   block k (k = 1, 2, ...) holds the k! ones of the permutations of
 *            1..k in antilexicographic order, so the n-th 1 is the j-th
 *            permutation of a block of size k. Then a(n) = sum_{i<k} i*i! +
 *            (j-1)*k + (position of 1 in that permutation)
 * Range:     u8 n <= 58, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t f = 1;
    seq_t start = 0;
    int k = 1;
    while (N > f) {
        N -= f;
        start += (seq_t)k * f;
        k++;
        f *= (seq_t)k;
    }
    seq_t *fa = mem_new(seq_t, k + 1);
    fa[0] = 1;
    for (int i = 1; i <= k; i++) fa[i] = fa[i - 1] * (seq_t)i;
    seq_t r = fa[k] - N;
    int pos = k;
    for (int i = 0; i < k; i++) {
        seq_t d = r / fa[k - 1 - i];
        if (d == 0) { pos = i + 1; break; }
        r -= d * fa[k - 1 - i];
    }
    mem_free(fa);
    return start + (N - 1) * (seq_t)k + (seq_t)pos;
}
