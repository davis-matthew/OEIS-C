/*
 * A080914  A080900 sorted and duplicates removed.
 * https://oeis.org/A080914
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest distinct value of A080900, where A080900
 *            has a(1)=1 and a(k)=a(k-1)-2 if k already occurs in the
 *            sequence, else a(k-1)+5; computed by generating terms and
 *            marking values
 * Range:     u8 n <= 57, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t N = (uint64_t)n;
    uint64_t M = 10 * N + 200;           /* number of A080900 terms generated */
    uint64_t V = 5 * M + 16;             /* upper bound on values */
    unsigned char *mark = (unsigned char *)calloc((size_t)V, 1);
    if (!mark) return 0;
    uint64_t prev = 1;
    mark[1] = 1;
    for (uint64_t k = 2; k <= M; ++k) {
        if (mark[k]) prev -= 2;
        else prev += 5;
        mark[prev] = 1;
    }
    uint64_t cnt = 0, res = 0;
    for (uint64_t v = 0; v < V; ++v) {
        if (mark[v]) {
            if (++cnt == N) { res = v; break; }
        }
    }
    free(mark);
    return (seq_t)res;
}
