/*
 * A158781  Triangle: A060187 with interspersed zeros.
 * https://oeis.org/A158781
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf, less
 * Formula:   a(n) = 0 if n-r^2 is odd, else T(r+1, (n-r^2)/2 + 1), where r =
 *            floor(sqrt(n)) and T is A060187: T(m,1)=T(m,m)=1, T(m,k) =
 *            (2m-2k+1)*T(m-1,k-1) + (2k-1)*T(m-1,k)
 * Range:     u8 n <= 28, u16 n <= 54, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 70 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = (idx_t)sqrt((double)n);
    while (r * r > n) --r;
    while ((r + 1) * (r + 1) <= n) ++r;
    idx_t pos = n - r * r;
    if (pos & 1) return 0;
    idx_t k = pos / 2 + 1;
    idx_t m = r + 1;

    seq_t *t = mem_new(seq_t, m + 2);
    t[1] = 1;
    for (idx_t i = 2; i <= m; ++i) {
        t[i] = 1;
        for (idx_t j = i - 1; j >= 2; --j) {
            t[j] = (seq_t)(2 * i - 2 * j + 1) * t[j - 1] + (seq_t)(2 * j - 1) * t[j];
        }
    }
    seq_t res = t[k];
    mem_free(t);
    return res;
}
