/*
 * A337995  T(n, k) = A337994(n, k) / A099398(n). Triangle read by rows, for 0
 *          <= k <= n.
 * https://oeis.org/A337995
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A337994(n,k)/A099398(n), A337994(n,k) =
 *            k*(k+1)*(2k+1)*Catalan(n)/(n+2) for n,k>0, T(0,0)=1; read by
 *            rows, 0<=k<=n
 * Range:     u8 n <= 18, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   catalan, gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/catalan.h"
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t k = n - r * (r + 1) / 2;

    if (r == 0)
        return (seq_t)1;
    if (k == 0)
        return (seq_t)0;

    seq_t C = catalan(r);
    seq_t r2 = (seq_t)r + 2;
    seq_t g = gcd(C, r2);
    C /= g;
    seq_t d = r2 / g;

    seq_t ks = (seq_t)k;
    seq_t s = ks * (ks + 1) * (2 * ks + 1);
    seq_t q = s / d;

    /* A099398(r) = C with up to 2r-1 factors of 2 removed; ratio is 2^c */
    idx_t lim = 2 * r - 1;
    idx_t c = 0;
    seq_t t = C;
    while (c < lim && (t & 1) == 0)
    {
        t >>= 1;
        c++;
    }
    return q << (int)c;
}
