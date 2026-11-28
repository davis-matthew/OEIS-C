/*
 * A082004  First column of array in A082002.
 * https://oeis.org/A082004
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- fill the square array of A082002 by antidiagonals
 *            (alternating direction), each entry the smallest unused number
 *            sharing a factor with every earlier entry (other than 1) in its
 *            row and column; a(n) = T(n,1)
 * Range:     u8 n <= 24, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

static uint64_t *A082004_col = NULL;   /* A082004_col[k] = T(k,1), k>=1 */
static size_t A082004_coln = 0;

static uint64_t A082004_gcd64(uint64_t x, uint64_t y)
{
    while (y) { uint64_t r = x % y; x = y; y = r; }
    return x;
}

static void A082004_ensure(size_t *cap, uint8_t **used, size_t val)
{
    if (val < *cap) return;
    size_t nc = *cap ? *cap : 1024;
    while (val >= nc) nc <<= 1;
    uint8_t *t = (uint8_t *)realloc(*used, nc);
    if (!t) abort();
    memset(t + *cap, 0, nc - *cap);
    *used = t;
    *cap = nc;
}

static void A082004_compute(size_t N)
{
    size_t w = N + 2;
    uint64_t *t = (uint64_t *)calloc(w * w, sizeof(uint64_t));
    uint64_t *cons = (uint64_t *)malloc((2 * N + 4) * sizeof(uint64_t));
    if (!t || !cons) abort();
    size_t cap = 0;
    uint8_t *used = NULL;
    A082004_ensure(&cap, &used, 1);
    used[1] = 1;
    t[1 * w + 1] = 1;

    for (size_t d = 2; d <= N; ++d) {
        for (size_t s = 1; s <= d; ++s) {
            size_t i = (d % 2 == 0) ? s : (d - s + 1);
            size_t j = d - i + 1;
            size_t nc = 0;
            uint64_t minv = 0;
            for (size_t k = 1; k < j; ++k) {
                uint64_t v = t[i * w + k];
                if (v > 1) { cons[nc++] = v; if (!minv || v < minv) minv = v; }
            }
            for (size_t r = 1; r < i; ++r) {
                uint64_t v = t[r * w + j];
                if (v > 1) { cons[nc++] = v; if (!minv || v < minv) minv = v; }
            }
            /* distinct primes of the smallest constraint: a quick filter */
            uint64_t pr[16];
            int np = 0;
            if (minv) {
                uint64_t m = minv;
                for (uint64_t p = 2; p * p <= m; ++p) {
                    if (m % p == 0) {
                        pr[np++] = p;
                        while (m % p == 0) m /= p;
                    }
                }
                if (m > 1) pr[np++] = m;
            }
            uint64_t c = 2;
            for (;; ++c) {
                A082004_ensure(&cap, &used, (size_t)c);
                if (used[c]) continue;
                if (np > 0) {
                    bool hit = false;
                    for (int q = 0; q < np; ++q)
                        if (c % pr[q] == 0) { hit = true; break; }
                    if (!hit) continue;
                }
                bool ok = true;
                for (size_t q = 0; q < nc; ++q)
                    if (A082004_gcd64(c, cons[q]) == 1) { ok = false; break; }
                if (ok) break;
            }
            t[i * w + j] = c;
            used[c] = 1;
        }
    }

    uint64_t *col = (uint64_t *)realloc(A082004_col, (N + 1) * sizeof(uint64_t));
    if (!col) abort();
    for (size_t k = 1; k <= N; ++k) col[k] = t[k * w + 1];
    col[0] = 0;
    A082004_col = col;
    A082004_coln = N;
    free(t);
    free(cons);
    free(used);
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    size_t N = (size_t)n;
    if (N > A082004_coln) A082004_compute(N);
    return (seq_t)A082004_col[N];
}
