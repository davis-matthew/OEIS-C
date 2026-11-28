/*
 * A333778  Fixed points of A333776.
 * https://oeis.org/A333778
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th m >= 0 with A333776(m) = m (search over m, A333776
 *            computed directly)
 * Range:     u8 n <= 27, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A333776_rev_low(uint64_t x, unsigned low)
{
    if (low == 0) return x;
    uint64_t mask = (low >= 64) ? ~(uint64_t)0 : (((uint64_t)1 << low) - 1);
    uint64_t lower = x & mask, rev = 0;
    unsigned j;
    for (j = 0; j < low; ++j) {
        rev = (rev << 1) | (lower & 1);
        lower >>= 1;
    }
    return (x & ~mask) | rev;
}

static uint64_t A333776_f(uint64_t n)
{
    uint64_t res = n;
    unsigned i = 0;
    while (i < 64 && (n >> i) != 0) {
        if ((n >> i) & 1)
            res = A333776_rev_low(res, i);
        ++i;
    }
    return res;
}

#define A333778_CAP 4096
static uint64_t A333778_terms[A333778_CAP];
static idx_t A333778_count = 0;
static uint64_t A333778_next = 0;

seq_t a(idx_t n)
{
    while (A333778_count < n && A333778_count < A333778_CAP) {
        uint64_t m = A333778_next++;
        if (A333776_f(m) == m)
            A333778_terms[A333778_count++] = m;
    }
    return (seq_t)A333778_terms[n - 1];
}
