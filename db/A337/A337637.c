/*
 * A337637  Number of numbers k <= n such that both k and k+1 are in A020899.
 * https://oeis.org/A337637
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = #{k : 1 <= k <= n, k and k+1 both have an odd number of
 *            Zeckendorf summands (A020899)}; computed by direct scan
 * Range:     u8 n <= 1132, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>

#define A337637_MAXF 90
static idx_t A337637_fibs[A337637_MAXF];
static size_t A337637_len = 0;

static void A337637_init(void)
{
    if (A337637_len) return;
    A337637_fibs[0] = 1;
    A337637_fibs[1] = 2;
    A337637_len = 2;
    while (A337637_len < A337637_MAXF) {
        idx_t nx = A337637_fibs[A337637_len - 1] + A337637_fibs[A337637_len - 2];
        if (nx < A337637_fibs[A337637_len - 1]) break;
        A337637_fibs[A337637_len++] = nx;
    }
}

static bool A337637_odd(idx_t m)
{
    bool p = false;
    size_t i = A337637_len;
    while (m > 0) {
        while (i > 0 && A337637_fibs[i - 1] > m) --i;
        m -= A337637_fibs[i - 1];
        p = !p;
    }
    return p;
}

seq_t a(idx_t n)
{
    A337637_init();
    seq_t count = 0;
    bool cur = A337637_odd(1);
    for (idx_t k = 1; k <= n; k++) {
        bool nxt = A337637_odd(k + 1);
        if (cur && nxt) count++;
        cur = nxt;
    }
    return count;
}
