/*
 * A131059  Number of digits in A116534(n).
 * https://oeis.org/A131059
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = floor(log_10(A116534(n))) + 1, where A116534(0)=1,
 *            A116534(1)=2, A116534(n) = (A116534(n-1)+1)/2 if A116534(n-1) is
 *            odd, else concat(A116534(n-2), A116534(n-1))/2. A116534 is
 *            computed exactly with a decimal digit-array bignum so the digit
 *            count is correct for any n
 * Range:     u8 n <= 22, u16 n <= 45, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint8_t *A131059_va = NULL;   /* term n-1, little-endian decimal digits */
static uint8_t *A131059_vb = NULL;   /* term n */
static size_t A131059_la = 0, A131059_lb = 0;
static uint64_t *A131059_cnt = NULL;
static size_t A131059_cap = 0;
static size_t A131059_done = 0;      /* highest index computed (valid if cnt != NULL) */

static void A131059_ensure(size_t need)
{
    if (need <= A131059_cap) return;
    size_t nc = A131059_cap ? A131059_cap : 64;
    while (nc < need) nc *= 2;
    uint64_t *p = (uint64_t *)realloc(A131059_cnt, nc * sizeof(uint64_t));
    if (!p) abort();
    A131059_cnt = p;
    A131059_cap = nc;
}

static void A131059_init(void)
{
    A131059_ensure(2);
    A131059_va = (uint8_t *)malloc(1);
    A131059_vb = (uint8_t *)malloc(1);
    if (!A131059_va || !A131059_vb) abort();
    A131059_va[0] = 1; A131059_la = 1;
    A131059_vb[0] = 2; A131059_lb = 1;
    A131059_cnt[0] = 1;
    A131059_cnt[1] = 1;
    A131059_done = 1;
}

static void A131059_step(void)
{
    size_t cap = A131059_la + A131059_lb + 2;
    uint8_t *t = (uint8_t *)malloc(cap);
    if (!t) abort();
    size_t len;
    if (A131059_vb[0] & 1) {
        /* t = prev + 1 */
        len = A131059_lb;
        int carry = 1;
        for (size_t i = 0; i < len; i++) {
            int s = A131059_vb[i] + carry;
            if (s == 10) { t[i] = 0; carry = 1; }
            else { t[i] = (uint8_t)s; carry = 0; }
        }
        if (carry) { t[len++] = 1; }
    } else {
        /* t = concat(prevprev, prev) */
        for (size_t i = 0; i < A131059_lb; i++) t[i] = A131059_vb[i];
        for (size_t i = 0; i < A131059_la; i++) t[A131059_lb + i] = A131059_va[i];
        len = A131059_lb + A131059_la;
    }
    /* halve in place from the most significant digit */
    int carry = 0;
    for (size_t i = len; i-- > 0;) {
        int cur = carry * 10 + t[i];
        t[i] = (uint8_t)(cur / 2);
        carry = cur % 2;
    }
    while (len > 1 && t[len - 1] == 0) len--;

    free(A131059_va);
    A131059_va = A131059_vb; A131059_la = A131059_lb;
    A131059_vb = t; A131059_lb = len;

    A131059_done++;
    A131059_ensure(A131059_done + 1);
    A131059_cnt[A131059_done] = (uint64_t)len;
}

seq_t a(idx_t n)
{
    if (!A131059_cnt) A131059_init();
    size_t target = (size_t)n;
    if (target <= A131059_done) return (seq_t)A131059_cnt[target];
    while (A131059_done < target) A131059_step();
    return (seq_t)A131059_cnt[target];
}
