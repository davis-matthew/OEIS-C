/*
 * A086868  a(n) = Floor(1/sin(A070752(n))).
 * https://oeis.org/A086868
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = floor(1/sin(A070752(n))), where A070752(n) is the n-th k
 *            with sin(k) > 0; sin is computed with fixed-point arithmetic
 *            (Taylor series, 1e-18 scale) after reducing k mod Pi
 * Range:     u8 n <= 95, u16 n <= 95, u32 n <= 95, u64 n <= 95, u128 n <= 95,
 *            big any n
 * Validated: partial, pass, 95 terms through n = 95 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned long long A070752_a(uint64_t n)
{
    const unsigned long long SCALE   = 1000000000000000000ULL;
    const unsigned long long PI_NUM  = 3141592653589793238ULL;
    const unsigned long long PI_INT  = PI_NUM / SCALE;
    const unsigned long long PI_FRAC = PI_NUM % SCALE;
    unsigned long long m = 0, floor_m = 0, rem = 0;
    uint64_t produced = 0;
    while (1) {
        unsigned long long start = floor_m + 1;
        unsigned long long new_floor = floor_m + PI_INT;
        unsigned long long new_rem = rem + PI_FRAC;
        if (new_rem >= SCALE) { new_floor += 1; new_rem -= SCALE; }
        unsigned long long end = new_floor;
        unsigned long long len = (end >= start) ? (end - start + 1) : 0;
        if ((m & 1ULL) == 0) {
            if (produced + len >= n) {
                return start + (n - produced - 1);
            }
            produced += len;
        }
        floor_m = new_floor;
        rem = new_rem;
        ++m;
    }
}

seq_t a(idx_t n)
{
    typedef unsigned __int128 u128;
    typedef __int128 i128;
    const u128 E20 = (u128)100000000000000000ULL * (u128)1000ULL;                     /* 1e20 */
    const u128 P20 = (u128)314159265358979ULL * (u128)1000000ULL + (u128)323846ULL;  /* floor(pi*1e20) */
    const i128 S = (i128)1000000000000000000LL;                                       /* 1e18 */
    if (n == 0) return 0;
    unsigned long long k = A070752_a((uint64_t)n);
    u128 ks = (u128)k * E20;            /* k * 1e20 */
    u128 q = ks / P20;
    u128 r = ks - q * P20;              /* k mod pi, scaled by 1e20 */
    if (r * 2 > P20) r = P20 - r;       /* sin(x) = sin(pi - x) */
    i128 x = (i128)(r / 100);           /* scaled by 1e18, in [0, pi/2] */

    /* Taylor series for sin(x/S)*S */
    i128 x2 = x * x / S;
    i128 term = x, sum = x;
    for (int i = 1; i <= 16; i++) {
        term = term * x2 / S / (i128)((2 * i) * (2 * i + 1));
        if (term == 0) break;
        if (i & 1) sum -= term; else sum += term;
    }
    if (sum <= 0) return 0;
    i128 res = S / sum;                 /* floor(1/sin) */
    return (seq_t)(unsigned long long)res;
}
