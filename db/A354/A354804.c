/*
 * A354804  The products of consecutive terms in A354803.
 * https://oeis.org/A354804
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = b(n)*b(n+1), where b = A354803: b(1)=1, and b(n) is the
 *            smallest k coprime to b(n-1) such that k*b(n-1) is not an
 *            earlier product (computed by search)
 * Range:     u8 n <= 73, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t *A354804_prod = NULL;
static size_t A354804_cap = 0;
static size_t A354804_cnt = 0;
static seq_t A354804_last = 1;

static bool A354804_used(seq_t v)
{
    for (size_t i = 0; i < A354804_cnt; ++i) {
        if (A354804_prod[i] == v) return true;
    }
    return false;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t need = (size_t)n;
    if (A354804_prod == NULL) {
        A354804_cap = 64;
        A354804_prod = mem_new(seq_t, A354804_cap);
        A354804_last = (seq_t)1;
        A354804_cnt = 0;
    }
    while (A354804_cnt < need) {
        seq_t prev = A354804_last;
        seq_t cand = (seq_t)1;
        for (;;) {
            if (gcd(prev, cand) == (seq_t)1) {
                seq_t p = prev * cand;
                if (!A354804_used(p)) {
                    if (A354804_cnt >= A354804_cap) {
                        A354804_cap *= 2;
                        A354804_prod = mem_resize(seq_t, A354804_prod, A354804_cap);
                    }
                    A354804_prod[A354804_cnt++] = p;
                    A354804_last = cand;
                    break;
                }
            }
            ++cand;
        }
    }
    return A354804_prod[need - 1];
}
