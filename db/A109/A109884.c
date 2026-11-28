/*
 * A109884  Indices k of members of A109883 such that A109883(k) is a divisor
 *          of k. Also k is a term if A109883(k) = 0.
 * https://oeis.org/A109884
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   search over k: with s = sigma(k) (computed by a segmented
 *            divisor-sum sieve), if s <= 2k then A109883(k) = 2k - s (all
 *            proper divisors get subtracted); otherwise, with e = s - 2k, add
 *            the proper divisors k/q (q = 2,3,... dividing k, largest first)
 *            until the sum S >= e, and then A109883(k) = S - e...
 * Range:     u8 n <= 33, u16 n <= 200, u32 n <= 463, u64 n <= 463,
 *            u128 n <= 463, big any n
 * Validated: full, pass, 463 terms through n = 463 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

#define A109884_B ((uint64_t)1 << 17)

static uint64_t *A109884_sig = 0;
static uint64_t A109884_lo = 1;          /* next k to be examined */
static idx_t *A109884_cache = 0;
static size_t A109884_cnt = 0, A109884_cap = 0;

static uint64_t A109884_isqrt(uint64_t x)
{
    uint64_t r = 0;
    uint64_t bit = (uint64_t)1 << 62;
    while (bit > x) bit >>= 2;
    while (bit) {
        if (x >= r + bit) { x -= r + bit; r = (r >> 1) + bit; }
        else r >>= 1;
        bit >>= 2;
    }
    return r;
}

static void A109884_push(idx_t k)
{
    if (A109884_cnt == A109884_cap) {
        A109884_cap = A109884_cap ? A109884_cap * 2 : 1024;
        A109884_cache = (idx_t *)realloc(A109884_cache, A109884_cap * sizeof(idx_t));
    }
    A109884_cache[A109884_cnt++] = k;
}

static int A109884_is_term(uint64_t k, uint64_t s)
{
    uint64_t v;
    if (s <= 2 * k) {
        v = 2 * k - s;               /* deficient or perfect */
    } else {
        uint64_t e = s - 2 * k, acc = 0, q;
        for (q = 2; ; q++) {
            if (k % q == 0) {
                acc += k / q;
                if (acc >= e) break;
            }
        }
        v = acc - e;
    }
    return v == 0 || k % v == 0;
}

static void A109884_segment(void)
{
    uint64_t L = A109884_lo, R = L + A109884_B;
    uint64_t r, d, i;
    if (!A109884_sig) A109884_sig = (uint64_t *)malloc(A109884_B * sizeof(uint64_t));
    for (i = 0; i < A109884_B; i++) A109884_sig[i] = 0;
    r = A109884_isqrt(R - 1);
    for (d = 1; d <= r; d++) {
        uint64_t m = d * d, q;
        if (m < L) m = ((L + d - 1) / d) * d;
        q = m / d;
        for (; m < R; m += d, q++) {
            A109884_sig[m - L] += d;
            if (q != d) A109884_sig[m - L] += q;
        }
    }
    for (i = 0; i < A109884_B; i++) {
        uint64_t k = L + i;
        if (A109884_is_term(k, A109884_sig[i])) A109884_push((idx_t)k);
    }
    A109884_lo = R;
}

seq_t a(idx_t n)
{
    while (A109884_cnt < (size_t)n) A109884_segment();
    return (seq_t)A109884_cache[n - 1];
}
