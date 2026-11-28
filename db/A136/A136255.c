/*
 * A136255  Triangle T(n,k) read by rows: T(n,k) = (k+1) * A137276(n,k+1).
 * https://oeis.org/A136255
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = (k+1)*A137276(n,k+1), k=0..n-1, where A137276(n,j) = 0
 *            if n-j odd, else
 *            2*(-1)^((n-j)/2)*(2j-n)/(n+j)*binomial((n+j)/2,(n-j)/2); rows
 *            n>=1 read by rows
 * Range:     i8 n <= 66, i16 n <= 66, i32 n <= 66, i64 n <= 66, i128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    idx_t i = n - 1;
    idx_t r = 1;
    while ((r * (r + 1)) / 2 <= i) {
        ++r;
    }
    idx_t k = i - (r * (r - 1)) / 2;   /* 0..r-1 */
    idx_t c = k + 1;
    idx_t diff = r - c;
    if (diff & 1) {
        return (seq_t)0;
    }
    idx_t d = diff / 2;
    idx_t m = (r + c) / 2;
    seq_t bin = binomial(m, d);
    seq_t f = (seq_t)2 * (seq_t)c - (seq_t)r;
    seq_t val = (seq_t)2 * bin * f / (seq_t)(r + c);
    if (d & 1) {
        val = -val;
    }
    return val * (seq_t)c;
}
