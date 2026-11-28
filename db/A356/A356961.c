/*
 * A356961  Integers k such that A014841(k) = A014841(k+1).
 * https://oeis.org/A356961
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k >= 3 with A014841(k) = A014841(k+1); found by an
 *            incremental search, with A014841 evaluated in O(sqrt k) using
 *            blocks of constant floor(k/b) for b > sqrt(k)
 * Range:     u8 n <= 4, u16 n <= 18, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 40 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

static uint64_t A356961_isqrt(uint64_t n)
{
    uint64_t r = (uint64_t)sqrt((double)n);
    while (r * r > n) --r;
    while ((r + 1) * (r + 1) <= n) ++r;
    return r;
}

static uint64_t A356961_sumrange(uint64_t x, uint64_t y)
{
    if (x > y) return 0;
    return (x + y) * (y - x + 1) / 2;
}

static uint64_t A356961_f(uint64_t n)
{
    if (n < 3) return 0;
    uint64_t total = 0;
    uint64_t r = A356961_isqrt(n);
    uint64_t top = r < n - 1 ? r : n - 1;
    for (uint64_t b = 2; b <= top; ++b)
    {
        uint64_t m = n, s = 0;
        while (m > 0) { s += m % b; m /= b; }
        total += s % b;
    }
    uint64_t lo = r + 1;
    if (lo < 2) lo = 2;
    while (lo <= n - 1)
    {
        uint64_t q = n / lo;
        uint64_t hi = n / q;
        if (hi > n - 1) hi = n - 1;
        uint64_t cnt = hi - lo + 1;
        total += cnt * (n + q) - q * A356961_sumrange(lo, hi);
        uint64_t T = (n + q) / (q + 1);
        uint64_t e = T < hi ? T : hi;
        if (e >= lo) total -= A356961_sumrange(lo, e);
        lo = hi + 1;
    }
    return total;
}

static uint64_t *A356961_terms = 0;
static size_t A356961_cnt = 0, A356961_cap = 0;
static uint64_t A356961_k = 3, A356961_fk = 0;
static int A356961_init = 0;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (!A356961_init)
    {
        A356961_fk = A356961_f(A356961_k);
        A356961_init = 1;
    }
    while (A356961_cnt < (size_t)n)
    {
        uint64_t f1 = A356961_f(A356961_k + 1);
        if (f1 == A356961_fk)
        {
            if (A356961_cnt == A356961_cap)
            {
                A356961_cap = A356961_cap ? A356961_cap * 2 : 64;
                A356961_terms = (uint64_t *)realloc(A356961_terms, A356961_cap * sizeof(uint64_t));
            }
            A356961_terms[A356961_cnt++] = A356961_k;
        }
        A356961_k++;
        A356961_fk = f1;
    }
    return (seq_t)A356961_terms[n - 1];
}
