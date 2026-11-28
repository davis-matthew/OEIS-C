/*
 * A318923  Apply Lenormand's transformation k -> A318921(k) to the primes.
 * https://oeis.org/A318923
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A318921(prime(n)), where A318921(k) deletes one symbol
 *            from each run of the binary expansion of k (0 if the result is
 *            empty)
 * Range:     u8 n <= 439, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/nth_prime.h"

static seq_t A318923_del_runs(uint64_t m)
{
    if (m == 0) return 0;
    seq_t res = 0;
    int bits = 64 - __builtin_clzll(m);
    unsigned run_bit = (unsigned)((m >> (bits - 1)) & 1);
    unsigned run_len = 0;
    for (int i = bits - 1; i >= 0; --i)
    {
        unsigned bit = (unsigned)((m >> i) & 1);
        if (bit == run_bit)
        {
            ++run_len;
        }
        else
        {
            for (unsigned k = 1; k < run_len; ++k)
                res = (res << 1) | (seq_t)run_bit;
            run_bit = bit;
            run_len = 1;
        }
    }
    for (unsigned k = 1; k < run_len; ++k)
        res = (res << 1) | (seq_t)run_bit;
    return res;
}

seq_t a(idx_t n)
{
    uint64_t p = nth_prime(n);
    return A318923_del_runs(p);
}
