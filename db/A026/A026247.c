/*
 * A026247  a(n) = (1/2)*s(n), where s(n) is n-th even number in A002251.
 * https://oeis.org/A026247
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(n)/2, where s(n) is the n-th even term of A002251 (the
 *            Wythoff swap L(k) <-> U(k), L(k)=floor(k*phi), U(k)=L(k)+k);
 *            computed by scanning m = 1, 2,
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A026247_isqrt(uint64_t x) {
    uint64_t r = (uint64_t)sqrt((double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static uint64_t A026247_L(uint64_t k) {
    return (k + A026247_isqrt(5 * k * k)) / 2;
}

seq_t a(idx_t n) {
    uint64_t count = 0;
    uint64_t j = 1, k = 1;
    uint64_t nextU = A026247_L(1) + 1;
    for (uint64_t m = 1;; m++) {
        uint64_t v;
        if (m == nextU) {
            v = m - j;
            j++;
            nextU = A026247_L(j) + j;
        } else {
            v = m + k;
            k++;
        }
        if ((v & 1) == 0) {
            count++;
            if (count == (uint64_t)n) return (seq_t)(v / 2);
        }
    }
}
