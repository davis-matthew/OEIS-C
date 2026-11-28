/*
 * A078160  a(n) = A055086(n!).
 * https://oeis.org/A078160
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A055086(n!) = floor(sqrt(4*n!+1)) - 1
 * Range:     u8 n <= 7, u16 n <= 12, u32 n <= 20, u64 n <= 33, u128 n <= 56,
 *            big any n
 * Validated: full, pass, 807 terms through n = 807 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    size_t nn = (size_t)n;
    size_t bl = 1;
    while (((size_t)1 << bl) <= nn) bl++;
    size_t L = (nn * bl) / 32 + 4;      /* limbs enough for 4*n!+1 */
    size_t R = L / 2 + 2;               /* limbs of the root */
    size_t S = 2 * R;                   /* limbs of X and squares */

    uint32_t *X = (uint32_t *)calloc(S, sizeof(uint32_t));
    uint32_t *r = (uint32_t *)calloc(R, sizeof(uint32_t));
    uint32_t *sq = (uint32_t *)calloc(S, sizeof(uint32_t));
    if (!X || !r || !sq) { free(X); free(r); free(sq); return 0; }

    /* X = n! */
    X[0] = 1;
    size_t len = 1;
    for (size_t i = 2; i <= nn; ++i) {
        uint64_t carry = 0;
        for (size_t j = 0; j < len; ++j) {
            uint64_t t = (uint64_t)X[j] * i + carry;
            X[j] = (uint32_t)t;
            carry = t >> 32;
        }
        if (carry) X[len++] = (uint32_t)carry;
    }
    /* X = 4*X + 1 */
    {
        uint32_t carry = 0;
        for (size_t j = 0; j < len; ++j) {
            uint32_t nc = X[j] >> 30;
            X[j] = (X[j] << 2) | carry;
            carry = nc;
        }
        if (carry) X[len++] = carry;
        X[0] |= 1;
    }

    /* bitwise integer square root */
    for (long long bit = (long long)(32 * R) - 1; bit >= 0; --bit) {
        size_t w = (size_t)bit / 32;
        uint32_t m = (uint32_t)1 << (bit % 32);
        r[w] |= m;
        for (size_t k = 0; k < S; ++k) sq[k] = 0;
        for (size_t i = 0; i < R; ++i) {
            if (!r[i]) continue;
            uint64_t carry = 0;
            for (size_t j = 0; j < R; ++j) {
                uint64_t t = (uint64_t)r[i] * r[j] + sq[i + j] + carry;
                sq[i + j] = (uint32_t)t;
                carry = t >> 32;
            }
            size_t k = i + R;
            while (carry && k < S) {
                uint64_t t = (uint64_t)sq[k] + carry;
                sq[k] = (uint32_t)t;
                carry = t >> 32;
                ++k;
            }
        }
        int gt = 0;
        for (size_t k = S; k-- > 0;) {
            if (sq[k] != X[k]) { gt = sq[k] > X[k]; break; }
        }
        if (gt) r[w] &= ~m;
    }

    seq_t v = 0;
    for (size_t k = R; k-- > 0;) {
        v *= 65536u;
        v *= 65536u;
        v += (seq_t)r[k];
    }
    free(X); free(r); free(sq);
    return v - 1;
}
