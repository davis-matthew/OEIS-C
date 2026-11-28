/*
 * A129100  Triangle T, read by rows, where column n of T = column 0 of
 *          T^(2^n) for n>0, such that column 0 (A129092) equals the row sums
 *          of the prior row, starting with T(0,0)=1.
 * https://oeis.org/A129100
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) read by rows; row j+1 = (row j) * M, where M(r,0)=1 and
 *            M(r,c)=T(r,c-1) for 1<=c<=r+1 (A129104); row 0 = [1]. a(n) =
 *            T(r,c) with n = r(r+1)/2 + c
 * Range:     u8 n <= 20, u16 n <= 36, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t k = 0;
    while ((k + 1) * (k + 2) / 2 <= n) k++;
    idx_t c = n - k * (k + 1) / 2;
    size_t w = (size_t)k + 1;
    seq_t *T = mem_new(seq_t, w * w);
    T[0] = (seq_t)1;
    for (size_t j = 0; j < (size_t)k; j++) {
        /* compute row j+1 from rows 0..j */
        for (size_t col = 0; col <= j + 1; col++) {
            seq_t s = 0;
            for (size_t r = 0; r <= j; r++) {
                if (col == 0) {
                    s += T[j * w + r];
                } else if (col - 1 <= r) {
                    s += T[j * w + r] * T[r * w + (col - 1)];
                }
            }
            T[(j + 1) * w + col] = s;
        }
    }
    seq_t res = T[(size_t)k * w + (size_t)c];
    mem_free(T);
    return res;
}
