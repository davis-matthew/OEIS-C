/*
 * A317854  Let b(1) = b(2) = 1; for n >= 3, b(n) = n - b(t(n)) - b(n-t(n))
 *          where t = A287422. a(n) = 2*b(n) - n.
 * https://oeis.org/A317854
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, look, hear
 * Formula:   b(1)=b(2)=1; b(n) = n - b(t(n)) - b(n-t(n)) for n>=3, t =
 *            A287422 (t(1)=t(2)=1, t(n) = n - t(t(n-1)) - t(n-t(n-1))); a(n)
 *            = 2*b(n) - n
 * Range:     i8 n <= 2528, i16 n <= 32768, i32 n <= 32768, i64 n <= 32768,
 *            i128 n <= 32768, big any n
 * Validated: full, pass, 32768 terms through n = 32768 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static uint64_t *A317854_t = NULL;
static seq_t *A317854_b = NULL;
static idx_t A317854_len = 0;
static idx_t A317854_cap = 0;

static void A317854_ensure(idx_t n)
{
    if (n < 2) n = 2;
    if (n <= A317854_len) return;
    if (n > A317854_cap) {
        idx_t new_cap = (n < 1024) ? 1024 : n + n / 2;
        uint64_t *nt = (uint64_t *)malloc((size_t)(new_cap + 1) * sizeof(uint64_t));
        if (!nt) abort();
        seq_t *nb = mem_new(seq_t, (size_t)(new_cap + 1));
        if (!nb) abort();
        for (idx_t i = 0; i <= A317854_len; i++) {
            nt[i] = A317854_t ? A317854_t[i] : 0;
            nb[i] = A317854_b ? A317854_b[i] : (seq_t)0;
        }
        free(A317854_t);
        mem_free(A317854_b);
        A317854_t = nt;
        A317854_b = nb;
        A317854_cap = new_cap;
    }
    if (A317854_len == 0) {
        A317854_t[1] = 1;
        A317854_t[2] = 1;
        A317854_b[1] = (seq_t)1;
        A317854_b[2] = (seq_t)1;
        A317854_len = 2;
    }
    for (idx_t i = A317854_len + 1; i <= n; i++) {
        uint64_t p = A317854_t[i - 1];
        uint64_t ti = (uint64_t)i - A317854_t[p] - A317854_t[i - p];
        A317854_t[i] = ti;
        A317854_b[i] = (seq_t)i - A317854_b[ti] - A317854_b[i - ti];
    }
    A317854_len = n;
}

seq_t a(idx_t n)
{
    A317854_ensure(n);
    seq_t b = A317854_b[n];
    return b + b - (seq_t)n;
}
