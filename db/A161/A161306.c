/*
 * A161306  Number of partitions of n into Somos-4 sequence numbers A006720.
 * https://oeis.org/A161306
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of partitions of n into parts from the Somos-4
 *            numbers A006720 (a(0)=a(1)=a(2)=a(3)=1, a(k) = (a(k-1)*a(k-3) +
 *            a(k-2)^2)/a(k-4)); computed by a coin-change DP
 * Range:     u8 n <= 32, u16 n <= 169, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    seq_t *p = mem_new(seq_t, (size_t)n + 1);
    p[0] = (seq_t)1;
    idx_t s;
    unsigned __int128 u0 = 1, u1 = 1, u2 = 1, u3 = 1;
    /* part 1 first */
    for (idx_t j = 1; j <= n; j++) p[j] += p[j - 1];
    for (;;) {
        unsigned __int128 num = u3 * u1 + u2 * u2;
        unsigned __int128 t = num / u0;
        u0 = u1; u1 = u2; u2 = u3; u3 = t;
        if (t > (unsigned __int128)n) break;
        s = (idx_t)t;
        for (idx_t j = s; j <= n; j++) p[j] += p[j - s];
    }
    seq_t r = p[n];
    mem_free(p);
    return r;
}
