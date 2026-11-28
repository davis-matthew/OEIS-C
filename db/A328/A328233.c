/*
 * A328233  Numbers n such that the arithmetic derivative of A276086(n) is
 *          prime.
 * https://oeis.org/A328233
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over n whose primorial-base digits are all 0 or 1, so
 *            that m = A276086(n) is squarefree. Then A003415(m) = Sum_{p|m}
 *            m/p, and n is a term when that sum is prime. Candidates are
 *            taken in increasing order: bit k of j selects primorial(k)
 * Range:     u8 n <= 14, u16 n <= 50, u32 n <= 269, u64 n <= 269,
 *            u128 n <= 269, big any n
 * Validated: full, pass, 269 terms through n = 269 (2026-11-26)
 * Helpers:   is_prime_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u128.h"

seq_t a(idx_t n)
{
    static const uint32_t pr[40] = {
        2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
        73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173
    };
    idx_t count = 0;
    for (idx_t j = 1; ; ++j) {
        seq_t nval = 0, prim = 1;
        unsigned __int128 m = 1;
        uint32_t used[64];
        int u = 0;
        idx_t t = j;
        int pos = 0;
        while (t != 0) {
            if (t & 1) {
                nval += prim;
                m *= (unsigned __int128)pr[pos];
                used[u++] = pr[pos];
            }
            t >>= 1;
            if (t != 0)
                prim *= (seq_t)pr[pos];
            ++pos;
        }
        unsigned __int128 d = 0;
        for (int i = 0; i < u; ++i)
            d += m / (unsigned __int128)used[i];
        if (d > 1 && is_prime_u128(d)) {
            ++count;
            if (count == n)
                return nval;
        }
    }
}
