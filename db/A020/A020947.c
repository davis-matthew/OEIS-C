/*
 * A020947  Least k such that A(k) = n, where A( ) is sequence A020943.
 * https://oeis.org/A020947
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that A020943(k) = n, found by search;
 *            A020943(1)=0, A020943(2)=1, A020943(2m)=A020943(m)+A020943(m-1),
 *            A020943(2m+1)=|A020943(2m)-A020943(2m-1)|
 * Range:     u8 n <= 17, u16 n <= 46, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static void A020943_fill(seq_t *c, idx_t L)
{
    for (idx_t i = 1; i <= L; ++i) {
        if (i == 1) c[i] = (seq_t)0;
        else if (i == 2) c[i] = (seq_t)1;
        else if ((i & 1) == 0) {
            idx_t k = i >> 1;
            c[i] = c[k] + c[k - 1];
        } else {
            seq_t e = c[i - 1], p = c[i - 2];
            c[i] = (e > p) ? (e - p) : (p - e);
        }
    }
}

seq_t a(idx_t n)
{
    idx_t L = 1024;
    idx_t start = 1;
    const idx_t MAXL = (idx_t)1 << 26;
    seq_t target = (seq_t)n;
    while (L <= MAXL) {
        seq_t *c = mem_new(seq_t, L + 1);
        if (!c) exit(1);
        A020943_fill(c, L);
        for (idx_t i = start; i <= L; ++i) {
            if (c[i] == target) {
                mem_free(c);
                return (seq_t)i;
            }
        }
        mem_free(c);
        start = L + 1;
        L <<= 1;
    }
    return (seq_t)0;
}
