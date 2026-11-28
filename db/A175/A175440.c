/*
 * A175440  Terms in A177950 that are not in A002778.
 * https://oeis.org/A175440
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   search: a(n) = n-th k such that k divides the digit reversal of
 *            k^2 (A177950) but k^2 is not a palindrome (k not in A002778)
 * Range:     u8 n <= 8, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static int A175440_test(uint64_t k)
{
    unsigned __int128 sq = (unsigned __int128)k * k;
    unsigned __int128 rev = 0, t = sq;
    uint64_t rem = 0;
    while (t > 0) {
        unsigned d = (unsigned)(t % 10);
        rev = rev * 10 + d;
        rem = (rem * 10 + d) % k;
        t /= 10;
    }
    if (rem != 0) return 0;
    return rev != sq;
}

seq_t a(idx_t n)
{
    static seq_t *seq = NULL;
    static size_t len = 0, cap = 0;
    static uint64_t next = 1;

    while (len < n) {
        uint64_t k = next++;
        if (A175440_test(k)) {
            if (len == cap) {
                size_t nc = cap ? cap * 2 : 16;
                seq = mem_resize(seq_t, seq, nc);
                cap = nc;
            }
            seq[len++] = (seq_t)k;
        }
    }
    return seq[n - 1];
}
