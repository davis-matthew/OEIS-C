/*
 * A030498  Position of n-th 2 in A030496.
 * https://oeis.org/A030498
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m! + j*m + p, where the n-th 2 of A030496 is in block m
 *            (permutations of 1..m, m!-1 terms precede it), the (j+1)-th 2 of
 *            that block (0-based j, m! twos per block, m>=2), and p is the
 *            0-based position of 2 in the antilexicographic j-th permutation
 * Range:     u8 n <= 58, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t rem = (seq_t)n - 1;
    int m = 2;
    seq_t fact = 2;
    while (rem >= fact) {
        rem -= fact;
        m++;
        fact *= (seq_t)m;
    }
    seq_t j = rem;

    seq_t *f = mem_new(seq_t, m + 1);
    f[0] = 1;
    for (int i = 1; i <= m; ++i) f[i] = f[i - 1] * (seq_t)i;

    seq_t r = fact - 1 - j;   /* lexicographic rank */
    int digits[200];
    for (int i = 0; i < m; ++i) digits[i] = i + 1;

    int p = 0;
    for (int i = 0; i < m; ++i) {
        seq_t bs = f[m - 1 - i];
        int index = (int)(r / bs);
        r = r % bs;
        int val = digits[index];
        if (val == 2) { p = i; break; }
        for (int k = index; k + 1 < m - i; ++k) digits[k] = digits[k + 1];
    }

    seq_t res = fact + j * (seq_t)m + (seq_t)p;
    mem_free(f);
    return res;
}
