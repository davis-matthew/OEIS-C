/*
 * A180417  a(n) = (A000111(2^n) - 1) / 2^n.
 * https://oeis.org/A180417
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A000111(2^n) - 1) / 2^n, where A000111 = Euler up/down
 *            numbers (Seidel/Entringer boustrophedon: E(0,0)=1, E(k,0)=0,
 *            E(k,j)=E(k,j-1)+E(k-1,k-j), A000111(k)=E(k,k))
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 3, u64 n <= 4, u128 n <= 5,
 *            big any n
 * Validated: full, pass, 9 terms through n = 8 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t m, k, j;
    seq_t *prev, *cur, *t;
    seq_t e;
    idx_t i;
    if (n > 20) return 0;
    m = (size_t)1 << (unsigned)n;
    prev = mem_new(seq_t, m + 1);
    cur = mem_new(seq_t, m + 1);
    prev[0] = 1;
    for (k = 1; k <= m; k++) {
        cur[0] = 0;
        for (j = 1; j <= k; j++) {
            cur[j] = cur[j - 1] + prev[k - j];
        }
        t = prev; prev = cur; cur = t;
    }
    e = prev[m];
    mem_free(prev);
    mem_free(cur);
    e = e - 1;
    for (i = 0; i < n; i++) e = e / 2;
    return e;
}
