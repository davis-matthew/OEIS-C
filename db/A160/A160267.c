/*
 * A160267  Minimum of A122458(n) and A160266(n).
 * https://oeis.org/A160267
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min(A122458(n), A160266(n)): smallest k>=1 such that,
 *            with f(m) = odd part of 3m+1 iterated from m=2n+1, either
 *            f^k(2n+1) < 2n+1 or A006694((f^k(2n+1)-1)/2) < A006694(n);
 *            computed by direct iteration
 * Range:     u8 n <= 28, u16 n <= 638, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

/* number of cyclotomic cosets of 2 mod M (nonzero residues), M odd */
static uint64_t A160267_cosets(uint64_t M)
{
    if (M <= 1) return 0;
    unsigned char *vis = (unsigned char *)calloc((size_t)M, 1);
    uint64_t count = 0;
    for (uint64_t i = 1; i < M; i++) {
        if (!vis[i]) {
            count++;
            uint64_t c = i;
            do {
                vis[c] = 1;
                c = (c * 2) % M;
            } while (!vis[c]);
        }
    }
    free(vis);
    return count;
}

seq_t a(idx_t n)
{
    seq_t start = (seq_t)n * 2 + 1;
    uint64_t base = A160267_cosets((uint64_t)start);
    seq_t x = start;
    seq_t k = 0;
    for (;;) {
        seq_t t = 3 * x + 1;
        while ((t & 1) == 0) t >>= 1;
        x = t;
        k += 1;
        if (x < start) break;
        if (A160267_cosets((uint64_t)(long long)x) < base) break;
    }
    return k;
}
