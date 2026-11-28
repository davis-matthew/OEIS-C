/*
 * A030605  Position of n-th 0 in A030604 (previous version).
 * https://oeis.org/A030605
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A333908(n+1) - 1, where A333908(k) is the 0-indexed
 *            position of the k-th 0 in the base-6 concatenation of Fibonacci
 *            numbers (found by scanning digits with a base-6 bignum
 *            Fibonacci)
 * Range:     u8 n <= 35, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static unsigned char *A030605_fa = NULL, *A030605_fb = NULL;
static size_t A030605_la = 0, A030605_lb = 0, A030605_cap = 0;
static uint64_t *A030605_z = NULL;
static size_t A030605_zn = 0, A030605_zc = 0;
static uint64_t A030605_pos = 0;
static bool A030605_init = false;

static void A030605_grow(size_t need)
{
    if (need <= A030605_cap) return;
    size_t nc = A030605_cap ? A030605_cap * 2 : 64;
    while (nc < need) nc *= 2;
    A030605_fa = (unsigned char *)realloc(A030605_fa, nc);
    A030605_fb = (unsigned char *)realloc(A030605_fb, nc);
    A030605_cap = nc;
}

static void A030605_step(void)
{
    for (size_t i = A030605_la; i > 0; i--) {
        if (A030605_fa[i - 1] == 0) {
            if (A030605_zn == A030605_zc) {
                size_t nc = A030605_zc ? A030605_zc * 2 : 64;
                A030605_z = (uint64_t *)realloc(A030605_z, nc * sizeof(uint64_t));
                A030605_zc = nc;
            }
            A030605_z[A030605_zn++] = A030605_pos;
        }
        A030605_pos++;
    }
    size_t m = A030605_la > A030605_lb ? A030605_la : A030605_lb;
    A030605_grow(m + 2);
    unsigned carry = 0;
    for (size_t i = 0; i < m; i++) {
        unsigned s = carry;
        if (i < A030605_la) s += A030605_fa[i];
        if (i < A030605_lb) s += A030605_fb[i];
        A030605_fa[i] = (unsigned char)(s % 6);
        carry = s / 6;
    }
    size_t ln = m;
    if (carry) A030605_fa[ln++] = (unsigned char)carry;
    unsigned char *t = A030605_fa; A030605_fa = A030605_fb; A030605_fb = t;
    A030605_la = A030605_lb;
    A030605_lb = ln;
}

seq_t a(idx_t n)
{
    if (!A030605_init) {
        A030605_init = true;
        A030605_grow(64);
        A030605_fa[0] = 0; A030605_la = 1;
        A030605_fb[0] = 1; A030605_lb = 1;
    }
    while ((uint64_t)A030605_zn < (uint64_t)n + 1)
        A030605_step();
    return (seq_t)A030605_z[(size_t)n] - 1;
}
