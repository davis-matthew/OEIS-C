/*
 * A249596  Analog of A097717 in base 2.
 * https://oeis.org/A249596
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = 2^e + (2^e - n)/(2n-1) for the least e >= 0 with 2^e >= n
 *            and 2^e == n (mod 2n-1) (i.e. m = n*shift(m) in binary); found
 *            by search over e
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 18, u64 n <= 33, u128 n <= 65,
 *            big any n
 * Validated: full, pass, 1661 terms through n = 1661 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    uint64_t M = 2 * (uint64_t)n - 1;
    uint64_t target = (uint64_t)n % M;
    uint64_t p = 1 % M;
    unsigned e = 0;
    for (;; ++e) {
        bool big_enough = (e >= 63) || (((uint64_t)1 << e) >= (uint64_t)n);
        if (big_enough && p == target) break;
        p = (p * 2) % M;
    }
    seq_t pw = 1;
    for (unsigned i = 0; i < e; ++i) pw *= 2;
    seq_t r = (pw - (seq_t)n) / ((seq_t)2 * (seq_t)n - 1);
    return pw + r;
}
