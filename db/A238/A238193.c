/*
 * A238193  Position of first occurrence of (4^n - 1)/3 in A238192.
 * https://oeis.org/A238193
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = least m>1 whose Collatz trajectory passes through
 *            k=(4^n-1)/3 (then k->4^n->1, so A238192(m)=k); found by a
 *            bounded reverse-tree search from k (predecessors 2x and (x-1)/3
 *            when x==4 mod 6)
 * Range:     u8 none, u16 none, u32 n <= 11, u64 n <= 11, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 11 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A238193_best;
static seq_t A238193_lim;

static void A238193_visit(seq_t x)
{
    if (x < A238193_best) A238193_best = x;
    if (x <= A238193_lim / 2) A238193_visit(x * 2);
    if (x % 6 == 4) {
        seq_t y = (x - 1) / 3;
        if (y > 1) A238193_visit(y);
    }
}

seq_t a(idx_t n)
{
    seq_t p = 1;
    for (idx_t i = 0; i < n; i++) p = p * 4;
    seq_t k = (p - 1) / 3;
    A238193_best = k;
    A238193_lim = k * 65536;
    A238193_visit(k);
    return A238193_best;
}
