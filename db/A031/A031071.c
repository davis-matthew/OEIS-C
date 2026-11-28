/*
 * A031071  Position of n-th 3 in A031067.
 * https://oeis.org/A031071
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 3 in the concatenated base-8
 *            expansions of F(2), F(3), F(4), ... (A031067); computed by
 *            scanning with a base-8 digit-array Fibonacci, memoized
 * Range:     u8 n <= 31, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint8_t *A031071_fa, *A031071_fb, *A031071_fc;
static size_t A031071_la, A031071_lb, A031071_cap;
static uint64_t A031071_pos;
static uint64_t *A031071_res;
static size_t A031071_cnt, A031071_rcap;
static int A031071_init;

static void A031071_push(uint64_t p)
{
    if (A031071_cnt == A031071_rcap) {
        A031071_rcap = A031071_rcap ? A031071_rcap * 2 : 1024;
        A031071_res = (uint64_t *)realloc(A031071_res, A031071_rcap * sizeof(uint64_t));
    }
    A031071_res[A031071_cnt++] = p;
}

static void A031071_step(void)
{
    if (A031071_lb + 1 > A031071_cap) {
        A031071_cap *= 2;
        A031071_fa = (uint8_t *)realloc(A031071_fa, A031071_cap);
        A031071_fb = (uint8_t *)realloc(A031071_fb, A031071_cap);
        A031071_fc = (uint8_t *)realloc(A031071_fc, A031071_cap);
    }
    size_t i, n = A031071_lb;
    unsigned carry = 0;
    for (i = 0; i < n; i++) {
        unsigned s = (unsigned)A031071_fb[i] + (i < A031071_la ? A031071_fa[i] : 0u) + carry;
        A031071_fc[i] = (uint8_t)(s & 7u);
        carry = s >> 3;
    }
    if (carry) A031071_fc[n++] = (uint8_t)carry;
    uint8_t *t = A031071_fa;
    A031071_fa = A031071_fb;
    A031071_la = A031071_lb;
    A031071_fb = A031071_fc;
    A031071_lb = n;
    A031071_fc = t;
    for (i = A031071_lb; i > 0; i--) {
        A031071_pos++;
        if (A031071_fb[i - 1] == 3) A031071_push(A031071_pos);
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (!A031071_init) {
        A031071_init = 1;
        A031071_cap = 64;
        A031071_fa = (uint8_t *)malloc(A031071_cap);
        A031071_fb = (uint8_t *)malloc(A031071_cap);
        A031071_fc = (uint8_t *)malloc(A031071_cap);
        A031071_fa[0] = 1; A031071_la = 1;   /* F1 */
        A031071_fb[0] = 1; A031071_lb = 1;   /* F2 */
        A031071_pos = 1;                      /* digit "1" of F2 */
    }
    while ((idx_t)A031071_cnt < n) A031071_step();
    return (seq_t)A031071_res[n - 1];
}
