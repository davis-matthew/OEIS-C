/*
 * A264972  Trajectory of 262 under repeated application of the permutation
 *          A264965: a(0) = 262; for n >= 1, a(n) = A264965(a(n-1)).
 * https://oeis.org/A264972
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   a(0) = 262; for n >= 1, a(n) = A264965(a(n-1)), where A264965(m)
 *            = A263273(A057889(m)): reverse the binary digits of m above its
 *            trailing zeros, then do the same in base 3. The trajectory is
 *            kept in a private multi-limb integer, because a term before a(n)
 *            can be larger than seq_t even when a(n) fits
 * Range:     u8 none, u16 n <= 9, u32 n <= 114, u64 n <= 406, u128 n <= 1000,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* digits (little-endian) of the multi-limb number x[0..n-1] in the given base */
static uint8_t *A264972_to_digits(const uint32_t *x, size_t n, uint32_t base, size_t *len)
{
    uint32_t *tmp = (uint32_t *)malloc(sizeof(uint32_t) * (n ? n : 1));
    uint8_t *dig = (uint8_t *)malloc(n * 32 + 2);
    size_t m = n, L = 0;
    if (n) memcpy(tmp, x, sizeof(uint32_t) * n);
    while (m > 0 && tmp[m - 1] == 0) m--;
    while (m > 0) {
        uint64_t rem = 0;
        size_t i = m;
        while (i-- > 0) {
            uint64_t cur = (rem << 32) | (uint64_t)tmp[i];
            tmp[i] = (uint32_t)(cur / base);
            rem = cur % base;
        }
        dig[L++] = (uint8_t)rem;
        while (m > 0 && tmp[m - 1] == 0) m--;
    }
    free(tmp);
    *len = L;
    return dig;
}

/* multi-limb number from little-endian digits in the given base */
static uint32_t *A264972_from_digits(const uint8_t *dig, size_t len, uint32_t base, size_t *outn)
{
    size_t cap = len * 2 / 32 + 2;
    uint32_t *x = (uint32_t *)malloc(sizeof(uint32_t) * cap);
    size_t n = 0, i = len;
    while (i-- > 0) {
        uint64_t carry = dig[i];
        size_t j;
        for (j = 0; j < n; ++j) {
            uint64_t cur = (uint64_t)x[j] * base + carry;
            x[j] = (uint32_t)cur;
            carry = cur >> 32;
        }
        if (carry) x[n++] = (uint32_t)carry;
    }
    *outn = n;
    return x;
}

/* reverse the digits above the trailing zeros, leaving the zeros in place */
static void A264972_rev_sig(uint8_t *dig, size_t len)
{
    size_t t = 0;
    while (t < len && dig[t] == 0) t++;
    if (t >= len) return;
    size_t lo = t, hi = len - 1;
    while (lo < hi) {
        uint8_t c = dig[lo]; dig[lo] = dig[hi]; dig[hi] = c;
        lo++; hi--;
    }
}

/* one application of A264965 to the multi-limb number *x */
static void A264972_step(uint32_t **x, size_t *n)
{
    size_t len, nn;
    uint8_t *d = A264972_to_digits(*x, *n, 2, &len);
    A264972_rev_sig(d, len);
    uint32_t *y = A264972_from_digits(d, len, 2, &nn);
    free(d);
    free(*x);
    d = A264972_to_digits(y, nn, 3, &len);
    free(y);
    A264972_rev_sig(d, len);
    *x = A264972_from_digits(d, len, 3, n);
    free(d);
}

static uint32_t *A264972_cur = NULL;
static size_t A264972_curn = 0;
static idx_t A264972_idx = 0;

seq_t a(idx_t n)
{
    if (A264972_cur == NULL || n < A264972_idx) {
        if (A264972_cur) free(A264972_cur);
        A264972_cur = (uint32_t *)malloc(sizeof(uint32_t));
        A264972_cur[0] = 262;
        A264972_curn = 1;
        A264972_idx = 0;
    }
    while (A264972_idx < n) {
        A264972_step(&A264972_cur, &A264972_curn);
        ++A264972_idx;
    }
    seq_t r = (seq_t)0;
    size_t i = A264972_curn;
    while (i-- > 0) {
        r = r * (seq_t)65536;
        r = r * (seq_t)65536;
        r = r + (seq_t)(uint64_t)A264972_cur[i];
    }
    return r;
}
