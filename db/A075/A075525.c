/*
 * A075525  Triangle T(n,k) defined by Sum_{k=1..n} T(n,k)*u^k*t^n/n! =
 *          ((1+t)*(1+t^2)*(1+t^3)...)^u.
 * https://oeis.org/A075525
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=1..n} (n-1)!/(n-j)! * A000593(j) * T(n-j,k-1),
 *            T(0,0)=1, T(0,k>0)=0; a(n) is the flattened triangle read by
 *            rows
 * Range:     u8 n <= 15, u16 n <= 29, u32 n <= 78, u64 n <= 191,
 *            u128 n <= 530, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 1;
    while ((r * (r + 1)) / 2 < n) r++;
    idx_t k0 = n - (r * (r - 1)) / 2;
    idx_t W = r + 1;
    seq_t *T = mem_new(seq_t, W * W);
    seq_t *s = mem_new(seq_t, W + 1);
    idx_t i, m, j, k;
    for (i = 1; i <= r; i++) {
        uint64_t o = i;
        while ((o & 1) == 0) o >>= 1;
        uint64_t sum = 0, d;
        for (d = 1; d <= o; d += 2)
            if (o % d == 0) sum += d;
        s[i] = (seq_t)sum;
    }
    T[0] = 1;
    for (m = 1; m <= r; m++) {
        seq_t ff = 1;
        for (j = 1; j <= m; j++) {
            seq_t coef = ff * s[j];
            for (k = 1; k <= m - j + 1; k++) {
                T[m * W + k] += coef * T[(m - j) * W + (k - 1)];
            }
            ff *= (seq_t)(m - j);
        }
    }
    seq_t res = T[r * W + k0];
    mem_free(T);
    mem_free(s);
    return res;
}
