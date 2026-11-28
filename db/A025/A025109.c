/*
 * A025109  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n-k+1), where k =
 *          floor(n/2), s = (F(2), F(3), F(4), ...), t = A023533.
 * https://oeis.org/A025109
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..floor(n/2)} Fibonacci(k+1)*A023533(n-k+1), with
 *            A023533(j)=1 iff j is a tetrahedral number m(m+1)(m+2)/6
 * Range:     u8 n <= 31, u16 n <= 57, u32 n <= 101, u64 n <= 211,
 *            u128 n <= 404, big any n
 * Validated: full, pass, 4999 terms through n = 5000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t K = n / 2;
    seq_t *f = mem_new(seq_t, (size_t)K + 3);
    f[0] = 0;
    f[1] = 1;
    for (idx_t i = 2; i <= K + 1; i++) {
        f[i] = f[i - 1] + f[i - 2];
    }
    seq_t total = 0;
    for (uint64_t m = 0;; m++) {
        unsigned __int128 T = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (T > (unsigned __int128)n) break;
        idx_t k = n + 1 - (idx_t)T;
        if (k >= 1 && k <= K) {
            total += f[k + 1];
        }
    }
    mem_free(f);
    return total;
}
