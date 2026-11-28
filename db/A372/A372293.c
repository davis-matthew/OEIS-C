/*
 * A372293  Odd numbers that do not occur in the odd bisection of A371094.
 * https://oeis.org/A372293
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th odd number x that is not of the form 4^e*q +
 *            (4^e-1)/3 (e>=1), with q = 5 (mod 6) for odd e and q = 1 (mod 6)
 *            for even e (i.e. not in A371100); found by scanning odd numbers
 * Range:     u8 n <= 39, u16 n <= 9953, u32 n <= 14930, u64 n <= 14930,
 *            u128 n <= 14930, big any n
 * Validated: full, pass, 14930 terms through n = 14930 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A372293_in_array(seq_t x)
{
    seq_t p = 1;     /* 4^e */
    seq_t t = 0;     /* (4^e - 1)/3 */
    int e = 0;
    for (;;) {
        p = p * 4;
        t = t * 4 + 1;
        e++;
        if (t > x) break;
        seq_t d = x - t;
        if (d % p == 0) {
            seq_t q = d / p;
            seq_t r = q % 6;
            if ((e & 1) ? (r == 5) : (r == 1)) return true;
        }
    }
    return false;
}

seq_t a(idx_t n)
{
    seq_t x = 1;
    idx_t count = 0;
    for (;; x += 2) {
        if (!A372293_in_array(x)) {
            count++;
            if (count == n) return x;
        }
    }
}
