/*
 * A139477  Number of binary digits in A001109(n).
 * https://oeis.org/A139477
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = A070939(A001109(n)), where A001109(n) = 6*A001109(n-1) -
 *            A001109(n-2), A001109(0) = 0, A001109(1) = 1 (computed in
 *            multiprecision limbs so only the bit count needs to fit in
 *            seq_t)
 * Range:     u8 n <= 101, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;  /* A001109(0) = 0 has 1 binary digit */
    if (n == 1) return (seq_t)1;  /* A001109(1) = 1 */

    /* A001109(n) has about 2.55*n bits, so it needs about n/12.5 32-bit limbs */
    size_t cap = (size_t)(n / 10) + 4;
    uint32_t *A = (uint32_t *)calloc(cap, sizeof(uint32_t)); /* A001109(i-2) */
    uint32_t *B = (uint32_t *)calloc(cap, sizeof(uint32_t)); /* A001109(i-1) */
    if (!A || !B) { free(A); free(B); return (seq_t)0; }

    B[0] = 1;
    size_t len = 1; /* number of limbs in use for B (the larger value) */

    for (idx_t i = 2; i <= n; i++) {
        uint64_t carry = 0;
        int borrow = 0;
        /* A = 6*B - A, worked out limb by limb in place */
        for (size_t j = 0; j <= len && j < cap; j++) {
            uint64_t t = (uint64_t)6 * (uint64_t)B[j] + carry;
            carry = t >> 32;
            int64_t d = (int64_t)(uint32_t)t - (int64_t)A[j] - borrow;
            if (d < 0) { d += ((int64_t)1 << 32); borrow = 1; }
            else borrow = 0;
            A[j] = (uint32_t)d;
        }
        if (len < cap && A[len] != 0) len++;
        uint32_t *tmp = A; A = B; B = tmp;
    }

    size_t top = len;
    while (top > 0 && B[top - 1] == 0) top--;

    unsigned long long bits;
    if (top == 0) {
        bits = 1;
    } else {
        uint32_t w = B[top - 1];
        unsigned b = 0;
        while (w) { b++; w >>= 1; }
        bits = (unsigned long long)(top - 1) * 32ULL + b;
    }

    free(A);
    free(B);
    return (seq_t)bits;
}
