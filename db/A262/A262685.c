/*
 * A262685  Least monotonic left inverse for A182859.
 * https://oeis.org/A262685
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1, a(n) = A262683(n) + a(n-1), where A262683(n) = 1 -
 *            (A036459(n) mod 2); computed as cached partial sums
 * Range:     u8 n <= 729, u16 n <= 10002, u32 n <= 10002, u64 n <= 10002,
 *            u128 n <= 10002, big any n
 * Validated: full, pass, 10002 terms through n = 10002 (2026-11-26)
 * Helpers:   mem, num_divisors
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/num_divisors.h"
#include "../utils/mem.h"

static seq_t *A262685_tab = NULL;
static size_t A262685_size = 0, A262685_cap = 0;

static unsigned A262685_char(uint64_t m)
{
    uint64_t cur = m;
    unsigned steps = 0;
    while (cur > 2) {
        cur = num_divisors(cur);
        steps++;
    }
    return 1u - (steps & 1u);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t need = (size_t)n;
    if (need > A262685_cap) {
        size_t nc = A262685_cap ? A262685_cap : 1024;
        while (nc < need) nc <<= 1;
        A262685_tab = mem_resize(seq_t, A262685_tab, nc);
        A262685_cap = nc;
    }
    while (A262685_size < need) {
        size_t k = A262685_size + 1;
        if (k == 1) {
            A262685_tab[0] = 1;
        } else {
            seq_t prev = A262685_tab[k - 2];
            prev += (seq_t)A262685_char((uint64_t)k);
            A262685_tab[k - 1] = prev;
        }
        A262685_size = k;
    }
    return A262685_tab[need - 1];
}
