/*
 * A120234  Inverse of A120233.
 * https://oeis.org/A120234
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m such that A120233(m) = n (inverse permutation of
 *            A120233, where A120233(m) = floor(3m/4) if positive and unused,
 *            else floor(4m/3)); computed by generating A120233 until value n
 *            appears
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A120234_inv = NULL;   /* A120234_inv[v] = position m with A120233(m)=v, 0 if not yet seen */
static size_t A120234_cap = 0;
static size_t A120234_gen = 0;      /* number of forward terms generated */

static bool A120234_ensure(size_t c)
{
    if (c <= A120234_cap) return true;
    size_t nc = A120234_cap * 2;
    if (nc < c) nc = c;
    if (nc < 64) nc = 64;
    seq_t *tmp = mem_resize(seq_t, A120234_inv, nc);
    if (!tmp) return false;
    A120234_inv = tmp;
    for (size_t k = A120234_cap; k < nc; ++k) A120234_inv[k] = 0;
    A120234_cap = nc;
    return true;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t t = (size_t)n;
    if (!A120234_ensure(t + 1)) return 0;
    while (A120234_inv[t] == 0) {
        size_t i = A120234_gen + 1;
        if (!A120234_ensure(4 * i / 3 + 2)) return 0;
        size_t c1 = 3 * i / 4;
        size_t v;
        if (c1 > 0 && A120234_inv[c1] == 0) v = c1;
        else v = 4 * i / 3;
        A120234_inv[v] = (seq_t)i;
        A120234_gen = i;
    }
    return A120234_inv[t];
}
