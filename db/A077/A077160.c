/*
 * A077160  Leading terms of rows of triangle in A077159.
 * https://oeis.org/A077160
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = first (smallest) term of row n of the triangle A077159,
 *            where row n holds the smallest n unused numbers coprime to n,
 *            with row 1 = {2}; computed by simulation
 * Range:     u8 n <= 24, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A077160_lead = NULL;      /* leading term of each row (index r-1) */
static size_t A077160_rows = 0;
static size_t A077160_rcap = 0;
static unsigned char *A077160_used = NULL;
static size_t A077160_ucap = 0;
static uint64_t A077160_low = 1;           /* smallest possibly-unused number */

static uint64_t A077160_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static void A077160_ensure_used(size_t n)
{
    if (A077160_ucap > n) return;
    size_t nc = A077160_ucap ? A077160_ucap : 1024;
    while (nc <= n) nc <<= 1;
    unsigned char *t = (unsigned char *)realloc(A077160_used, nc);
    if (!t) abort();
    for (size_t i = A077160_ucap; i < nc; ++i) t[i] = 0;
    A077160_used = t;
    A077160_ucap = nc;
}

static void A077160_gen(uint64_t n)
{
    if (A077160_rows >= n) return;
    if (A077160_rcap < n) {
        size_t nc = A077160_rcap ? A077160_rcap : 64;
        while (nc < n) nc <<= 1;
        uint64_t *t = (uint64_t *)realloc(A077160_lead, nc * sizeof(uint64_t));
        if (!t) abort();
        A077160_lead = t;
        A077160_rcap = nc;
    }
    if (A077160_rows == 0) {
        A077160_ensure_used(2);
        A077160_used[2] = 1;
        A077160_lead[0] = 2;
        A077160_rows = 1;
    }
    while (A077160_rows < n) {
        uint64_t r = (uint64_t)A077160_rows + 1;
        uint64_t placed = 0;
        uint64_t cand;
        bool first = true;
        A077160_ensure_used((size_t)A077160_low);
        while (A077160_used[A077160_low]) {
            ++A077160_low;
            A077160_ensure_used((size_t)A077160_low);
        }
        cand = A077160_low;
        while (placed < r) {
            A077160_ensure_used((size_t)cand);
            if (!A077160_used[cand] && A077160_gcd(cand, r) == 1) {
                A077160_used[cand] = 1;
                if (first) { A077160_lead[A077160_rows] = cand; first = false; }
                ++placed;
            }
            ++cand;
        }
        ++A077160_rows;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A077160_gen((uint64_t)n);
    return (seq_t)A077160_lead[(size_t)(n - 1)];
}
