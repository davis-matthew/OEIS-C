/*
 * A026204  a(n) = (1/5)*s(n), where s(n) is the n-th multiple of 5 in
 *          A026166.
 * https://oeis.org/A026204
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(n)/5, where s(n) is the n-th multiple of 5 in A026166
 *            (A026166 is simulated directly; the prefix is doubled until n
 *            multiples are found)
 * Range:     u8 n <= 61, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t M = 64;
    for (;;) {
        uint64_t *arr = (uint64_t *)calloc((size_t)(2 * M + 16), sizeof(uint64_t));
        if (!arr) abort();
        arr[1] = 1;
        for (uint64_t m = 2; m <= M; ++m) {
            uint64_t h = (m - 1) / 2;
            uint64_t L = m - h, R = m + h;
            if (arr[L] == 0) arr[L] = m;
            else arr[R] = m;
        }
        uint64_t limit = M / 2 - 2;   /* positions certainly final */
        uint64_t cnt = 0;
        for (uint64_t p = 1; p <= limit; ++p) {
            if (arr[p] != 0 && arr[p] % 5 == 0) {
                ++cnt;
                if (cnt == (uint64_t)n) {
                    uint64_t v = arr[p] / 5;
                    free(arr);
                    return (seq_t)v;
                }
            }
        }
        free(arr);
        M *= 2;
    }
}
