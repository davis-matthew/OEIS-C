/*
 * A189009  Positions of 0 in A189008; complement of A189010.
 * https://oeis.org/A189009
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A189008, where A189008(1)=0,
 *            A189008(k^3)=A189008(k), and otherwise
 *            A189008(m)=1-A189008(m-floor(cbrt(m))); computed by sieve-like
 *            scan
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static unsigned char *Z_bits = NULL;
static idx_t Z_cap = 0;
static idx_t Z_done = 0;
static idx_t Z_r = 1;

static void Z_extend(idx_t limit)
{
    if (limit + 1 > Z_cap) {
        idx_t nc = limit + 1;
        unsigned char *t = (unsigned char *)realloc(Z_bits, (size_t)nc);
        if (!t) return;
        Z_bits = t;
        Z_cap = nc;
    }
    if (Z_done == 0) {
        Z_bits[1] = 0;
        Z_done = 1;
        Z_r = 1;
    }
    for (idx_t i = Z_done + 1; i <= limit; ++i) {
        while ((Z_r + 1) * (Z_r + 1) * (Z_r + 1) <= i) Z_r++;
        if (Z_r * Z_r * Z_r == i)
            Z_bits[i] = Z_bits[Z_r];
        else
            Z_bits[i] = (unsigned char)(1 - Z_bits[i - Z_r]);
    }
    Z_done = limit;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    idx_t limit = 2 * n + 16;
    for (;;) {
        if (limit > Z_done) Z_extend(limit);
        idx_t cnt = 0;
        for (idx_t i = 1; i <= Z_done; ++i) {
            if (Z_bits[i] == 0) {
                if (++cnt == n) return (seq_t)i;
            }
        }
        limit = Z_done * 2;
    }
}
