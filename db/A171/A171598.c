/*
 * A171598  Record values of A175047.
 * https://oeis.org/A171598
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th strict left-to-right record value of A175047, where
 *            A175047(1)=1, A175047(m) = 2*(1+0^((m+2) mod
 *            4))*A175047(floor(m/2)) + m mod 2; found by scanning m = 1, 2,
 *            3, ... and keeping record highs
 * Range:     u8 n <= 19, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A175047_f(idx_t n)
{
    if (n < 2) return (seq_t)n;
    int top = 63;
    while (!((n >> top) & 1)) top--;
    idx_t p = 1;
    seq_t res = 1;
    for (int i = top - 1; i >= 0; i--) {
        idx_t bit = (n >> i) & 1;
        p = (p << 1) | bit;
        seq_t factor = (((p + 2) & 3) == 0) ? (seq_t)2 : (seq_t)1;
        res = 2 * factor * res + (seq_t)bit;
    }
    return res;
}

static seq_t *A171598_rec = 0;
static size_t A171598_cnt = 0;
static size_t A171598_cap = 0;
static idx_t A171598_next = 1;
static seq_t A171598_max = 0;

seq_t a(idx_t n)
{
    if (A171598_cap == 0) {
        A171598_cap = 256;
        A171598_rec = mem_new(seq_t, A171598_cap);
    }
    while (A171598_cnt < (size_t)n) {
        seq_t v = A175047_f(A171598_next);
        A171598_next++;
        if (A171598_cnt == 0 || v > A171598_max) {
            if (A171598_cnt == A171598_cap) {
                A171598_cap *= 2;
                A171598_rec = mem_resize(seq_t, A171598_rec, A171598_cap);
            }
            A171598_rec[A171598_cnt++] = v;
            A171598_max = v;
        }
    }
    return A171598_rec[(size_t)(n - 1)];
}
