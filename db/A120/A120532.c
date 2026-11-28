/*
 * A120532  First differences of successive generalized meta-Fibonacci numbers
 *          A120510.
 * https://oeis.org/A120532
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A120510(n) - A120510(n-1), with A120510(0) = 0, where
 *            A120510(n) = 1 for 1<=n<=4, n-3 for 5<=n<=7, and for n>7
 *            A120510(n) = A120510(n-3-A120510(n-1)) +
 *            A120510(n-4-A120510(n-2)) + A120510(n-5-A120510(n-3)) +
 *            A120510(n-6-A120510(n-4))
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A120532_cache = NULL;
static idx_t A120532_cap = 0;

static void A120532_fill(idx_t n)
{
    if (n + 1 <= A120532_cap) return;
    idx_t newcap = n + 1;
    seq_t *p = mem_new(seq_t, newcap);
    if (!p) return;
    if (A120532_cache) {
        mem_free(A120532_cache);
    }
    A120532_cache = p;
    A120532_cap = newcap;
    A120532_cache[0] = (seq_t)0;
    for (idx_t i = 1; i <= n; ++i) {
        if (i <= 4) {
            A120532_cache[i] = (seq_t)1;
        } else if (i <= 7) {
            A120532_cache[i] = (seq_t)(i - 3);
        } else {
            idx_t k1 = i - 3 - (idx_t)(long long)A120532_cache[i - 1];
            idx_t k2 = i - 4 - (idx_t)(long long)A120532_cache[i - 2];
            idx_t k3 = i - 5 - (idx_t)(long long)A120532_cache[i - 3];
            idx_t k4 = i - 6 - (idx_t)(long long)A120532_cache[i - 4];
            A120532_cache[i] = A120532_cache[k1] + A120532_cache[k2]
                             + A120532_cache[k3] + A120532_cache[k4];
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A120532_fill(n);
    if (n + 1 > A120532_cap) return (seq_t)0;
    return A120532_cache[n] - A120532_cache[n - 1];
}
