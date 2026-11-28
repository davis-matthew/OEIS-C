/*
 * A180419  a(n) = (A000111(2*p) - 1)/(2*p), where p = A000040(n) = prime(n).
 * https://oeis.org/A180419
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A000111(2*p) - 1)/(2*p), p = prime(n); A000111 via
 *            Seidel's boustrophedon: E(0,0)=1, E(k,0)=0,
 *            E(k,j)=E(k,j-1)+E(k-1,k-j), A000111(k)=E(k,k)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 4, u64 n <= 5, u128 n <= 8,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static uint64_t a180419_prime(idx_t n)
{
    uint64_t c = 0, x = 1, d;
    while (c < (uint64_t)n) {
        int ok = 1;
        x++;
        for (d = 2; d * d <= x; d++)
            if (x % d == 0) { ok = 0; break; }
        if (ok) c++;
    }
    return x;
}

seq_t a(idx_t n)
{
    uint64_t p = a180419_prime(n);
    size_t m = (size_t)(2 * p), k, j;
    seq_t *prev = mem_new(seq_t, m + 2);
    seq_t *cur = mem_new(seq_t, m + 2);
    seq_t *t;
    seq_t e, res;
    prev[0] = 1;
    for (k = 1; k <= m; k++) {
        cur[0] = 0;
        for (j = 1; j <= k; j++) {
            cur[j] = cur[j - 1];
            cur[j] += prev[k - j];
        }
        t = prev; prev = cur; cur = t;
    }
    e = prev[m];
    res = (e - 1) / (seq_t)(2 * p);
    mem_free(prev);
    mem_free(cur);
    return res;
}
