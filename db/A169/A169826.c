/*
 * A169826  Row sums of triangle A178568.
 * https://oeis.org/A169826
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} T(n-k+1, k), where T(r,1)=1,
 *            T(r,2m)=r*T(r,m), T(r,2m+1)=T(r,m)+T(r,m+1) (row sums of
 *            antidiagonals of A178568)
 * Range:     u8 n <= 10, u16 n <= 28, u32 n <= 97, u64 n <= 506,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A178568_val(seq_t r, idx_t k)
{
    int top = 63;
    while (top > 0 && !((k >> top) & 1)) top--;
    seq_t x = 1, y = r;               /* (T(m), T(m+1)) with m = 1 */
    for (int b = top - 1; b >= 0; b--) {
        seq_t s = x + y;
        if ((k >> b) & 1) {           /* m -> 2m+1 */
            x = s;
            y = r * y;
        } else {                      /* m -> 2m */
            y = s;
            x = r * x;
        }
    }
    return x;
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    if (n < 1) return sum;
    for (idx_t k = 1; k <= n; k++) {
        seq_t r = (seq_t)(n - k + 1);
        sum += A178568_val(r, k);
    }
    return sum;
}
