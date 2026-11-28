/*
 * A129122  Numbers k such that A085068(3*k+1) = 7.
 * https://oeis.org/A129122
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A085068(3*k+1) = 7; found by incremental
 *            search with cached terms
 * Range:     u8 n <= 1, u16 n <= 44, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static idx_t A129122_steps(seq_t m)
{
    seq_t p = m;
    int denom = 1;
    int steps = 0;
    while (true) {
        steps++;
        seq_t c = (p + (seq_t)denom - 1) / (seq_t)denom;
        p = c * 4;
        if (p % 3 == 0) {
            return (idx_t)steps;
        }
        denom = 3;
        if (steps > 100) return (idx_t)1000;
    }
}

static idx_t *A129122_vals = 0;
static idx_t A129122_cnt = 0;
static idx_t A129122_cap = 0;
static idx_t A129122_next = 1;

seq_t a(idx_t n)
{
    while (A129122_cnt < n) {
        idx_t k = A129122_next++;
        seq_t m = (seq_t)3 * (seq_t)k + (seq_t)1;
        if (A129122_steps(m) == 7) {
            if (A129122_cnt == A129122_cap) {
                idx_t nc = A129122_cap ? A129122_cap * 2 : 256;
                idx_t *nv = (idx_t *)realloc(A129122_vals, (size_t)nc * sizeof(idx_t));
                if (!nv) return (seq_t)0;
                A129122_vals = nv;
                A129122_cap = nc;
            }
            A129122_vals[A129122_cnt++] = k;
        }
    }
    return (seq_t)A129122_vals[n - 1];
}
