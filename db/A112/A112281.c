/*
 * A112281  The cube-root of the g.f. of A112280, which is congruent modulo 9
 *          to the cube of q-series (q;q)_oo.
 * https://oeis.org/A112281
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   A(x)^3 = Sum_{m>=0} A112280(m(m+1)/2) x^(m(m+1)/2), where
 *            A112280(m(m+1)/2) = (-1)^m*(2m+1) mod 9, in 0..8. With C(x) =
 *            A(x)^2, a(0) = 1, C(0) = 1: a(n) = ( B(n) - Sum_{j=1..n-1}
 *            a(j)*a(n-j) - Sum_{i=1..n-1} a(i)*C(n-i) ) / 3, C(n) =
 *            Sum_{j=0..n} a(j)*a(n-j), where B(n) = A112280(n). The sums
 *            are...
 * Range:     i8 n <= 4, i16 n <= 8, i32 n <= 14, i64 n <= 27, i128 n <= 52,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   isqrt_u128_to_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/isqrt_u128_to_u64.h"

static seq_t A112280_a(idx_t n)
{
    __uint128_t s = (__uint128_t)n * 8 + 1;
    uint64_t r = isqrt_u128_to_u64(s);
    if ((__uint128_t)r * r != s) return (seq_t)0;
    uint64_t m = (r - 1) >> 1;
    uint64_t val = ((m << 1) + 1) % 9;
    if (m & 1) val = (9 - val) % 9;
    return (seq_t)val;
}

static seq_t *A112281_A = 0;
static seq_t *A112281_C = 0;
static idx_t A112281_cap = 0;
static idx_t A112281_done = 0; /* number of terms computed */

static void A112281_acc(seq_t *q, seq_t *r, seq_t t)
{
    *q += t / 3;
    *r += t % 3;
    if (*r >= 3) { *r -= 3; *q += 1; }
    else if (*r <= -3) { *r += 3; *q -= 1; }
}

seq_t a(idx_t n)
{
    if (n + 1 > A112281_cap) {
        idx_t cap = A112281_cap * 2;
        if (cap < n + 1) cap = n + 1;
        if (cap < 32) cap = 32;
        A112281_A = mem_resize(seq_t, A112281_A, (size_t)cap);
        A112281_C = mem_resize(seq_t, A112281_C, (size_t)cap);
        A112281_cap = cap;
    }
    if (A112281_done == 0) {
        A112281_A[0] = 1;
        A112281_C[0] = 1;
        A112281_done = 1;
    }
    while (A112281_done <= n) {
        idx_t k = A112281_done;
        seq_t q = 0, r = 0;
        for (idx_t j = 1; j < k; j++)
            A112281_acc(&q, &r, A112281_A[j] * A112281_A[k - j]);
        for (idx_t i = 1; i < k; i++)
            A112281_acc(&q, &r, A112281_A[i] * A112281_C[k - i]);
        seq_t b = A112280_a(k);
        seq_t v = (b - r) / 3 - q;
        A112281_A[k] = v;
        seq_t c = v;
        for (idx_t j = 1; j < k; j++)
            c += A112281_A[j] * A112281_A[k - j];
        c += v;
        A112281_C[k] = c;
        A112281_done = k + 1;
    }
    return A112281_A[n];
}
