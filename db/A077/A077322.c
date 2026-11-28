/*
 * A077322  Initial terms of rows of A077321.
 * https://oeis.org/A077322
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. A077321 is built greedily: row r holds the r smallest
 *            primes p == 1 (mod r) that no earlier row has used. a(n) is the
 *            first (smallest) prime in row n. A sieve is grown until all rows
 *            up to n fit inside it
 * Range:     u8 n <= 13, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a077322_cache = NULL;
static idx_t a077322_cached = 0;

static int a077322_build(idx_t N, uint64_t L, uint64_t *first)
{
    /* flags: bit0 = composite, bit1 = used */
    unsigned char *f = (unsigned char *)malloc((size_t)(L + 1));
    if (!f) return 0;
    memset(f, 0, (size_t)(L + 1));
    f[0] = f[1] = 1;
    for (uint64_t i = 2; i * i <= L; i++)
        if (!(f[i] & 1))
            for (uint64_t j = i * i; j <= L; j += i) f[j] |= 1;
    for (idx_t r = 1; r <= N; r++) {
        idx_t cnt = 0;
        for (uint64_t p = (uint64_t)r + 1; p <= L && cnt < r; p += r) {
            if (f[p] == 0) {
                f[p] |= 2;
                if (cnt == 0) first[r] = p;
                cnt++;
            }
        }
        if (cnt < r) { free(f); return 0; }
    }
    free(f);
    return 1;
}

seq_t a(idx_t n)
{
    if (n > a077322_cached) {
        idx_t N = n < 64 ? 64 : n;
        uint64_t *first = (uint64_t *)malloc((size_t)(N + 1) * sizeof(uint64_t));
        uint64_t L = 1u << 16;
        while (!a077322_build(N, L, first)) L *= 2;
        free(a077322_cache);
        a077322_cache = first;
        a077322_cached = N;
    }
    return (seq_t)a077322_cache[n];
}
