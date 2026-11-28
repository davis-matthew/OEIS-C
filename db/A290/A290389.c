/*
 * A290389  Inverse to A290308.
 * https://oeis.org/A290389
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = Product_i prime(i)^e_i, where the decimal digits of n
 *            split at each "0" into blocks, the rightmost block belongs to
 *            prime(1), and e_i = index of the block in A052382 (zeroless
 *            numbers; an empty block gives 0). That is the inverse of A290308
 * Range:     u8 n <= 7, u16 n <= 16, u32 n <= 34, u64 n <= 70, u128 n <= 151,
 *            big any n
 * Validated: full, pass, 2501 terms through n = 2500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A290389_pw(seq_t b, uint64_t e)
{
    seq_t r = 1;
    while (e) {
        if (e & 1) r *= b;
        e >>= 1;
        if (e) b *= b;
    }
    return r;
}

seq_t a(idx_t n)
{
    static const uint64_t pr[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
    seq_t result = 1;
    int i = 0;
    uint64_t e = 0, mult = 1;
    uint64_t m = (uint64_t)n;
    while (m > 0) {
        unsigned d = (unsigned)(m % 10);
        m /= 10;
        if (d == 0) {
            if (e) result *= A290389_pw((seq_t)pr[i], e);
            i++;
            e = 0;
            mult = 1;
        } else {
            e += d * mult;
            mult *= 9;
        }
    }
    if (e) result *= A290389_pw((seq_t)pr[i], e);
    return result;
}
