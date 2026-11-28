/*
 * A117754  Triangle T(n, k) = (f(n, 1 + (n mod 3)) + f(k, 1 + (k mod 3))) mod
 *          n!, read by rows (see formula for f(n, k)).
 * https://oeis.org/A117754
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = (f(n,1+(n mod 3)) + f(k,1+(k mod 3))) mod n!,
 *            f(n,1)=A049614(n), f(n,2)=A034386(n), f(n,3)=n!; a(m) is read by
 *            rows, m = n(n+1)/2 + k, 0<=k<=n; both summands are <= n!, so the sum is
 *            reduced by subtracting n! (exact bignum comparison)
 * Range:     u8 n <= 32, u16 n <= 77, u32 n <= 133, u64 n <= 322,
 *            u128 n <= 700, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/bignum.h"

static bool A117754_isp(idx_t x)
{
    if (x < 2) return false;
    for (idx_t d = 2; d * d <= x; ++d)
        if (x % d == 0) return false;
    return true;
}

static void A117754_f(bn *r, idx_t n, int which)
{
    bn_set_u64(r, 1);
    for (idx_t i = 2; i <= n; ++i) {
        bool p = A117754_isp(i);
        if (which == 3 || (which == 1 && !p) || (which == 2 && p)) bn_mul_u64(r, (uint64_t)i);
    }
}

seq_t a(idx_t m)
{
    idx_t n = 0;
    while ((n + 1) * (n + 2) / 2 <= m) ++n;
    idx_t k = m - n * (n + 1) / 2;
    bn F = {0}, x = {0}, y = {0};
    A117754_f(&F, n, 3);
    A117754_f(&x, n, (int)(1 + n % 3));
    A117754_f(&y, k, (int)(1 + k % 3));
    bn_add(&x, &x, &y);
    while (bn_cmp(&x, &F) >= 0) bn_sub(&x, &x, &F);
    seq_t res = bn_to_seq(&x);
    bn_free(&F); bn_free(&x); bn_free(&y);
    return res;
}
