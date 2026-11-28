/*
 * A152973  Records in A152968.
 * https://oeis.org/A152973
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record (strict new maximum) of A152968, where
 *            A152968(m) = Sum_{k=0..2^i-j-1}
 *            2^(wt(j+k)-k)*binomial(wt(j+k),k), m = 2^i + j, 0<=j<2^i;
 *            computed by scanning m = 1,2,3,... and recording each new
 *            maximum
 * Range:     u8 n <= 20, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/binomial.h"

static seq_t A152973_A152968(idx_t n)
{
    int i = 63 - __builtin_clzll((unsigned long long)n);
    idx_t base = (idx_t)1 << i;
    idx_t j = n - base;
    idx_t limit = base - j;
    seq_t sum = 0;
    for (idx_t k = 0; k < limit; ++k) {
        int w = __builtin_popcountll((unsigned long long)(j + k));
        if (k > (idx_t)w) {
            if (k > 64) break;
            continue;
        }
        seq_t bin = binomial((idx_t)w, k);
        seq_t p = (seq_t)1;
        for (int e = 0; e < w - (int)k; ++e) p *= 2;
        sum += bin * p;
    }
    return sum;
}

#define A152973_MAXREC 256
static seq_t A152973_rec[A152973_MAXREC];
static idx_t A152973_cnt = 0;
static idx_t A152973_next = 1;
static seq_t A152973_best = 0;
static bool A152973_started = false;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (n > A152973_MAXREC) n = A152973_MAXREC;
    while (A152973_cnt < n) {
        seq_t v = A152973_A152968(A152973_next);
        if (!A152973_started || v > A152973_best) {
            A152973_started = true;
            A152973_best = v;
            A152973_rec[A152973_cnt++] = v;
        }
        ++A152973_next;
    }
    return A152973_rec[n - 1];
}
