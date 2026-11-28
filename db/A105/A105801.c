/*
 * A105801  Fibonacci-Collatz sequence: a(1)=1, a(2)=2; for n > 2, let fib =
 *          a(n-1) + a(n-2); if fib is odd then a(n) = 3*fib + 1 else a(n) =
 *          fib/2.
 * https://oeis.org/A105801
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1, a(2) = 2; s = a(n-1) + a(n-2): a(n) = 3s + 1 if s odd, s/2 if even (exact)
 * Range:     u8 n <= 9, u16 n <= 15, u32 n <= 27, u64 n <= 58, u128 n <= 120,
 *            big any n
 * Validated: full, pass, 3000 terms through n = 3000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    static bn x = {0}, y = {0};               /* a(at), a(at+1) */
    static uint64_t at = 0;
    if (!at || (uint64_t)n < at) { bn_set_u64(&x, 1); bn_set_u64(&y, 2); at = 1; }
    while (at < (uint64_t)n) {
        bn s = {0};
        bn_add(&s, &x, &y);
        if (bn_is_odd(&s)) { bn_mul_u32(&s, 3); bn_add_u64(&s, 1); } else bn_shr(&s, 1);
        bn_copy(&x, &y); bn_copy(&y, &s);
        bn_free(&s);
        at++;
    }
    return bn_to_seq(&x);
}
