/*
 * A362990  Row sums of A363154.
 * https://oeis.org/A362990
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A363154(n,k), where A363154(n,k) = E(n,k) *
 *            (lcm(1..n+1)/(n+1)) / binomial(n,k), E = A173018 (E(0,0)=1,
 *            E(r,r)=0, E(r,k)=(k+1)E(r-1,k)+(r-k)E(r-1,k-1))
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 11, u64 n <= 18, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A362990_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    idx_t r = n;
    seq_t *row = mem_new(seq_t, (size_t)r + 2);
    row[0] = (seq_t)1;
    for (idx_t i = 1; i <= r; ++i) {
        for (idx_t j = i; j >= 1; --j) {
            if (j == i)
                row[j] = (seq_t)0;
            else
                row[j] = (seq_t)(j + 1) * row[j] + (seq_t)(i - j) * row[j - 1];
        }
    }

    seq_t l = (seq_t)1;
    for (idx_t i = 2; i <= r + 1; ++i) {
        seq_t g = A362990_gcd(l, (seq_t)i);
        l = l / g * (seq_t)i;
    }
    l = l / (seq_t)(r + 1);

    seq_t sum = (seq_t)0;
    seq_t c = (seq_t)1; /* binomial(r,k) */
    for (idx_t k = 0; k <= r; ++k) {
        if (k > 0)
            c = c * (seq_t)(r - k + 1) / (seq_t)k;
        if (row[k] != 0)
            sum += row[k] * (l / c);
    }
    mem_free(row);
    return sum;
}
