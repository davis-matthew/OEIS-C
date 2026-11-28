/*
 * A191292  Numbers k such that k-1 and k+1 are both digitally balanced.
 * https://oeis.org/A191292
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that k-1 and k+1 are both in A031443 (binary
 *            digitally balanced); found by incremental search
 * Range:     u8 n <= 14, u16 n <= 2353, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A191292_cache = NULL;
static size_t A191292_cap = 0;
static size_t A191292_len = 0;
static seq_t A191292_next = 2;
static bool A191292_done = false;

static bool A191292_balanced(seq_t v)
{
    unsigned int ones = 0, len = 0;
    if (v == 0)
        return false;
    while (v != 0) {
        if ((v & 1) != 0)
            ones++;
        len++;
        v >>= 1;
    }
    return len == 2u * ones;
}

static void A191292_push(seq_t v)
{
    if (A191292_len == A191292_cap) {
        size_t nc = A191292_cap ? A191292_cap * 2 : 64;
        seq_t *t = mem_resize(seq_t, A191292_cache, nc);
        if (!t)
            abort();
        A191292_cache = t;
        A191292_cap = nc;
    }
    A191292_cache[A191292_len++] = v;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    while (A191292_len < (size_t)n && !A191292_done) {
        seq_t k = A191292_next;
        seq_t kp = k + 1;
        if (kp == 0) {          /* k+1 overflowed seq_t: no more terms fit */
            A191292_done = true;
            break;
        }
        if (A191292_balanced(k - 1) && A191292_balanced(kp))
            A191292_push(k);
        if (kp == 0)
            A191292_done = true;
        A191292_next = k + 1;
    }
    if (A191292_len < (size_t)n)
        return 0;
    return A191292_cache[(size_t)n - 1];
}
