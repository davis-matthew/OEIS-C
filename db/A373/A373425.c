/*
 * A373425  a(n) = A000111(n) * A000262(n). Row sums of A373426.
 * https://oeis.org/A373425
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000111(n) * A000262(n), where A000111 is the Euler
 *            up/down number (Entringer/Seidel boustrophedon: E(0,0)=1,
 *            E(k,0)=0, E(k,j)=E(k,j-1)+E(k-1,k-j), a(n)=E(n,n)) and
 *            A000262(n) = (2n-1)*A000262(n-1) - (n-1)(n-2)*A000262(n-2),
 *            A000262(0)=A000262(1)=1
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 8, u64 n <= 13, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A000111_a(idx_t n)
{
    size_t N = (size_t)n, k, j;
    seq_t *prev = mem_new(seq_t, N + 2);
    seq_t *cur = mem_new(seq_t, N + 2);
    seq_t *t;
    seq_t res;
    prev[0] = 1;
    for (k = 1; k <= N; k++) {
        cur[0] = 0;
        for (j = 1; j <= k; j++) {
            cur[j] = cur[j - 1];
            cur[j] += prev[k - j];
        }
        t = prev; prev = cur; cur = t;
    }
    res = prev[N];
    mem_free(prev);
    mem_free(cur);
    return res;
}

static seq_t A000262_a(idx_t n)
{
    seq_t p = 1, c = 1;
    idx_t k;
    if (n < 2)
        return (seq_t)1;
    for (k = 2; k <= n; k++) {
        seq_t t = (seq_t)(2 * k - 1) * c;
        seq_t u = (seq_t)((k - 1) * (k - 2)) * p;
        seq_t nx = t - u;
        p = c;
        c = nx;
    }
    return c;
}

seq_t a(idx_t n)
{
    return A000111_a(n) * A000262_a(n);
}
