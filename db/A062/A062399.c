/*
 * A062399  Smallest multiple of n with property that each digit is one less
 *          (mod 10) than the previous digit; or 0 if no such multiple exists.
 * https://oeis.org/A062399
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   least multiple of n whose digits each are 1 less (mod 10) than the previous;
 *            0 if none (exact)
 * Range:     u8 n <= 10, u16 n <= 22, u32 n <= 40, u64 n <= 92, u128 n <= 102,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* For each start digit the digits are forced; the state (value mod n, digit)
   repeats within 10n steps, so a start digit either reaches remainder 0
   within that many digits or never does.  The answer is the shortest such
   number, ties broken by the start digit (a smaller first digit is smaller). */
seq_t a(idx_t n)
{
    static const int S[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    uint64_t N = (uint64_t)n, bestlen = 0;
    int bests = -1;
    if (N == 0) return 0;
    for (int s = 0; s < (int)(sizeof S / sizeof S[0]); s++) {
        uint64_t rem = (uint64_t)S[s] % N, len = 1;
        int d = S[s];
        while (rem != 0 && len <= 10 * N) {
            d = (d + 9) % 10;
            rem = (rem * 10 + (uint64_t)d) % N;
            len++;
        }
        if (rem == 0 && (bests < 0 || len < bestlen)) { bestlen = len; bests = s; }
    }
    if (bests < 0) return 0;
    bn v = {0};
    bn_set_u64(&v, 0);
    int d = S[bests];
    for (uint64_t i = 0; i < bestlen; i++) {
        bn_mul_u32(&v, 10); bn_add_u64(&v, (uint64_t)d);
        d = (d + 9) % 10;
    }
    seq_t r = bn_to_seq(&v);
    bn_free(&v);
    return r;
}
