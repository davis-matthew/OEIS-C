/*
 * A244154  Permutation of natural numbers: a(0) = 1, a(1) = 2, a(2n) =
 *          A254049(a(n)), a(2n+1) = 3*a(n)-1; composition of A048673 and
 *          A005940.
 * https://oeis.org/A244154
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = A048673(A005940(n+1)); computed as (P+1)/2 where P is the
 *            Doudna product for n-bits (prime(k) -> prime(k+1))
 * Range:     u8 n <= 27, u16 n <= 241, u32 n <= 7927, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8193 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint32_t A244154_pr[80];
static bool A244154_init = false;

static void A244154_build(void)
{
    int cnt = 0;
    uint32_t c = 2;
    while (cnt < 80) {
        bool ok = true;
        for (uint32_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) A244154_pr[cnt++] = c;
        ++c;
    }
    A244154_init = true;
}

seq_t a(idx_t n)
{
    if (!A244154_init) A244154_build();
    idx_t m = n;
    int i = 1;
    seq_t prod = (seq_t)1;
    while (m > 0) {
        if (m & 1) {
            /* shifted prime(i) = prime(i+1), stored at index i */
            prod = prod * (seq_t)A244154_pr[i];
            m = (m - 1) / 2;
        } else {
            m /= 2;
            i++;
        }
    }
    return (prod + (seq_t)1) / (seq_t)2;
}
