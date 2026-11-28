/*
 * A173489  Partial sums of A000140.
 * https://oeis.org/A173489
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{i=1..n} A000140(i), where A000140(i) = coefficient
 *            of x^floor(i*(i-1)/4) in Product_{k=1..i} (1+x+...+x^(k-1))
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 14, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A173489_cache = 0;
static idx_t A173489_cached_n = 0;

static void A173489_build(idx_t N)
{
    idx_t M = N * (N - 1) / 4;
    idx_t i, k;
    seq_t *c = mem_new(seq_t, (size_t)(M + 1));
    seq_t *res = mem_new(seq_t, (size_t)(N + 1));
    seq_t run = 0;
    for (i = 0; i <= M; i++) c[i] = 0;
    for (i = 0; i <= N; i++) res[i] = 0;
    c[0] = 1;
    run = 1;
    res[1] = run;
    for (k = 2; k <= N; k++) {
        idx_t deg = k * (k - 1) / 2;
        idx_t top = deg < M ? deg : M;
        idx_t mid = k * (k - 1) / 4;
        for (i = 1; i <= top; i++) c[i] += c[i - 1];
        for (i = top; i >= k; i--) c[i] -= c[i - k];
        run += c[mid];
        res[k] = run;
    }
    mem_free(c);
    if (A173489_cache != 0) mem_free(A173489_cache);
    A173489_cache = res;
    A173489_cached_n = N;
}

seq_t a(idx_t n)
{
    if (n < 1) return 1;
    if (A173489_cache == 0 || n > A173489_cached_n) A173489_build(n);
    return A173489_cache[n];
}
