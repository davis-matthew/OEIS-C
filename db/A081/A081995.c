/*
 * A081995  Diagonal of triangle A081994.
 * https://oeis.org/A081995
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n), the diagonal of triangle A081994, built by greedy
 *            search: each entry is the smallest unused number coprime to the
 *            earlier entries in its row and column
 * Range:     u8 n <= 13, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

static uint64_t *A081995_T = NULL;
static size_t A081995_Tcap = 0;
static size_t A081995_Tlen = 0;
static idx_t A081995_rows = 0;

static uint32_t *A081995_spf = NULL;
static uint8_t *A081995_usedb = NULL;
static uint8_t *A081995_forb = NULL;
static size_t A081995_lim = 0;
static uint64_t A081995_lo = 1;

static void A081995_grow(size_t newlim)
{
    size_t i, j;
    uint32_t *spf = (uint32_t *)malloc(newlim * sizeof(uint32_t));
    uint8_t *ub = (uint8_t *)calloc(newlim, 1);
    uint8_t *fb = (uint8_t *)calloc(newlim, 1);
    for (i = 0; i < newlim; ++i) spf[i] = 0;
    for (i = 2; i < newlim; ++i)
    {
        if (spf[i] == 0)
        {
            spf[i] = (uint32_t)i;
            if ((uint64_t)i * i < newlim)
                for (j = i * i; j < newlim; j += i)
                    if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    if (A081995_usedb) memcpy(ub, A081995_usedb, A081995_lim);
    free(A081995_spf);
    free(A081995_usedb);
    free(A081995_forb);
    A081995_spf = spf;
    A081995_usedb = ub;
    A081995_forb = fb;
    A081995_lim = newlim;
}

static void A081995_mark(uint64_t v, uint8_t val)
{
    while (v > 1)
    {
        uint32_t p = A081995_spf[v];
        A081995_forb[p] = val;
        while (v % p == 0) v /= p;
    }
}

static void A081995_set_marks(idx_t r, idx_t c, uint8_t val)
{
    size_t row_off = (size_t)((r - 1) * r / 2);
    idx_t j, i;
    for (j = 1; j < c; ++j) A081995_mark(A081995_T[row_off + (j - 1)], val);
    for (i = c; i < r; ++i)
    {
        size_t off = (size_t)((i - 1) * i / 2);
        A081995_mark(A081995_T[off + (c - 1)], val);
    }
}

static bool A081995_ok(uint64_t v)
{
    while (v > 1)
    {
        uint32_t p = A081995_spf[v];
        if (A081995_forb[p]) return false;
        while (v % p == 0) v /= p;
    }
    return true;
}

static uint64_t A081995_find(idx_t r, idx_t c)
{
    uint64_t cand;
    A081995_set_marks(r, c, 1);
    for (cand = A081995_lo;; ++cand)
    {
        if (cand >= A081995_lim)
        {
            A081995_set_marks(r, c, 0);
            A081995_grow(A081995_lim * 2);
            A081995_set_marks(r, c, 1);
        }
        if (A081995_usedb[cand]) continue;
        if (A081995_ok(cand)) break;
    }
    A081995_set_marks(r, c, 0);
    return cand;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A081995_lim == 0) A081995_grow(1 << 16);
    while (A081995_rows < n)
    {
        idx_t c;
        ++A081995_rows;
        for (c = 1; c <= A081995_rows; ++c)
        {
            uint64_t v = A081995_find(A081995_rows, c);
            if (A081995_Tlen + 1 > A081995_Tcap)
            {
                size_t nc = A081995_Tcap ? A081995_Tcap * 2 : 1024;
                A081995_T = (uint64_t *)realloc(A081995_T, nc * sizeof(uint64_t));
                A081995_Tcap = nc;
            }
            A081995_T[A081995_Tlen++] = v;
            A081995_usedb[v] = 1;
            while (A081995_lo < A081995_lim && A081995_usedb[A081995_lo]) ++A081995_lo;
        }
    }
    return (seq_t)A081995_T[(size_t)(n * (n + 1) / 2 - 1)];
}
