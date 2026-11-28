/*
 * A138752  Number of iterations before prime(n) reaches 7 or 2 under x ->
 *          A007918(A138750(x)).
 * https://oeis.org/A138752
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = number of iterations of x -> A007918(A138750(x))
 *            (A138750(x) = ceiling(x/2) if x == 2 (mod 3), else 2x; A007918 =
 *            least prime >= argument) starting from prime(n) until 7 or 2 is
 *            reached.  The trajectory is exact (128-bit, bignum above 2^126; it
 *            reaches 86 bits for n = 1956); primality above 2^64 by bignum_prime
 *            (Miller-Rabin to 16 bases: deterministic below 3.3e24, BPSW-strength above)
 * Range:     u8 n <= 840, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   bignum, bignum_prime, is_prime_u64, nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/bignum.h"
#include "../utils/bignum_prime.h"
#include "../utils/is_prime_u64.h"
#include "../utils/nth_prime.h"

typedef unsigned __int128 A138752_u;

static bool A138752_isp(A138752_u x)
{
    if (x >> 64 == 0) return is_prime_u64((uint64_t)x);
    for (uint32_t q = 3; q < 200; q += 2) if (x % q == 0) return false;
    bn b = {0};
    bn_set_u128(&b, x);
    bool r = bn_isprime(&b) != 0;
    bn_free(&b);
    return r;
}

seq_t a(idx_t n) {
    A138752_u p = (A138752_u)nth_prime(n);
    uint64_t steps = 0;
    while (p != 7 && p != 2 && (p >> 126) == 0) {
        A138752_u c = (p % 3 == 2) ? (p + 1) / 2 : 2 * p;
        if (c < 2) c = 2;
        if (c > 2 && c % 2 == 0) c++;
        while (!A138752_isp(c)) c += (c == 2) ? 1 : 2;
        p = c;
        steps++;
    }
    if (p == 7 || p == 2) return (seq_t)steps;
    bn x = {0};                                     /* beyond 126 bits */
    bn_set_u128(&x, p);
    for (;;) {
        if (bn_mod_u32(&x, 3) == 2) { bn_add_u64(&x, 1); bn_shr(&x, 1); }
        else bn_shl(&x, 1);
        if (bn_cmp_u64(&x, 2) > 0 && !bn_is_odd(&x)) bn_add_u64(&x, 1);
        while (!bn_isprime(&x)) bn_add_u64(&x, 2);
        steps++;
        if (bn_cmp_u64(&x, 7) == 0 || bn_cmp_u64(&x, 2) == 0) break;
    }
    bn_free(&x);
    return (seq_t)steps;
}
