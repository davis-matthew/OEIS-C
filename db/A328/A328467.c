/*
 * A328467  Row 4 of A328464: a(n) = A276156(16n - 8) / 30.
 * https://oeis.org/A328467
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A276156(16*n-8)/30, where A276156(m) = sum of
 *            bit_i(m)*primorial(i); every set bit i>=3 contributes
 *            primorial(i)/30
 * Range:     u8 n <= 4, u16 n <= 16, u32 n <= 128, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    static const unsigned primes[64] = {
        2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,
        59,61,67,71,73,79,83,89,97,101,103,107,109,113,
        127,131,137,139,149,151,157,163,167,173,179,181,
        191,193,197,199,211,223,227,229,233,239,241,251,
        257,263,269,271,277,281,283,293,307,311
    };
    /* q[i] = primorial(i)/30 for i>=3 */
    seq_t q[65];
    for (int i = 0; i < 3; ++i) q[i] = (seq_t)0;
    q[3] = (seq_t)1;
    for (int i = 4; i <= 64; ++i) q[i] = q[i-1] * (seq_t)primes[i-1];

    idx_t m = (idx_t)16 * n - (idx_t)8;
    seq_t result = (seq_t)0;
    int pos = 0;
    while (m != 0) {
        if (m & (idx_t)1) result += q[pos];
        m >>= 1;
        ++pos;
    }
    return result;
}
