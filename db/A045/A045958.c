/*
 * A045958  Numbers k in A045954 such that k+1 is prime.
 * https://oeis.org/A045958
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve. Run the Even-Lucky sieve (A045954) over the first m even
 *            numbers, using a Fenwick tree to find and delete by rank. Then
 *            keep the survivors k for which k+1 is prime (checked with a
 *            sieve of Eratosthenes). If fewer than n terms are found, double
 *            m and repeat
 * Range:     u8 n <= 24, u16 n <= 1300, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A045958_cache = NULL;
static size_t A045958_cnt = 0;

static size_t A045958_find(const uint32_t *tree, size_t m, int lg, size_t r)
{
    size_t pos = 0;
    for (int b = lg; b >= 0; --b) {
        size_t nx = pos + ((size_t)1 << b);
        if (nx <= m && tree[nx] < r) {
            pos = nx;
            r -= tree[nx];
        }
    }
    return pos + 1; /* 1-based */
}

static void A045958_del(uint32_t *tree, size_t m, size_t p)
{
    while (p <= m) {
        tree[p] -= 1;
        p += p & (~p + 1);
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t need = (size_t)n;
    if (need <= A045958_cnt) return (seq_t)A045958_cache[need - 1];

    size_t m = 4096;
    while (1) {
        uint32_t *tree = (uint32_t *)malloc((m + 1) * sizeof(uint32_t));
        unsigned char *alive = (unsigned char *)malloc(m + 1);
        int lg = 0;
        while (((size_t)1 << (lg + 1)) <= m) ++lg;
        for (size_t i = 0; i <= m; ++i) { tree[i] = 0; alive[i] = 1; }
        for (size_t i = 1; i <= m; ++i) {
            tree[i] += 1;
            size_t j = i + (i & (~i + 1));
            if (j <= m) tree[j] += tree[i];
        }
        size_t len = m;
        size_t idx = 1; /* 0-based rank of the current step element */
        while (idx < len) {
            size_t p = A045958_find(tree, m, lg, idx + 1);
            size_t step = 2 * p;
            if (step > len) break;
            size_t r = (len / step) * step;
            size_t removed = 0;
            while (r >= step) {
                size_t q = A045958_find(tree, m, lg, r);
                alive[q] = 0;
                A045958_del(tree, m, q);
                ++removed;
                r -= step;
            }
            len -= removed;
            ++idx;
        }
        free(tree);

        /* prime sieve up to 2m+1 */
        size_t lim = 2 * m + 2;
        unsigned char *comp = (unsigned char *)calloc(lim + 1, 1);
        comp[0] = comp[1] = 1;
        for (size_t i = 2; i * i <= lim; ++i)
            if (!comp[i])
                for (size_t j = i * i; j <= lim; j += i) comp[j] = 1;

        size_t cnt = 0;
        for (size_t p = 1; p <= m; ++p)
            if (alive[p] && !comp[2 * p + 1]) ++cnt;

        if (cnt >= need) {
            uint64_t *res = (uint64_t *)malloc(cnt * sizeof(uint64_t));
            size_t c = 0;
            for (size_t p = 1; p <= m; ++p)
                if (alive[p] && !comp[2 * p + 1]) res[c++] = (uint64_t)(2 * p);
            free(alive);
            free(comp);
            free(A045958_cache);
            A045958_cache = res;
            A045958_cnt = cnt;
            return (seq_t)res[need - 1];
        }
        free(alive);
        free(comp);
        m <<= 1;
    }
}
