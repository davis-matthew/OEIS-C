/*
 * A254924  a(n) = (A060371(n) - A094998(n))/A056604(n) for n > 1, with
 *          a(1)=1.
 * https://oeis.org/A254924
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = ((prime(n)-1)!/lcm(1..prime(n)-1) - t)/prime(n), where t
 *            = (-lcm(1..p-1)^(-1)) mod p, i.e. a(n) =
 *            floor(((p-1)!/lcm(1..p-1))/p) for n > 1 (equivalent to
 *            (A060371(n)-A094998(n))/A056604(n)); a(1) = 1. The quotient is
 *            built incrementally as (quotient, remainder) mod p so no
 *            intermediate exce...
 * Range:     u8 n <= 5, u16 n <= 6, u32 n <= 8, u64 n <= 11, u128 n <= 15,
 *            big any n
 * Validated: full, pass, 50 terms through n = 50 (2026-11-26)
 * Helpers:   nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/nth_prime.h"

static bool a254924_isprime(uint64_t x)
{
    if (x < 2) return false;
    for (uint64_t d = 2; d * d <= x; ++d)
        if (x % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;

    uint64_t p = nth_prime(n);
    /* F = (p-1)!/lcm(1..p-1) = Q*p + R, tracked as Q (seq_t) and R (< p) */
    seq_t Q = (seq_t)0;
    uint64_t R = 1 % p;

    for (uint64_t q = 2; q < p; ++q) {
        if (!a254924_isprime(q)) continue;
        /* e = largest exponent with q^e <= p-1 */
        uint64_t pw = q, e = 1;
        while (pw <= (p - 1) / q) { pw *= q; ++e; }
        /* v = exponent of q in (p-1)! */
        uint64_t v = 0, m = p - 1;
        while (m) { m /= q; v += m; }
        uint64_t d = v - e;
        for (uint64_t i = 0; i < d; ++i) {
            uint64_t rq = R * q;          /* < p*p, small */
            Q = Q * (seq_t)q + (seq_t)(rq / p);
            R = rq % p;
        }
    }
    /* F ≡ t (mod p) with 0 <= t < p, so (F - t)/p = floor(F/p) = Q */
    return Q;
}
