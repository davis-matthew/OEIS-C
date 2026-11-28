/*
 * A030367  a(n) is the least k such that the base-3 representation of n
 *          begins at s(k), where s=A030363.
 * https://oeis.org/A030367
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = least k such that the base-3 digits of n appear in s
 *            starting at s(k), where s = A030363 is the concatenation of
 *            base-3 Fibonacci numbers F(2), F(3), ...; computed by extending
 *            the digit string and searching
 * Range:     u8 n <= 37, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint8_t *A030367_S = NULL;
static size_t A030367_len = 0, A030367_cap = 0;
static uint8_t *A030367_prev = NULL, *A030367_curr = NULL;
static size_t A030367_lp = 0, A030367_lc = 0;

static void A030367_push(uint8_t d)
{
    if (A030367_len == A030367_cap) {
        size_t nc = A030367_cap ? A030367_cap * 2 : 1024;
        A030367_S = (uint8_t *)realloc(A030367_S, nc);
        A030367_cap = nc;
    }
    A030367_S[A030367_len++] = d;
}

static void A030367_extend(void)
{
    size_t i;
    if (A030367_curr == NULL) {
        A030367_prev = (uint8_t *)malloc(1);
        A030367_curr = (uint8_t *)malloc(1);
        A030367_prev[0] = 1; A030367_lp = 1;
        A030367_curr[0] = 1; A030367_lc = 1;
    }
    /* append current Fibonacci number, most significant digit first */
    for (i = A030367_lc; i > 0; i--) A030367_push(A030367_curr[i - 1]);
    /* next = prev + curr */
    {
        size_t mx = A030367_lp > A030367_lc ? A030367_lp : A030367_lc;
        uint8_t *nx = (uint8_t *)malloc(mx + 1);
        unsigned carry = 0;
        size_t ln;
        for (i = 0; i < mx; i++) {
            unsigned s = carry;
            if (i < A030367_lp) s += A030367_prev[i];
            if (i < A030367_lc) s += A030367_curr[i];
            nx[i] = (uint8_t)(s % 3);
            carry = s / 3;
        }
        ln = mx;
        if (carry) nx[ln++] = (uint8_t)carry;
        free(A030367_prev);
        A030367_prev = A030367_curr; A030367_lp = A030367_lc;
        A030367_curr = nx; A030367_lc = ln;
    }
}

seq_t a(idx_t n)
{
    uint8_t pat[64];
    size_t m = 0, i, pos = 0;
    idx_t t = n;
    while (t > 0) { pat[m++] = (uint8_t)(t % 3); t /= 3; }
    /* reverse to most significant first */
    for (i = 0; i < m / 2; i++) {
        uint8_t x = pat[i]; pat[i] = pat[m - 1 - i]; pat[m - 1 - i] = x;
    }
    for (;;) {
        while (pos + m <= A030367_len) {
            if (memcmp(A030367_S + pos, pat, m) == 0)
                return (seq_t)pos + 1;
            pos++;
        }
        A030367_extend();
    }
}
