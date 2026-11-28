/*
 * A098669  Numbers of rows ending with ones in triangle A098666.
 * https://oeis.org/A098669
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m such that A098668(m) = T(m,m) = 1, where T is the
 *            triangle A098666 (generated row by row, in-place gcd reduction);
 *            a(1) = 1
 * Range:     u8 n <= 53, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t A098669_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static uint64_t *A098669_row = NULL;
static size_t A098669_cap = 0;
static uint64_t A098669_i = 0;
static uint64_t *A098669_found = NULL;
static size_t A098669_cnt = 0, A098669_fcap = 0;

static void A098669_push(uint64_t v)
{
    if (A098669_cnt == A098669_fcap) {
        size_t nc = A098669_fcap ? A098669_fcap * 2 : 64;
        A098669_found = (uint64_t *)realloc(A098669_found, nc * sizeof(uint64_t));
        A098669_fcap = nc;
    }
    A098669_found[A098669_cnt++] = v;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A098669_i == 0) {
        A098669_cap = 64;
        A098669_row = (uint64_t *)malloc(A098669_cap * sizeof(uint64_t));
        A098669_row[1] = 1;
        A098669_i = 1;
        A098669_push(1);
    }
    while (A098669_cnt < n) {
        uint64_t i = ++A098669_i;
        if (i + 1 > A098669_cap) {
            A098669_cap *= 2;
            A098669_row = (uint64_t *)realloc(A098669_row, A098669_cap * sizeof(uint64_t));
        }
        uint64_t x = i;
        for (uint64_t j = 1; j < i; ++j) {
            uint64_t g = A098669_gcd(A098669_row[j], x);
            A098669_row[j] /= g;
            x /= g;
        }
        A098669_row[i] = x;
        if (x == 1) A098669_push(i);
    }
    return (seq_t)A098669_found[n - 1];
}
