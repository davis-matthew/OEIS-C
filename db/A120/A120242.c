/*
 * A120242  Inverse permutation to permutation sequence A120241.
 * https://oeis.org/A120242
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = m such that A120241(m) = n; A120241(i) = k-th smallest
 *            unused positive integer, k = i - 2^floor(log2 i) + 1. Computed
 *            by simulation with a Fenwick tree until n appears
 * Range:     u8 n <= 30, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static void A120242_init(unsigned *bit, unsigned n)
{
    for (unsigned i = 1; i <= n; ++i)
        bit[i] = i & (0u - i);
}

static void A120242_add(unsigned *bit, unsigned n, unsigned idx, int delta)
{
    while (idx <= n) {
        bit[idx] += (unsigned)delta;
        idx += idx & (0u - idx);
    }
}

static unsigned A120242_kth(const unsigned *bit, unsigned n, unsigned k)
{
    unsigned idx = 0;
    unsigned mask = 1u << (31 - __builtin_clz(n));
    while (mask) {
        unsigned t = idx + mask;
        if (t <= n && bit[t] < k) {
            idx = t;
            k -= bit[t];
        }
        mask >>= 1;
    }
    return idx + 1;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t target = (uint64_t)n;
    uint64_t M = 2 * target + 16;
    for (;;) {
        unsigned UB = (unsigned)(2 * M + 4);
        unsigned *bit = (unsigned *)malloc(((size_t)UB + 1) * sizeof(unsigned));
        if (!bit) return (seq_t)0;
        A120242_init(bit, UB);
        for (uint64_t i = 1; i <= M; ++i) {
            unsigned pw = 1u << (63 - __builtin_clzll(i));
            unsigned k = (unsigned)(i - pw + 1);
            unsigned val = A120242_kth(bit, UB, k);
            A120242_add(bit, UB, val, -1);
            if ((uint64_t)val == target) {
                free(bit);
                return (seq_t)i;
            }
        }
        free(bit);
        M *= 2;
    }
}
