/*
 * A381582  Numbers k such that k and k+1 are both terms in A381581.
 * https://oeis.org/A381582
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, base
 * Formula:   a(n) = n-th k >= 1 such that A291711(k) | k and A291711(k+1) |
 *            (k+1); found by direct increasing search (greedy Chung-Graham
 *            digit sum)
 * Range:     u8 n <= 18, u16 n <= 1059, u32 n <= 8806, u64 n <= 8848,
 *            u128 n <= 8963, big n <= 9138
 * Validated: full, timeout, 9138 terms through n = 9138 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A381582_coins[64];
static int A381582_nc = 0;

static void A381582_init(void)
{
    if (A381582_nc) return;
    uint64_t f0 = 0, f1 = 1;
    int idx = 1;
    while (idx < 92) {
        uint64_t f2 = f0 + f1;
        f0 = f1;
        f1 = f2;
        ++idx;
        if ((idx & 1) == 0) A381582_coins[A381582_nc++] = f1;
    }
}

static int A381582_is_term(uint64_t k)
{
    uint64_t rem = k, cnt = 0;
    int i = A381582_nc;
    while (i-- > 0) {
        uint64_t c = A381582_coins[i];
        if (c <= rem) {
            uint64_t q = rem / c;
            cnt += q;
            rem -= q * c;
            if (rem == 0) break;
        }
    }
    return cnt != 0 && k % cnt == 0;
}

seq_t a(idx_t n)
{
    A381582_init();
    uint64_t found = 0;
    uint64_t k = 1;
    int prev = A381582_is_term(1);
    while (1) {
        ++k;
        int cur = A381582_is_term(k);
        if (prev && cur) {
            if (++found == (uint64_t)n) return (seq_t)(k - 1);
        }
        prev = cur;
    }
}
