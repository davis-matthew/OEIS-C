/*
 * A064733  Final digits of A005165(2n) for large n, read from right.
 * https://oeis.org/A064733
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th decimal digit (from the right, 0-based) of the
 *            10-adic limit of A005165(2m) = Sum_{k=1..2m} (-1)^k k!; the
 *            digit stabilizes once 10^(n+1) | k! for all larger k, i.e. once
 *            the 5-adic valuation of k! is at least n+1
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

seq_t a(idx_t n) {
    static unsigned char *dig = NULL;
    static size_t dlen = 0;

    if (dig == NULL || (size_t)n >= dlen) {
        size_t D = (size_t)n + 1;
        if (D < 2 * dlen) D = 2 * dlen;
        if (D < 32) D = 32;
        size_t nl = (D + 8) / 9;
        const uint64_t BASE = 1000000000ULL;
        uint32_t *f = (uint32_t *)calloc(nl, sizeof(uint32_t));
        uint32_t *P = (uint32_t *)calloc(nl, sizeof(uint32_t));
        uint32_t *M = (uint32_t *)calloc(nl, sizeof(uint32_t));
        f[0] = 1;
        size_t cnt5 = 0;
        for (uint64_t k = 1;; k++) {
            uint64_t t = k;
            while (t % 5 == 0) { cnt5++; t /= 5; }
            if (cnt5 >= D) break;
            uint64_t carry = 0;
            for (size_t i = 0; i < nl; i++) {
                uint64_t v = (uint64_t)f[i] * k + carry;
                f[i] = (uint32_t)(v % BASE);
                carry = v / BASE;
            }
            uint32_t *T = (k & 1) ? M : P;
            carry = 0;
            for (size_t i = 0; i < nl; i++) {
                uint64_t v = (uint64_t)T[i] + f[i] + carry;
                if (v >= BASE) { v -= BASE; carry = 1; } else carry = 0;
                T[i] = (uint32_t)v;
            }
        }
        /* S = P - M mod BASE^nl */
        uint32_t *S = f;
        int64_t borrow = 0;
        for (size_t i = 0; i < nl; i++) {
            int64_t v = (int64_t)P[i] - (int64_t)M[i] - borrow;
            if (v < 0) { v += (int64_t)BASE; borrow = 1; } else borrow = 0;
            S[i] = (uint32_t)v;
        }
        unsigned char *nd = (unsigned char *)malloc(nl * 9);
        for (size_t i = 0; i < nl; i++) {
            uint32_t v = S[i];
            for (int j = 0; j < 9; j++) {
                nd[i * 9 + j] = (unsigned char)(v % 10);
                v /= 10;
            }
        }
        free(dig);
        dig = nd;
        dlen = D; /* only the low D digits are stabilized */
        free(f); free(P); free(M);
    }
    return (seq_t)dig[(size_t)n];
}
