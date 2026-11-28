/*
 * A082819  First column of A082817.
 * https://oeis.org/A082819
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search/simulation. Row n of A082817 is the lexicographically
 *            earliest set of n distinct unused positive integers whose
 *            product is == -1 (mod n). Each row takes the n-1 smallest unused
 *            numbers coprime to n, then the smallest unused number that makes
 *            the product == -1 (mod n). a(n) is the smallest...
 * Range:     u8 n <= 24, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *used_tab = NULL;
static size_t used_cap = 0;
static uint64_t *first_col = NULL;
static size_t first_cap = 0;
static idx_t rows_done = 0;

static void ensure_used(uint64_t x)
{
    if (x < used_cap) return;
    size_t nc = used_cap ? used_cap : 1024;
    while (nc <= x) nc *= 2;
    unsigned char *p = (unsigned char *)realloc(used_tab, nc);
    memset(p + used_cap, 0, nc - used_cap);
    used_tab = p;
    used_cap = nc;
}

static int is_used(uint64_t x)
{
    ensure_used(x);
    return used_tab[x];
}

static void mark_used(uint64_t x)
{
    ensure_used(x);
    used_tab[x] = 1;
}

static uint64_t g64(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static void compute_row(uint64_t m)
{
    uint64_t x = 1, prod = 1 % m, first = 0, c, r, y;
    for (c = 0; c + 1 < m; c++) {
        while (is_used(x) || g64(x, m) != 1) x++;
        mark_used(x);
        if (c == 0) first = x;
        prod = (prod * (x % m)) % m;
        x++;
    }
    for (r = 0; r < m; r++)
        if ((prod * r) % m == (m - 1) % m) break;
    y = 1;
    while (is_used(y) || g64(y, m) != 1 || y % m != r) y++;
    mark_used(y);
    if (m == 1) first = y;

    if (m >= first_cap) {
        size_t nc = first_cap ? first_cap : 64;
        while (nc <= m) nc *= 2;
        first_col = (uint64_t *)realloc(first_col, nc * sizeof(uint64_t));
        first_cap = nc;
    }
    first_col[m] = first;
}

seq_t a(idx_t n)
{
    while (rows_done < n) {
        rows_done++;
        compute_row((uint64_t)rows_done);
    }
    return (seq_t)first_col[n];
}
