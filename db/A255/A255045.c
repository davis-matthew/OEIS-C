/*
 * A255045  a(n) = (1 + A160552(n))/2.
 * https://oeis.org/A255045
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = (1 + A151548(m))/2 = A255046(m), where m = n -
 *            2^floor(log2 n) (triangle rows are the first 2^(r-1) terms of
 *            A255046). A151548(0)=1, A151548(1)=3, A151548(2^k-1)=2^(k+1)-1
 *            (k>=2), A151548(2^k)=5 (k>=1), otherwise A151548(2^i+j) =
 *            2*A151548(j) + A151548(j+1)
 * Range:     u8 n <= 103, u16 n <= 103, u32 n <= 103, u64 n <= 103,
 *            u128 n <= 103, big any n
 * Validated: partial, pass, 103 terms through n = 103 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t p = 1;
    while (p <= n / 2) p <<= 1;      /* highest power of two <= n */
    idx_t m = n - p;

    size_t len = (size_t)m + 2;
    seq_t *B = mem_new(seq_t, len);
    for (size_t i = 0; i < len; ++i) {
        if (i == 0) {
            B[i] = (seq_t)1;
        } else if (i == 1) {
            B[i] = (seq_t)3;
        } else if (((i + 1) & i) == 0) {
            unsigned k = 0;
            size_t t = i + 1;
            while (t > 1) { t >>= 1; ++k; }
            B[i] = ((seq_t)1 << (k + 1)) - 1;
        } else if ((i & (i - 1)) == 0) {
            B[i] = (seq_t)5;
        } else {
            size_t q = i;
            while (q & (q - 1)) q &= q - 1;
            size_t j = i - q;
            B[i] = (seq_t)2 * B[j] + B[j + 1];
        }
    }
    seq_t r = ((seq_t)1 + B[(size_t)m]) / 2;
    mem_free(B);
    return r;
}
