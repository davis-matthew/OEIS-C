/*
 * A325542  Difference sequence of A325540.
 * https://oeis.org/A325542
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A325540(n+1) - A325540(n); A325540 is built by a sieve
 *            (greedy A325539, complement = numbers 2x+1 or 3x+2 for x in
 *            A325539)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static size_t *A325540_list = NULL;
static size_t A325540_cnt = 0;

static void A325540_build(size_t L)
{
    unsigned char *mark = (unsigned char *)calloc(L + 1, 1);
    if (!mark) abort();
    size_t cnt = 0;
    for (size_t x = 1; x <= L; ++x) {
        if (!mark[x]) {
            size_t f1 = 2 * x + 1, f2 = 3 * x + 2;
            if (f1 <= L) mark[f1] = 1;
            if (f2 <= L) mark[f2] = 1;
        } else {
            ++cnt;
        }
    }
    size_t *lst = (size_t *)malloc((cnt + 1) * sizeof(size_t));
    if (!lst) abort();
    size_t k = 0;
    for (size_t x = 1; x <= L; ++x)
        if (mark[x]) lst[k++] = x;
    free(mark);
    free(A325540_list);
    A325540_list = lst;
    A325540_cnt = cnt;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t need = (size_t)n + 1;
    size_t L = 1024;
    if (A325540_cnt < need) {
        while (1) {
            A325540_build(L);
            if (A325540_cnt >= need) break;
            L *= 2;
        }
    }
    return (seq_t)(A325540_list[n] - A325540_list[n - 1]);
}
