/*
 * A022791  Place where n-th 1 occurs in A023129.
 * https://oeis.org/A022791
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + Sum_{k=0..n-1} floor(k*sqrt(e)), computed with
 *            fixed-point sqrt(e)=exp(1/2)
 * Range:     u8 n <= 17, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define A022791_L 10   /* limbs of 32 bits; limbs 0..5 fractional, 6.. integer */

static void A022791_sqrt_e(uint32_t *s)
{
    uint32_t t[A022791_L];
    for (int i = 0; i < A022791_L; i++) { s[i] = 0; t[i] = 0; }
    s[6] = 1; t[6] = 1;
    for (uint32_t k = 1; k < 200; k++) {
        uint64_t d = 2ULL * k, rem = 0;
        int nz = 0;
        for (int i = A022791_L - 1; i >= 0; i--) {
            uint64_t cur = (rem << 32) | t[i];
            t[i] = (uint32_t)(cur / d);
            rem = cur % d;
            if (t[i]) nz = 1;
        }
        if (!nz) break;
        uint64_t carry = 0;
        for (int i = 0; i < A022791_L; i++) {
            uint64_t sum = (uint64_t)s[i] + t[i] + carry;
            s[i] = (uint32_t)sum;
            carry = sum >> 32;
        }
    }
}

seq_t a(idx_t n)
{
    uint32_t S[A022791_L];
    uint32_t P[A022791_L];
    A022791_sqrt_e(S);
    for (int i = 0; i < A022791_L; i++) P[i] = 0;

    seq_t total = (seq_t)n;
    for (idx_t k = 0; k < n; k++) {
        /* P = k*sqrt(e) in fixed point */
        seq_t v = 0;
        for (int i = 8; i >= 6; i--) {
            v = (seq_t)((seq_t)(v << 16) << 16);
            v = v + (seq_t)P[i];
        }
        total = total + v;
        uint64_t carry = 0;
        for (int i = 0; i < A022791_L; i++) {
            uint64_t sum = (uint64_t)P[i] + S[i] + carry;
            P[i] = (uint32_t)sum;
            carry = sum >> 32;
        }
    }
    return total;
}
