/*
 * A305295  Binary encoding of 1-digits in ternary representation of
 *          A245612(n).
 * https://oeis.org/A305295
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = sum over ternary digits d_k of A245612(n) (k=0 is least
 *            significant) of [d_k==1]*2^k; A245612(n) = (p(r+1)*Prod_{i=1..r}
 *            p(i+1)^(e_i) + 1)/2, r = popcount(n), e_i = gap before i-th set
 *            bit of n; A245612(0)=1
 * Range:     u8 n <= 16, u16 n <= 128, u32 n <= 4102, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint32_t A305295_prime(int k) /* k-th prime, k>=1 */
{
    uint32_t cnt = 0, c = 1;
    while (cnt < (uint32_t)k) {
        ++c;
        bool ok = true;
        for (uint32_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) ++cnt;
    }
    return c;
}

static seq_t A305295_A245612(idx_t n)
{
    if (n == 0) return (seq_t)1;

    uint32_t pr[70];
    for (int i = 1; i <= 66; ++i) pr[i] = A305295_prime(i);

    int r = 0;
    idx_t prev = 0, bitpos = 1, tmp = n;
    seq_t prod = (seq_t)1;
    while (tmp) {
        if (tmp & 1) {
            ++r;
            idx_t e = bitpos - prev - 1;
            seq_t base = (seq_t)pr[r + 1];
            for (idx_t k = 0; k < e; ++k) prod = prod * base;
            prev = bitpos;
        }
        ++bitpos;
        tmp >>= 1;
    }
    prod = prod * (seq_t)pr[r + 1];
    return (prod + (seq_t)1) / (seq_t)2;
}

seq_t a(idx_t n)
{
    seq_t x = A305295_A245612(n);
    seq_t res = (seq_t)0;
    seq_t pw = (seq_t)1;
    while (x > (seq_t)0) {
        seq_t d = x % (seq_t)3;
        if (d == (seq_t)1) res = res + pw;
        x = x / (seq_t)3;
        if (x > (seq_t)0) pw = pw + pw;
    }
    return res;
}
