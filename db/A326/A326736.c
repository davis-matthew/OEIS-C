/*
 * A326736  Numbers which converge to 3 under repeated application of the
 *          powertrain map of A133500.
 * https://oeis.org/A326736
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = n-th number k >= 1 whose repeated powertrain map
 *            (A133500) reaches 3; computed by search with memoization
 * Range:     u8 n <= 13, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

typedef unsigned __int128 oeis_u128_t;

static oeis_u128_t pt_pow(unsigned b, unsigned e)
{
    oeis_u128_t r = 1;
    while (e--) r *= b;
    return r;
}

static oeis_u128_t pt_map(oeis_u128_t x)
{
    unsigned rev[45];
    int d = 0;
    if (x == 0) return 0;
    while (x > 0) {
        rev[d++] = (unsigned)(x % 10);
        x /= 10;
    }
    oeis_u128_t res = 1;
    int i;
    for (i = 0; i + 1 < d; i += 2)
        res *= pt_pow(rev[d - 1 - i], rev[d - 2 - i]);
    if (d % 2 == 1)
        res *= rev[0];
    return res;
}

static bool reaches_three(uint64_t k)
{
    oeis_u128_t x = k;
    int it;
    for (it = 0; it < 300; it++) {
        if (x == 3) return true;
        oeis_u128_t y = pt_map(x);
        if (y == x) return false;
        x = y;
    }
    return false;
}

static uint64_t *terms_buf = 0;
static size_t terms_cnt = 0, terms_cap = 0;
static uint64_t next_cand = 1;

seq_t a(idx_t n)
{
    while (terms_cnt < (size_t)n) {
        if (reaches_three(next_cand)) {
            if (terms_cnt == terms_cap) {
                terms_cap = terms_cap ? terms_cap * 2 : 256;
                terms_buf = (uint64_t *)realloc(terms_buf, terms_cap * sizeof(uint64_t));
            }
            terms_buf[terms_cnt++] = next_cand;
        }
        next_cand++;
    }
    return (seq_t)terms_buf[n - 1];
}
