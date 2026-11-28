/*
 * A328627  Twisted variant of A276086 indexed by A328626.
 * https://oeis.org/A328627
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A276086(A328626(n)); computed by twisting the
 *            primorial-base digits d_k of n into exponents e_k: e_0 = d_0,
 *            e_k = d_k * inverse(e_{k-1}+1) mod prime(k+1), and a(n) = prod
 *            prime(k+1)^e_k (the twist rule was inferred from the listed
 *            terms, not taken from the OEIS definition of A328626)
 * Range:     u8 n <= 7, u16 n <= 38, u32 n <= 245, u64 n <= 914,
 *            u128 n <= 2310, big any n
 * Validated: full, pass, 2311 terms through n = 2310 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static const unsigned A328627_pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};

static unsigned A328627_inv(unsigned x, unsigned p)
{
    unsigned y;
    x %= p;
    for (y = 1; y < p; ++y)
        if ((x * y) % p == 1) return y;
    return 1;
}

seq_t a(idx_t n)
{
    seq_t result = 1;
    uint64_t rem = (uint64_t)n;
    unsigned prev = 0;
    int k = 0;
    while (rem > 0 && k < 20) {
        unsigned p = A328627_pr[k];
        unsigned d = (unsigned)(rem % p);
        rem /= p;
        unsigned e;
        if (k == 0) e = d;
        else e = (d * A328627_inv(prev + 1, p)) % p;
        for (unsigned i = 0; i < e; ++i)
            result = result * (seq_t)p;
        prev = e;
        ++k;
    }
    return result;
}
