/*
 * A166407  a(n) = floor(3*(A166406(n)/A005408(n))).
 * https://oeis.org/A166407
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = floor(3*A166406(n)/(2n+1)), A166406(n) = Sum_{i=1..2n,
 *            J(i,2n+1)=-1} i - Sum_{i=1..2n, J(i,2n+1)=+1} i
 * Range:     i8 n <= 10, i16 n <= 83, i32 n <= 19403, i64 n <= 46078,
 *            i128 n <= 46013, big n <= 35707
 * Validated: full, timeout, 35708 terms through n = 35707 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A166406_jacobi_symbol(uint64_t a, uint64_t n)
{
    if (n == 0) return 0;
    int result = 1;
    a %= n;
    while (a != 0) {
        while ((a & 1) == 0) {
            a >>= 1;
            uint64_t r = n & 7ULL;
            if (r == 3 || r == 5)
                result = -result;
        }
        uint64_t temp = a; a = n; n = temp;
        if ((a & 3) == 3 && (n & 3) == 3)
            result = -result;
        a %= n;
    }
    return (n == 1) ? result : 0;
}

static seq_t A166406_a(idx_t n)
{
    if (n == 0)
        return (seq_t)(-1);
    idx_t k = (n << 1) + 1;
    seq_t sum = 0;
    for (idx_t i = 1; i < k; ++i) {
        int js = A166406_jacobi_symbol((uint64_t)i, (uint64_t)k);
        if (js != 0) {
            sum += (seq_t)i * (seq_t)(-js);
        }
    }
    return sum;
}

seq_t a(idx_t n)
{
    seq_t num = A166406_a(n) * 3;
    seq_t k = (seq_t)n * 2 + 1;
    seq_t q = num / k;
    seq_t r = num % k;
    if (r != 0 && num < 0)
        q = q - 1;
    return q;
}
