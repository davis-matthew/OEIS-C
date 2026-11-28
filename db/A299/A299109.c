/*
 * A299109  Probable primes in A030221.
 * https://oeis.org/A299109
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard, more
 * Formula:   a(n) = A030221(A299101(n)), where A030221(k) = 5*A030221(k-1) -
 *            A030221(k-2), A030221(0) = 1, A030221(1) = 6. * Search:
 *            A030221(k) = U_{2k}(sqrt(7)/2) is a Lucas-type sequence, so
 *            A030221(d) divides A030221(k) whenever (2d+1) | (2k+1). * Only k
 *            with 2k+1 prime are tested, using trial division by...
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 6, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   bit_length_seq, is_prime, mulmod_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"
#include "../utils/mulmod_seq.h"
#include "../utils/bit_length_seq.h"

static seq_t A299109_powmod(seq_t b, seq_t e, seq_t m)
{
    seq_t r = (seq_t)1;
    int bl = bit_length_seq(e);
    for (int i = bl - 1; i >= 0; --i)
    {
        r = mulmod_seq(r, r, m);
        if (((e >> i) & (seq_t)1) != (seq_t)0)
            r = mulmod_seq(r, b, m);
    }
    return r % m;
}

static bool A299109_is_prp(seq_t x)
{
    static const unsigned small[12] = {2u, 3u, 5u, 7u, 11u, 13u, 17u, 19u, 23u, 29u, 31u, 37u};
    if (x < (seq_t)2) return false;
    for (int i = 0; i < 12; ++i)
    {
        if (x == (seq_t)small[i]) return true;
        if (x % (seq_t)small[i] == (seq_t)0) return false;
    }
    /* x > 37 here, so all bases are < x */
    seq_t xm1 = x - (seq_t)1;
    seq_t d = xm1;
    int s = 0;
    while ((d & (seq_t)1) == (seq_t)0) { d >>= 1; ++s; }
    for (int i = 0; i < 12; ++i)
    {
        seq_t y = A299109_powmod((seq_t)small[i], d, x);
        if (y == (seq_t)1 || y == xm1) continue;
        bool ok = false;
        for (int r = 1; r < s; ++r)
        {
            y = mulmod_seq(y, y, x);
            if (y == xm1) { ok = true; break; }
            if (y == (seq_t)1) break;
        }
        if (!ok) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    if (n == 0u) return (seq_t)0;
    seq_t u0 = (seq_t)1;   /* A030221(k-1) */
    seq_t u1 = (seq_t)6;   /* A030221(k)   */
    idx_t k = 1u;
    idx_t count = 0u;
    for (;;)
    {
        seq_t nx = (seq_t)5 * u1 - u0;
        u0 = u1;
        u1 = nx;
        ++k;
        if (!is_prime(2u * k + 1u)) continue;
        if (A299109_is_prp(u1))
        {
            ++count;
            if (count == n) return u1;
        }
    }
}
