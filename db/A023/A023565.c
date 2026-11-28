/*
 * A023565  Convolution of A023531 and A023533.
 * https://oeis.org/A023565
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..n} A023533(j) * A023531(n-j+1), i.e. the number
 *            of tetrahedral j = m(m+1)(m+2)/6 >= 1 with j <= n such that
 *            n-j+1 = r(r+3)/2 for some integer r >= 0
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

/* A023531(k): 1 if k = r(r+3)/2 for some r >= 0, i.e. 8k+9 is an odd square >= 9 */
static int A023565_is_A023531(unsigned __int128 k)
{
    unsigned __int128 d = 8 * k + 9;
    unsigned __int128 s = isqrt_u128(d);
    if (s * s != d) return 0;
    if (s < 3) return 0;
    return ((s - 3) & 1) == 0;
}

seq_t a(idx_t n)
{
    unsigned __int128 N = (unsigned __int128)n;
    unsigned long long cnt = 0;
    for (unsigned __int128 m = 1;; m++) {
        unsigned __int128 j = m * (m + 1) * (m + 2) / 6;  /* tetrahedral, A023533(j)=1 */
        if (j > N) break;
        if (A023565_is_A023531(N - j + 1)) cnt++;
    }
    return (seq_t)cnt;
}
