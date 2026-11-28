/*
 * A029642  Distinct odd numbers in the (1,2)-Pascal triangle A029635.
 * https://oeis.org/A029642
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th distinct odd value in order of first appearance when
 *            A029635 (Lucas triangle T(r,k)=T(r-1,k-1)+T(r-1,k), T(0,0)=2,
 *            T(r,0)=1) is read row by row; a(0)=1
 * Range:     u8 n <= 19, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 53 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A029642_found = 0;
static size_t A029642_cnt = 0;
static size_t A029642_cap = 0;
static seq_t *A029642_row = 0;
static size_t A029642_r = 0;
static bool A029642_started = false;

static void A029642_add(seq_t x)
{
    for (size_t i = 0; i < A029642_cnt; i++)
        if (A029642_found[i] == x) return;
    if (A029642_cnt == A029642_cap) {
        size_t nc = A029642_cap ? A029642_cap * 2 : 256;
        A029642_found = mem_resize(seq_t, A029642_found, nc);
        A029642_cap = nc;
    }
    A029642_found[A029642_cnt++] = x;
}

static void A029642_scan(void)
{
    for (size_t k = 0; k <= A029642_r; k++) {
        seq_t v = A029642_row[k];
        if ((v & 1) == 1) A029642_add(v);
    }
}

static void A029642_next_row(void)
{
    if (!A029642_started) {
        A029642_started = true;
        A029642_row = mem_new(seq_t, 1);
        A029642_row[0] = 2;
        A029642_r = 0;
        A029642_scan();
        return;
    }
    size_t r = A029642_r + 1;
    A029642_row = mem_resize(seq_t, A029642_row, r + 1);
    A029642_row[r] = 0;
    for (size_t k = r; k >= 1; k--)
        A029642_row[k] = A029642_row[k] + A029642_row[k - 1];
    A029642_row[0] = 1;
    A029642_r = r;
    A029642_scan();
}

seq_t a(idx_t n)
{
    size_t guard = 0;
    while (A029642_cnt <= (size_t)n) {
        A029642_next_row();
        if (++guard > 100000) return (seq_t)0;
    }
    return A029642_found[(size_t)n];
}
