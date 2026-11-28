/*
 * A174998  a(n) = A116909(n) - 2.
 * https://oeis.org/A174998
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A116909(n) - 2, where A116909 starts with the seed
 *            2322322323222323223223 and then appends the curling number of
 *            the whole sequence (computed by direct simulation)
 * Range:     i8 n <= 500, i16 n <= 500, i32 n <= 500, i64 n <= 500,
 *            i128 n <= 500, big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A174998_seq = NULL;
static size_t A174998_len = 0;
static size_t A174998_cap = 0;

static void A174998_ensure(size_t need)
{
    if (need <= A174998_cap)
        return;
    size_t nc = A174998_cap ? A174998_cap * 2 : 64;
    while (nc < need)
        nc *= 2;
    A174998_seq = mem_resize(seq_t, A174998_seq, nc);
    A174998_cap = nc;
}

static size_t A174998_curling(size_t len)
{
    size_t best = 1;
    for (size_t d = 1; d <= len; ++d) {
        size_t pos = len;
        size_t k = 0;
        while (pos >= 2 * d) {
            size_t i1 = pos - 2 * d;
            size_t i2 = pos - d;
            bool same = true;
            for (size_t j = 0; j < d; ++j) {
                if (A174998_seq[i1 + j] != A174998_seq[i2 + j]) {
                    same = false;
                    break;
                }
            }
            if (!same) break;
            ++k;
            pos -= d;
        }
        if (k + 1 > best)
            best = k + 1;
    }
    return best;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    if (A174998_seq == NULL) {
        static const int seed[] = {
            2,3,2,2,3,2,2,3,2,3,2,2,2,3,2,3,2,2,3,2,2,3,2
        };
        size_t sl = sizeof(seed) / sizeof(seed[0]);
        A174998_ensure(sl);
        for (size_t i = 0; i < sl; ++i)
            A174998_seq[i] = (seq_t)seed[i];
        A174998_len = sl;
    }
    while (A174998_len < (size_t)n) {
        size_t c = A174998_curling(A174998_len);
        A174998_ensure(A174998_len + 1);
        A174998_seq[A174998_len] = (seq_t)(long long)c;
        ++A174998_len;
    }
    return A174998_seq[(size_t)n - 1] - 2;
}
