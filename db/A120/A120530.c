/*
 * A120530  First differences of successive generalized meta-Fibonacci numbers
 *          A120508.
 * https://oeis.org/A120530
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A120508(n) - A120508(n-1), with A120508(0) = 0, where
 *            A120508(1)=A120508(2)=1, A120508(n)=n-1 for 3<=n<=5, and for n>5
 *            A120508(n) = A120508(n-1-A120508(n-1)) +
 *            A120508(n-2-A120508(n-2)) + A120508(n-3-A120508(n-3)) +
 *            A120508(n-4-A120508(n-4))
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A120530_cache = NULL;   /* indices 1..filled valid */
static size_t A120530_cap = 0;
static idx_t A120530_filled = 0;

static void A120530_ensure(idx_t n)
{
    if ((size_t)n + 1 <= A120530_cap) return;
    size_t new_cap = A120530_cap ? A120530_cap : 16;
    while ((size_t)n + 1 > new_cap) new_cap *= 2;
    seq_t *nc = mem_resize(seq_t, A120530_cache, new_cap);
    if (!nc) abort();
    mem_set(nc + A120530_cap, 0, (new_cap - A120530_cap) * sizeof(seq_t));
    A120530_cache = nc;
    A120530_cap = new_cap;
}

static void A120530_fill(idx_t n)
{
    A120530_ensure(n);
    for (idx_t i = A120530_filled + 1; i <= n; i++) {
        seq_t val;
        if (i <= 2) {
            val = 1;
        } else if (i <= 5) {
            val = (seq_t)(i - 1);
        } else {
            idx_t s1 = (i - 1) - (idx_t)A120530_cache[i - 1];
            idx_t s2 = (i - 2) - (idx_t)A120530_cache[i - 2];
            idx_t s3 = (i - 3) - (idx_t)A120530_cache[i - 3];
            idx_t s4 = (i - 4) - (idx_t)A120530_cache[i - 4];
            val = A120530_cache[s1] + A120530_cache[s2]
                + A120530_cache[s3] + A120530_cache[s4];
        }
        A120530_cache[i] = val;
    }
    if (n > A120530_filled) A120530_filled = n;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    A120530_fill(n);
    if (n == 1) return A120530_cache[1];
    return A120530_cache[n] - A120530_cache[n - 1];
}
