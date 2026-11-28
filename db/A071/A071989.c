/*
 * A071989  a(n) = n-th decimal digit of the fractional part of the square
 *          root of the n-th nonsquare number (A000037).
 * https://oeis.org/A071989
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = floor(sqrt(A000037(n))*10^n) mod 10, where A000037(n) = n
 *            + floor(1/2 + sqrt(n)). Computed by exact digit-by-digit decimal
 *            square root of A000037(n), using base-1e9 limb arithmetic
 * Range:     u8 n <= 6438, u16 n <= 6419, u32 n <= 6435, u64 n <= 6453,
 *            u128 n <= 6477, big n <= 6466
 * Validated: full, timeout, 6466 terms through n = 6466 (2026-11-26)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/isqrt_u64.h"

static uint64_t A071989_nonsq(uint64_t n)
{
    uint64_t r = isqrt_u64(n);
    uint64_t k = r;
    if (r * (r + 1) < n) k++;
    return n + k;
}

seq_t a(idx_t n)
{
    const int64_t B = 1000000000LL;
    uint64_t m = A071989_nonsq((uint64_t)n);
    int dm[24];
    int nd = 0;
    while (m > 0) { dm[nd++] = (int)(m % 10); m /= 10; }
    if (nd & 1) dm[nd++] = 0;           /* pad to even count (leading zero) */
    int pairs = nd / 2;
    size_t L = (size_t)((uint64_t)n / 9 + 8);
    int64_t *R = (int64_t *)calloc(L, sizeof(int64_t));
    int64_t *T = (int64_t *)calloc(L, sizeof(int64_t));
    size_t lr = 1, lt = 1;
    int x = 0;
    uint64_t steps = (uint64_t)pairs + (uint64_t)n;
    for (uint64_t s = 0; s < steps; s++) {
        int pair = 0;
        if (s < (uint64_t)pairs) {
            int idx = nd - 2 * (int)s;
            pair = dm[idx - 1] * 10 + dm[idx - 2];
        }
        /* R = R*100 + pair */
        int64_t carry = pair;
        for (size_t i = 0; i < lr; i++) {
            int64_t v = R[i] * 100 + carry;
            R[i] = v % B;
            carry = v / B;
        }
        if (carry) R[lr++] = carry;
        size_t len = lr > lt ? lr : lt;
        x = 0;
        for (;;) {
            int64_t sm = 2 * x + 1;
            int64_t borrow = 0;
            for (size_t i = 0; i < len; i++) {
                int64_t d = R[i] - T[i] - borrow - (i == 0 ? sm : 0);
                if (d < 0) { d += B; borrow = 1; } else borrow = 0;
                R[i] = d;
            }
            if (borrow) {
                int64_t c = 0;
                for (size_t i = 0; i < len; i++) {
                    int64_t v = R[i] + T[i] + (i == 0 ? sm : 0) + c;
                    if (v >= B) { v -= B; c = 1; } else c = 0;
                    R[i] = v;
                }
                break;
            }
            x++;
            if (x >= 10) break;
        }
        /* T = T*10 + 20*x */
        carry = 20 * x;
        for (size_t i = 0; i < lt; i++) {
            int64_t v = T[i] * 10 + carry;
            T[i] = v % B;
            carry = v / B;
        }
        if (carry) T[lt++] = carry;
        /* trim R length */
        while (lr > 1 && R[lr - 1] == 0) lr--;
    }
    free(R);
    free(T);
    return (seq_t)x;
}
