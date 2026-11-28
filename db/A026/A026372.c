/*
 * A026372  a(n) = greatest k such that s(k) = n, where s = A026370.
 * https://oeis.org/A026372
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + 2*m + 1, where m = least k with A026370(k) = n. Each
 *            value v appears in A026370 first at position m(v), then exactly
 *            once more at position v + 2*m(v) + 1. These second positions
 *            strictly increase with v, so they never collide. The code
 *            generates the first-occurrence positions m(v) by s...
 * Range:     u8 n <= 53, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A026372_first = NULL; /* first[v] = first position of v in A026370 */
static size_t A026372_cap = 0;
static uint64_t A026372_have = 0;      /* values 1..have have a known first position */
static uint64_t A026372_pos = 1;       /* next position of A026370 to fill */
static uint64_t A026372_q = 1;         /* smallest value whose second occurrence is still pending */

static void A026372_extend(uint64_t n)
{
    while (A026372_have < n) {
        uint64_t p = A026372_pos;
        if (A026372_q <= A026372_have &&
            p == A026372_q + 2 * A026372_first[A026372_q] + 1) {
            /* second occurrence of q */
            A026372_q++;
        } else {
            /* new value appears for the first time */
            uint64_t v = A026372_have + 1;
            if ((size_t)v >= A026372_cap) {
                size_t nc = A026372_cap ? A026372_cap * 2 : 256;
                while (nc <= (size_t)v) nc *= 2;
                A026372_first = (uint64_t *)realloc(A026372_first, nc * sizeof(uint64_t));
                A026372_cap = nc;
            }
            A026372_first[v] = p;
            A026372_have = v;
        }
        A026372_pos = p + 1;
    }
}

seq_t a(idx_t n)
{
    A026372_extend((uint64_t)n);
    uint64_t m = A026372_first[n];
    return (seq_t)n + (seq_t)2 * (seq_t)m + 1;
}
