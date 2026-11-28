/*
 * A101741  4th row of A101646.
 * https://oeis.org/A101741
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 4*n - floor((n+1)/phi^2), phi=(1+sqrt(5))/2; i.e. T(4,n)
 *            in A101646
 * Range:     u8 n <= 59, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#if defined(__SIZEOF_INT128__)
typedef unsigned __int128 A101741_wide;
#else
typedef unsigned long long A101741_wide;
#endif

/* floor(m*phi) via rational approximation F46/F45 (exact for small m) */
static unsigned long long A101741_floor_phi(unsigned long long m)
{
    A101741_wide p = (A101741_wide)m * (A101741_wide)1836311903ULL;
    return (unsigned long long)(p / (A101741_wide)1134903170ULL);
}

seq_t a(idx_t n)
{
    unsigned long long m = (unsigned long long)n + 1;
    /* floor(m/phi^2) = 2m - 1 - floor(m*phi) */
    unsigned long long f = 2 * m - 1 - A101741_floor_phi(m);
    unsigned long long r = 4ULL * (unsigned long long)n - f;
    return (seq_t)r;
}
