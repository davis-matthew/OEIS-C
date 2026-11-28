/*
 * A060625  Decimal representation if A023532 is binary.
 * https://oeis.org/A060625
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = floor(x*10^(n+1)) mod 10, where x = sum_{k>=1}
 *            A023532(k)/2^k (binary fraction), computed by truncating x to
 *            enough bits and converting to decimal by repeated multiplication
 *            by 10
 * Range:     u8 n <= 99, u16 n <= 99, u32 n <= 99, u64 n <= 99, u128 n <= 99,
 *            big any n
 * Validated: partial, pass, 100 terms through n = 99 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A023532_a(uint64_t k)
{
    uint64_t val = 8 * k + 9;
    uint64_t lo = 0, hi = (uint64_t)1 << 31;
    while (lo < hi) {
        uint64_t mid = (lo + hi + 1) >> 1;
        if (mid * mid <= val) lo = mid; else hi = mid - 1;
    }
    return (lo * lo == val) ? 0 : 1;
}

seq_t a(idx_t n)
{
    uint64_t D = (uint64_t)n + 1;
    uint64_t N = 4 * D + 96;
    size_t W = (size_t)((N + 31) / 32);
    uint32_t *w = (uint32_t *)calloc(W, sizeof(uint32_t));
    uint64_t k;
    uint32_t digit = 0;
    for (k = 1; k <= N; k++) {
        if (A023532_a(k)) {
            size_t i = (size_t)((k - 1) / 32);
            w[i] |= (uint32_t)1 << (31 - (unsigned)((k - 1) % 32));
        }
    }
    for (uint64_t s = 0; s < D; s++) {
        uint64_t carry = 0;
        for (size_t i = W; i-- > 0;) {
            uint64_t t = (uint64_t)w[i] * 10 + carry;
            w[i] = (uint32_t)t;
            carry = t >> 32;
        }
        digit = (uint32_t)carry;
    }
    free(w);
    return (seq_t)digit;
}
