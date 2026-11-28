/*
 * A190435  Positions of 3 in A190431.
 * https://oeis.org/A190435
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-th... i.e. a(n) = index k of the n-th term equal to 3
 *            in A190431, where A190431(k) = floor((3k+1)*phi) -
 *            3*floor(k*phi) - 1; computed by linear scan
 * Range:     u8 n <= 53, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

typedef unsigned __int128 A190435_u128;

static uint64_t A190435_isqrt(A190435_u128 x) {
    A190435_u128 r = (A190435_u128)sqrtl((long double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return (uint64_t)r;
}

/* floor(k*phi) = (k + floor(k*sqrt5)) / 2 */
static uint64_t A190435_fphi(uint64_t k) {
    uint64_t s = A190435_isqrt((A190435_u128)5 * k * k);
    return (k + s) / 2;
}

static int A190435_val(uint64_t k) {
    uint64_t v = A190435_fphi(3 * k + 1) - 3 * A190435_fphi(k) - 1;
    return (int)v;
}

seq_t a(idx_t n) {
    uint64_t cnt = 0, k = 0;
    while (cnt < (uint64_t)n) {
        k++;
        if (A190435_val(k) == 3) cnt++;
    }
    return (seq_t)k;
}
