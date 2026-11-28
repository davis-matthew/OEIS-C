/*
 * A283475  a(n) = A019565(A005187(n)).
 * https://oeis.org/A283475
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = A019565(A005187(n)); A005187(n) = 2n - popcount(n);
 *            A019565(m) = Product_{bit k set in m} prime(k+1)
 * Range:     u8 n <= 12, u16 n <= 61, u32 n <= 511, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const uint32_t A283475_primes[64] = {
    2, 3, 5, 7, 11, 13, 17, 19,
    23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89,
    97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173,
    179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263,
    269, 271, 277, 281, 283, 293, 307, 311
};

seq_t a(idx_t n)
{
    uint64_t pc = 0;
    uint64_t t = (uint64_t)n;
    while (t) { pc += t & 1u; t >>= 1; }
    uint64_t m = 2 * (uint64_t)n - pc;   /* A005187(n) */

    seq_t result = 1;
    unsigned bit = 0;
    while (m != 0 && bit < 64) {
        if (m & 1u) result *= (seq_t)A283475_primes[bit];
        m >>= 1;
        ++bit;
    }
    return result;
}
