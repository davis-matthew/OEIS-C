/*
 * A364795  a(n) is the number of different sets of integer angles (in
 *          degrees) of an n-gon.
 * https://oeis.org/A364795
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A008284((n-2)*180, n) = number of partitions of
 *            m=(n-2)*180-n into parts of size at most n (DP coin-change
 *            count)
 * Range:     u8 none, u16 n <= 3, u32 n <= 6, u64 n <= 11, u128 n <= 25,
 *            big any n
 * Validated: full, pass, 442 terms through n = 444 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t m = (N - 2) * 180 - N;
    seq_t *f = mem_new(seq_t, m + 1);
    f[0] = 1;
    for (size_t k = 1; k <= N && k <= m; ++k) {
        for (size_t j = k; j <= m; ++j) {
            f[j] += f[j - k];
        }
    }
    seq_t r = f[m];
    mem_free(f);
    return r;
}
