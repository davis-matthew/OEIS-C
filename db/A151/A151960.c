/*
 * A151960  Sum_{x = A141468(n) to A000040(n)} 1-(-1)^x*x.
 * https://oeis.org/A151960
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{x = A141468(n)..prime(n)} (1 - (-1)^x * x); computed
 *            by direct summation, with A141468(1)=0 and A141468(n) the
 *            (n-1)th nonprime for n>1
 * Range:     u8 n <= 45, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   is_prime, nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"
#include "../utils/nth_prime.h"

static uint64_t A151960_nonprime(idx_t n)
{
    uint64_t k = 0;
    idx_t cnt;
    if (n <= 1) return 0;
    cnt = 0;
    for (k = 1; ; k++) {
        if (!is_prime((idx_t)k)) {
            cnt++;
            if (cnt == n - 1) return k;
        }
    }
}

seq_t a(idx_t n)
{
    uint64_t lo, hi, x;
    seq_t pos = 0, neg = 0;
    if (n < 1) return (seq_t)0;
    lo = A151960_nonprime(n);
    hi = nth_prime(n);
    for (x = lo; x <= hi; x++) {
        pos += (seq_t)1;
        if (x & 1) pos += (seq_t)x;
        else neg += (seq_t)x;
    }
    return pos - neg;
}
