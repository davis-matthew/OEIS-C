/*
 * A327964  a(1) = 1, and for n > 1, a(n) = A276085(A327963(n)).
 * https://oeis.org/A327964
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1; for n>1, a(n) = A276085(A327963(n)), where A327963(n) =
 *            A276086(n) if some prime p has p^p | n', else n' (n' =
 *            arithmetic derivative). Since A276085(A276086(n)) = n, the first
 *            case returns n
 * Range:     u8 n <= 21, u16 n <= 29, u32 n <= 29, u64 n <= 65, u128 n <= 153,
 *            big any n
 * Validated: full, pass, 2048 terms through n = 2048 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A327964_isprime_small(uint64_t p)
{
    if (p < 2) return false;
    for (uint64_t d = 2; d * d <= p; ++d)
        if (p % d == 0) return false;
    return true;
}

static bool A327964_has_pp(seq_t d)
{
    if (d <= 1) return false;
    for (unsigned p = 2; p <= 130; ++p) {
        if (!A327964_isprime_small(p)) continue;
        seq_t temp = d;
        unsigned e = 0;
        while (e < p && temp % (seq_t)p == 0) {
            temp /= (seq_t)p;
            ++e;
        }
        if (e >= p) return true;
    }
    return false;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;

    /* arithmetic derivative of n, computed in seq_t */
    seq_t nn = (seq_t)n;
    seq_t d = 0;
    uint64_t rem = (uint64_t)n;
    for (uint64_t p = 2; p * p <= rem; ++p) {
        unsigned e = 0;
        while (rem % p == 0) {
            rem /= p;
            ++e;
        }
        if (e > 0) d += (nn / (seq_t)p) * (seq_t)e;
    }
    if (rem > 1) d += nn / (seq_t)rem;

    if (A327964_has_pp(d))
        return nn; /* A276085(A276086(n)) = n */

    /* A276085(d): sum of e * (product of primes < p) over p^e || d */
    seq_t res = 0, prod = 1, r = d;
    for (uint64_t p = 2; r > 1; ++p) {
        if (!A327964_isprime_small(p)) continue;
        unsigned e = 0;
        while (r % (seq_t)p == 0) {
            r /= (seq_t)p;
            ++e;
        }
        res += (seq_t)e * prod;
        prod *= (seq_t)p;
    }
    return res;
}
