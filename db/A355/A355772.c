/*
 * A355772  Positions of records in A355770.
 * https://oeis.org/A355772
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = position of the n-th record (strict new maximum) in
 *            A355770, where A355770(m) = number of divisors d of m with d in
 *            A333369. Computed by a sieve (adding 1 to every multiple of each
 *            A333369 term) over a limit that is enlarged until enough records
 *            are found
 * Range:     u8 n <= 7, u16 n <= 18, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A355772_ok(uint64_t x)
{
    unsigned int freq[10] = {0};
    if (x == 0) return false;
    while (x > 0) {
        freq[x % 10]++;
        x /= 10;
    }
    for (int d = 0; d < 10; ++d) {
        if (freq[d] == 0) continue;
        if ((d & 1) == 0) {
            if (freq[d] & 1) return false;
        } else {
            if (!(freq[d] & 1)) return false;
        }
    }
    return true;
}

#define A355772_MAXREC 4096

static uint64_t A355772_pos[A355772_MAXREC];
static size_t A355772_nrec = 0;
static uint64_t A355772_limit = 0;

static void A355772_build(uint64_t limit)
{
    uint8_t *cnt = (uint8_t *)calloc((size_t)limit + 1, 1);
    uint64_t t, m;
    unsigned best = 0;
    if (!cnt) return;
    for (t = 1; t <= limit; ++t) {
        if (A355772_ok(t)) {
            for (m = t; m <= limit; m += t) cnt[m]++;
        }
    }
    A355772_nrec = 0;
    for (m = 1; m <= limit; ++m) {
        if (cnt[m] > best) {
            best = cnt[m];
            if (A355772_nrec < A355772_MAXREC) A355772_pos[A355772_nrec++] = m;
        }
    }
    A355772_limit = limit;
    free(cnt);
}

seq_t a(idx_t n)
{
    uint64_t limit = A355772_limit ? A355772_limit : ((uint64_t)1 << 20);
    if (n == 0) return (seq_t)0;
    while (A355772_nrec < (size_t)n || A355772_limit == 0) {
        if (limit > ((uint64_t)1 << 33)) return (seq_t)0;
        if (A355772_limit != 0) limit = A355772_limit * 4;
        A355772_build(limit);
        if (A355772_limit == 0) return (seq_t)0;
    }
    return (seq_t)A355772_pos[n - 1];
}
