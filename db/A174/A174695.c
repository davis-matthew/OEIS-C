/*
 * A174695  Partial sums of A173950.
 * https://oeis.org/A174695
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=1..n} A173950(k), where A173950(k) = 1 if prime(k)
 *            == 5 (mod 6), -1 if prime(k) == 1 (mod 6), else 0; computed with
 *            a sieve and prefix sums
 * Range:     i8 n <= 10000, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static int32_t *A174695_pre = NULL;
static uint64_t A174695_cnt = 0;

static void A174695_build(uint64_t n)
{
    uint64_t limit = 200;
    double ln = 1.0, x = (double)n + 3.0;
    /* rough upper bound for the n-th prime */
    {
        double l = 0; double y = x;
        while (y > 2.718281828) { y /= 2.718281828; l += 1.0; }
        ln = l + 1.0;
        double ll = 0; y = ln;
        while (y > 2.718281828) { y /= 2.718281828; ll += 1.0; }
        limit = (uint64_t)(x * (ln + ll + 1.0)) + 100;
    }
    for (;;) {
        char *comp = (char *)calloc(limit + 1, 1);
        int32_t *pre = (int32_t *)malloc(sizeof(int32_t) * (size_t)(limit / 2 + 10));
        if (!comp || !pre) { free(comp); free(pre); return; }
        uint64_t cnt = 0;
        int32_t s = 0;
        for (uint64_t i = 2; i <= limit; i++) {
            if (!comp[i]) {
                if (i * i <= limit)
                    for (uint64_t j = i * i; j <= limit; j += i) comp[j] = 1;
                uint64_t r = i % 6;
                if (r == 5) s++;
                else if (r == 1) s--;
                pre[cnt++] = s;
            }
        }
        free(comp);
        if (cnt >= n) {
            free(A174695_pre);
            A174695_pre = pre;
            A174695_cnt = cnt;
            return;
        }
        free(pre);
        limit *= 2;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (n > A174695_cnt) A174695_build((uint64_t)n);
    return (seq_t)A174695_pre[n - 1];
}
