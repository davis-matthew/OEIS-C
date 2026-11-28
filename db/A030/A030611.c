/*
 * A030611  a(n)=least k such that the base 6 representation of n begins at
 *          s(k), where s=A030604.
 * https://oeis.org/A030611
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-6 digits of n occur in
 *            s=A030604 starting at s(k); here s is the base-6 digits of
 *            1,2,3,5,8,13,... concatenated, indexed from 1 (found by search)
 * Range:     u8 n <= 38, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static uint8_t *A030611_S = NULL;
static size_t A030611_slen = 0, A030611_scap = 0;
static uint8_t *A030611_fa = NULL, *A030611_fb = NULL, *A030611_ft = NULL;
static size_t A030611_la = 0, A030611_lb = 0, A030611_fcap = 0;

static void A030611_init(void)
{
    A030611_fcap = 16;
    A030611_fa = (uint8_t *)malloc(A030611_fcap);
    A030611_fb = (uint8_t *)malloc(A030611_fcap);
    A030611_ft = (uint8_t *)malloc(A030611_fcap);
    A030611_scap = 1024;
    A030611_S = (uint8_t *)malloc(A030611_scap);
    A030611_fa[0] = 1; A030611_la = 1;
    A030611_fb[0] = 2; A030611_lb = 1;
    A030611_slen = 0;
}

static void A030611_extend(void)
{
    size_t i;
    /* append digits of fa (most significant first) */
    while (A030611_slen + A030611_la > A030611_scap) {
        A030611_scap *= 2;
        A030611_S = (uint8_t *)realloc(A030611_S, A030611_scap);
    }
    for (i = A030611_la; i > 0; i--)
        A030611_S[A030611_slen++] = A030611_fa[i - 1];

    if (A030611_lb + 2 > A030611_fcap) {
        A030611_fcap *= 2;
        A030611_fa = (uint8_t *)realloc(A030611_fa, A030611_fcap);
        A030611_fb = (uint8_t *)realloc(A030611_fb, A030611_fcap);
        A030611_ft = (uint8_t *)realloc(A030611_ft, A030611_fcap);
    }
    unsigned carry = 0;
    size_t len = A030611_lb;
    for (i = 0; i < len; i++) {
        unsigned v = A030611_fb[i] + (i < A030611_la ? A030611_fa[i] : 0) + carry;
        if (v >= 6) { v -= 6; carry = 1; } else carry = 0;
        A030611_ft[i] = (uint8_t)v;
    }
    if (carry) A030611_ft[len++] = 1;
    uint8_t *tmp = A030611_fa;
    A030611_fa = A030611_fb;
    A030611_fb = A030611_ft;
    A030611_ft = tmp;
    A030611_la = A030611_lb;
    A030611_lb = len;
}

seq_t a(idx_t n)
{
    if (!A030611_S) A030611_init();

    uint8_t d[80];
    size_t m = 0, i;
    idx_t t = n;
    uint8_t rev[80];
    while (t > 0) { rev[m++] = (uint8_t)(t % 6); t /= 6; }
    for (i = 0; i < m; i++) d[i] = rev[m - 1 - i];
    if (m == 0) { d[0] = 0; m = 1; }

    size_t pos = 0;
    for (;;) {
        while (pos + m > A030611_slen) A030611_extend();
        bool ok = true;
        for (i = 0; i < m; i++) {
            if (A030611_S[pos + i] != d[i]) { ok = false; break; }
        }
        if (ok) return (seq_t)(pos + 1);
        pos++;
    }
}
