/*
 * A009561  Index of central binomial coefficient C(2n,n) within A006987.
 * https://oeis.org/A009561
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   search, not a closed form: a(n) = number of distinct values
 *            C(m,k), 2 <= k <= m-2, that are <= C(2n,n). Count the triangular
 *            numbers C(m,2), m >= 4, directly; list C(m,k) for 3 <= k <= m/2
 *            up to C(2n,n), sort it, and count the distinct values that are
 *            not triangular
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 29, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 29 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

typedef unsigned __int128 A009561_u128;

static A009561_u128 A009561_isqrt(A009561_u128 x)
{
    A009561_u128 r, y;
    if (x < 2) return x;
    /* start from a power of two above sqrt(x) */
    r = 1;
    {
        A009561_u128 t = x;
        while (t > 0) { t >>= 2; r <<= 1; }
    }
    for (;;) {
        y = (r + x / r) >> 1;
        if (y >= r) break;
        r = y;
    }
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static bool A009561_is_tri(A009561_u128 v)
{
    A009561_u128 d = 8 * v + 1;
    A009561_u128 r = A009561_isqrt(d);
    return r * r == d;
}

static int A009561_cmp(const void *pa, const void *pb)
{
    A009561_u128 x = *(const A009561_u128 *)pa;
    A009561_u128 y = *(const A009561_u128 *)pb;
    return (x > y) - (x < y);
}

seq_t a(idx_t n)
{
    A009561_u128 N = 1, m, s, total, c, k, prev;
    idx_t i;
    size_t cap = 1024, cnt = 0, j;
    A009561_u128 *e;
    bool have = false;

    /* N = C(2n,n) */
    for (i = 1; i <= n; i++)
        N = N * (A009561_u128)(n + i) / (A009561_u128)i;

    /* triangular numbers C(m,2) <= N with m >= 4: m = 4 .. s+1 */
    s = (A009561_isqrt(8 * N + 1) - 1) / 2;
    total = (s >= 3) ? s - 2 : 0;

    e = (A009561_u128 *)malloc(cap * sizeof(A009561_u128));
    for (m = 6;; m++) {
        if (m * (m - 1) * (m - 2) / 6 > N) break;
        c = m * (m - 1) / 2;
        for (k = 3; 2 * k <= m; k++) {
            c = c * (m - k + 1) / k;
            if (c > N) break;
            if (cnt >= cap) {
                cap *= 2;
                e = (A009561_u128 *)realloc(e, cap * sizeof(A009561_u128));
            }
            e[cnt++] = c;
        }
    }
    qsort(e, cnt, sizeof(A009561_u128), A009561_cmp);

    prev = 0;
    for (j = 0; j < cnt; j++) {
        if (have && e[j] == prev) continue;
        have = true;
        prev = e[j];
        if (A009561_is_tri(prev)) continue; /* already counted */
        total++;
    }
    free(e);
    return (seq_t)(uint64_t)total;
}
