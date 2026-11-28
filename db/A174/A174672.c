/*
 * A174672  Sequence A154693 adjusted to leading
 *          one:t(n,m)=A154693(n,m)-A154693(n,0)+1.
 * https://oeis.org/A174672
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, uned
 * Formula:   t(n,m) = A154693(n,m) - A154693(n,0) + 1, where A154693(n,m) =
 *            (2^(n-m)+2^m)*A008292(n+1,m+1) and A154693(n,0) = 2^n+1; a(n) is
 *            t read by rows
 * Range:     u8 n <= 11, u16 n <= 29, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 47 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t r = 0;
    size_t pos = 0;
    while (pos + r + 1 <= (size_t)n) {
        pos += r + 1;
        ++r;
    }
    size_t k = (size_t)n - pos;

    seq_t *row = mem_new(seq_t, r + 2);
    row[0] = 1;
    for (size_t i = 1; i <= r; ++i) {
        for (size_t j = i + 1; j-- > 0; ) {
            seq_t t1 = (j <= i - 1) ? (seq_t)(j + 1) * row[j] : (seq_t)0;
            seq_t t2 = (j > 0) ? (seq_t)(i + 1 - j) * row[j - 1] : (seq_t)0;
            row[j] = t1 + t2;
        }
    }
    seq_t e = row[k];
    mem_free(row);

    seq_t p1 = (seq_t)1;
    p1 = p1 << (r - k);
    seq_t p2 = (seq_t)1;
    p2 = p2 << k;
    seq_t pr = (seq_t)1;
    pr = pr << r;
    /* value - (2^r + 1) + 1 = value - 2^r */
    return (p1 + p2) * e - pr;
}
