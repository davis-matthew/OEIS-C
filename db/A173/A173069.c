/*
 * A173069  a(n) = A139251(n) - A105321(n).
 * https://oeis.org/A173069
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A139251(n) - A105321(n); A139251: a(0)=0, a(2^i)=2^i,
 *            else n=2^i+j (0<j<2^i): a(n)=2*a(j)+a(j+1); A105321: a(0)=1,
 *            a(n)=2^popcount(n)+2^popcount(n-1)
 * Range:     i8 n <= 60, i16 n <= 74, i32 n <= 74, i64 n <= 74, i128 n <= 74,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 74 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A139251_a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    seq_t *arr = mem_new(seq_t, (size_t)(n + 1));
    if (!arr)
        return (seq_t)0;

    arr[0] = (seq_t)0;
    for (idx_t k = 1; k <= n; ++k) {
        if ((k & (k - 1)) == 0) {
            arr[k] = (seq_t)k;
        } else {
            idx_t p = 1;
            while ((p << 1) <= k)
                p <<= 1;
            idx_t j = k - p;
            arr[k] = (seq_t)2 * arr[j] + arr[j + 1];
        }
    }
    seq_t result = arr[n];
    mem_free(arr);
    return result;
}

static seq_t A105321_pow2_popcount(idx_t n)
{
    int pc = 0;
    idx_t t = n;
    while (t) {
        t &= t - 1;
        pc++;
    }
    seq_t result = (seq_t)1;
    for (int i = 0; i < pc; ++i)
        result *= (seq_t)2;
    return result;
}

static seq_t A105321_a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;
    return A105321_pow2_popcount(n) + A105321_pow2_popcount(n - 1);
}

seq_t a(idx_t n)
{
    return A139251_a(n) - A105321_a(n);
}
