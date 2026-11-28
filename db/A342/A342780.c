/*
 * A342780  Positions of words in A342753 in which 1st digit = last digit.
 * https://oeis.org/A342780
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that first digit of word w(k) in A342753
 *            equals its last digit (first digit = [3|k]; last digit = [3|m],
 *            m = end of chain k -> s'(k) or t'(k) until 0). Computed by
 *            search
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A342780_same(idx_t k)
{
    int first = (k % 3 == 0) ? 1 : 0;
    idx_t cur = k;
    for (;;) {
        idx_t x = cur - 1;
        idx_t tp = x / 3;
        idx_t sp = x - tp;
        idx_t child = (cur % 3 == 0) ? tp : sp;
        if (child == 0) break;
        cur = child;
    }
    int last = (cur % 3 == 0) ? 1 : 0;
    return first == last;
}

static idx_t A342780_cache_n = 0;
static idx_t A342780_cache_k = 0;

seq_t a(idx_t n)
{
    idx_t cnt, k;
    if (A342780_cache_n != 0 && A342780_cache_n <= n) {
        cnt = A342780_cache_n;
        k = A342780_cache_k;
    } else {
        cnt = 0;
        k = 0;
    }
    while (cnt < n) {
        ++k;
        if (A342780_same(k)) ++cnt;
    }
    A342780_cache_n = cnt;
    A342780_cache_k = k;
    return (seq_t)k;
}
