/*
 * A193926  First differences of A062039.
 * https://oeis.org/A193926
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A062039(n+1) - A062039(n); A062039: b(0)=1; b(n+1) =
 *            b(n)-n if b(n)>n, else b(n)+b(b(n))
 * Range:     i8 n <= 127, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A062039_c = NULL;
static idx_t A062039_len = 0;
static idx_t A062039_cap = 0;

static void A062039_fill(idx_t need)
{
    if (need >= A062039_cap) {
        idx_t nc = A062039_cap > 0 ? A062039_cap : 16;
        while (nc <= need) nc <<= 1;
        seq_t *t = mem_resize(seq_t, A062039_c, nc);
        if (!t) exit(EXIT_FAILURE);
        A062039_c = t;
        A062039_cap = nc;
    }
    if (A062039_len == 0) {
        A062039_c[0] = (seq_t)1;
        A062039_len = 1;
    }
    for (idx_t i = A062039_len; i <= need; ++i) {
        seq_t prev = A062039_c[i - 1];
        seq_t cur;
        if (prev > (seq_t)(i - 1)) {
            cur = prev - (seq_t)(i - 1);
        } else {
            idx_t inner = (idx_t)(long long)prev;
            cur = prev + A062039_c[inner];
        }
        A062039_c[i] = cur;
    }
    if (need + 1 > A062039_len) A062039_len = need + 1;
}

seq_t a(idx_t n)
{
    if (n + 1 >= A062039_len) A062039_fill(n + 1);
    return A062039_c[n + 1] - A062039_c[n];
}
