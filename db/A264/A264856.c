/*
 * A264856  Index of first row of triangle A125605 containing n.
 * https://oeis.org/A264856
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least r >= 0 such that n appears in row r of A125605,
 *            where T(r,0)=T(r,r)=1 and T(r,k) =
 *            (T(r-1,k-1)+T(r-1,k))/gcd(T(r-1,k-1),T(r-1,k)); found by
 *            incremental row search
 * Range:     u8 n <= 1, u16 n <= 1, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

#define A264856_M ((size_t)1 << 20)

static seq_t *A264856_cur = NULL;
static unsigned char *A264856_ok = NULL;
static size_t A264856_cap = 0;
static size_t A264856_row = 0;      /* index of the current row */
static bool A264856_init = false;
static uint32_t *A264856_first = NULL; /* row+1, 0 = unknown */

static void A264856_record(size_t r)
{
    for (size_t k = 0; k <= r; ++k) {
        if (!A264856_ok[k]) continue;
        seq_t v = A264856_cur[k];
        if (v < (seq_t)A264856_M) {
            size_t i = (size_t)(long long)v;
            if (A264856_first[i] == 0) A264856_first[i] = (uint32_t)(r + 1);
        }
    }
}

static void A264856_step(void)
{
    size_t r = A264856_row + 1;
    if (r + 1 > A264856_cap) {
        size_t nc = A264856_cap ? A264856_cap * 2 : 64;
        while (nc < r + 1) nc *= 2;
        A264856_cur = mem_resize(seq_t, A264856_cur, nc);
        unsigned char *t = (unsigned char *)realloc(A264856_ok, nc);
        if (!t) abort();
        A264856_ok = t;
        A264856_cap = nc;
    }
    A264856_cur[r] = 1;
    A264856_ok[r] = 1;
    for (size_t k = r - 1; k >= 1; --k) {
        unsigned char ok = A264856_ok[k - 1] && A264856_ok[k];
        seq_t val = 0;
        if (ok) {
            seq_t l = A264856_cur[k - 1];
            seq_t rr = A264856_cur[k];
            seq_t g = gcd(l, rr);
            seq_t x = l / g;
            seq_t y = rr / g;
            seq_t s = x + y;
            if (s < x) ok = 0; else val = s;
        }
        A264856_cur[k] = val;
        A264856_ok[k] = ok;
    }
    A264856_cur[0] = 1;
    A264856_ok[0] = 1;
    A264856_row = r;
    A264856_record(r);
}

seq_t a(idx_t n)
{
    if (!A264856_init) {
        A264856_first = (uint32_t *)calloc(A264856_M, sizeof(uint32_t));
        if (!A264856_first) abort();
        A264856_cap = 64;
        A264856_cur = mem_new(seq_t, A264856_cap);
        A264856_ok = (unsigned char *)calloc(A264856_cap, 1);
        if (!A264856_ok) abort();
        A264856_cur[0] = 1;
        A264856_ok[0] = 1;
        A264856_row = 0;
        A264856_init = true;
        A264856_record(0);
    }
    if (n >= (idx_t)A264856_M) return 0;
    while (A264856_first[(size_t)n] == 0 && A264856_row < 100000)
        A264856_step();
    if (A264856_first[(size_t)n] == 0) return 0;
    return (seq_t)(A264856_first[(size_t)n] - 1);
}
