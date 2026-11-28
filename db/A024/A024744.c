/*
 * A024744  a(n) = s(n+3)/6, where s is A024743.
 * https://oeis.org/A024744
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(n+3)/6, s(k) = Sum_{i=1..floor((k+1)/4)}
 *            s(2*i-1)*s(k-2*i+1), s(1)=3, s(2)=1, s(3)=2
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 19, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n + 3;
    /* f[k] = s(k) for k<=3, s(k)/6 for k>=4 */
    seq_t *f = mem_new(seq_t, N + 1);
    f[1] = 3; f[2] = 1; f[3] = 2;
    for (size_t k = 4; k <= N; ++k) {
        seq_t sum = 0;
        size_t m = (k + 1) / 4;
        for (size_t i = 1; i <= m; ++i) {
            size_t x = 2 * i - 1;
            size_t y = k - 2 * i + 1;
            if (x <= 3 && y <= 3)
                sum += f[x] * f[y] / 6;
            else if (x <= 3)
                sum += f[x] * f[y];
            else if (y <= 3)
                sum += f[x] * f[y];
            else
                sum += (seq_t)6 * f[x] * f[y];
        }
        f[k] = sum;
    }
    seq_t r = f[N];
    mem_free(f);
    return r;
}
