/*
 * A131012  a(n) = A121295(n) - A121265(n).
 * https://oeis.org/A131012
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A121295(n+10) - A121265(n+10), where (matching the OEIS
 *            data) A121295(N): start with x = N, then for k = N-1 down to 10
 *            replace x by its decimal digits read in base k; A121265(N):
 *            a(10) = 10, a(N) = a(N-1) read in base N. Offset 0 of this
 *            sequence corresponds to N = 10
 * Range:     i8 n <= 7, i16 n <= 11, i32 n <= 13, i64 n <= 15, i128 n <= 17,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static uint8_t *A131012_digits = NULL;
static size_t A131012_dcap = 0;

/* decimal digits of x (x >= 0) reinterpreted in base b */
static seq_t A131012_reread(seq_t x, idx_t b)
{
    size_t pos = 0;
    if (x == 0) return (seq_t)0;
    while (x > 0) {
        if (pos == A131012_dcap) {
            size_t nc = A131012_dcap ? A131012_dcap * 2 : 64;
            uint8_t *t = (uint8_t *)realloc(A131012_digits, nc);
            if (!t) exit(EXIT_FAILURE);
            A131012_digits = t;
            A131012_dcap = nc;
        }
        A131012_digits[pos++] = (uint8_t)(int)(x % 10);
        x = x / 10;
    }
    seq_t r = 0;
    for (size_t i = pos; i > 0; --i)
        r = r * (seq_t)b + (seq_t)(int)A131012_digits[i - 1];
    return r;
}

static seq_t *A131012_c65 = NULL;   /* A121265 cache, valid for indices 10..A131012_cnt-1 */
static idx_t A131012_cnt = 0;

static seq_t A131012_A121265(idx_t N)
{
    if (N < A131012_cnt) return A131012_c65[N];
    seq_t *t = mem_resize(seq_t, A131012_c65, (size_t)(N + 1));
    if (!t) exit(EXIT_FAILURE);
    A131012_c65 = t;
    idx_t start = A131012_cnt;
    if (start <= 10) {
        for (idx_t i = 0; i <= 10; ++i) A131012_c65[i] = 0;
        A131012_c65[10] = 10;
        start = 11;
    }
    for (idx_t cur = start; cur <= N; ++cur)
        A131012_c65[cur] = A131012_reread(A131012_c65[cur - 1], cur);
    A131012_cnt = N + 1;
    return A131012_c65[N];
}

static seq_t A131012_desc(idx_t N)
{
    seq_t x = (seq_t)N;
    for (idx_t k = N - 1; k >= 10; --k)
        x = A131012_reread(x, k);
    return x;
}

seq_t a(idx_t n)
{
    idx_t N = n + 10;
    return A131012_desc(N) - A131012_A121265(N);
}
