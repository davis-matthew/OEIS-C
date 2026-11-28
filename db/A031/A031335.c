/*
 * A031335  a(n)=least k such that n begins at s(k), where s=A031324.
 * https://oeis.org/A031335
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k >= 1 such that the decimal digits of n appear in
 *            s starting at s(k), where s = A031324 with s(1)=1, s(2)=2,
 *            s(3)=3, s(4)=5, ... (digits of 1,2,3,5,8,13,...); found by
 *            direct search
 * Range:     u8 n <= 37, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

static uint8_t *A031335_cache = NULL;
static size_t A031335_len = 0, A031335_cap = 0;
static uint8_t *A031335_fa = NULL, *A031335_fb = NULL;
static size_t A031335_la = 0, A031335_lb = 0;

static void A031335_append(const uint8_t *d, size_t l)
{
    if (A031335_len + l > A031335_cap) {
        size_t nc = A031335_cap ? A031335_cap * 2 : 1024;
        while (nc < A031335_len + l) nc *= 2;
        uint8_t *t = (uint8_t *)realloc(A031335_cache, nc);
        if (!t) abort();
        A031335_cache = t;
        A031335_cap = nc;
    }
    for (size_t i = l; i-- > 0; ) A031335_cache[A031335_len++] = d[i];
}

static void A031335_step(void)
{
    if (!A031335_fa) {
        A031335_fa = (uint8_t *)malloc(1);
        A031335_fb = (uint8_t *)malloc(1);
        if (!A031335_fa || !A031335_fb) abort();
        A031335_fa[0] = 1; A031335_la = 1;
        A031335_fb[0] = 2; A031335_lb = 1;
        A031335_append(A031335_fa, 1);
        A031335_append(A031335_fb, 1);
        return;
    }
    /* fa = fa + fb (fb is the larger), then swap */
    uint8_t *t = (uint8_t *)realloc(A031335_fa, A031335_lb + 1);
    if (!t) abort();
    A031335_fa = t;
    uint8_t carry = 0;
    size_t i;
    for (i = 0; i < A031335_lb; i++) {
        uint8_t da = (i < A031335_la) ? A031335_fa[i] : 0;
        uint8_t s = (uint8_t)(da + A031335_fb[i] + carry);
        if (s >= 10) { s -= 10; carry = 1; } else carry = 0;
        A031335_fa[i] = s;
    }
    if (carry) A031335_fa[i++] = 1;
    A031335_la = i;
    uint8_t *tp = A031335_fa; A031335_fa = A031335_fb; A031335_fb = tp;
    size_t tl = A031335_la; A031335_la = A031335_lb; A031335_lb = tl;
    A031335_append(A031335_fb, A031335_lb);
}

seq_t a(idx_t n)
{
    uint8_t pat[24];
    size_t L = 0;
    uint64_t v = (uint64_t)n;
    uint8_t tmp[24];
    size_t tl = 0;
    if (v == 0) tmp[tl++] = 0;
    while (v > 0) { tmp[tl++] = (uint8_t)(v % 10); v /= 10; }
    for (size_t i = tl; i-- > 0; ) pat[L++] = tmp[i];

    size_t start = 0;
    for (;;) {
        while (A031335_len < start + L) A031335_step();
        if (memcmp(A031335_cache + start, pat, L) == 0)
            return (seq_t)(start + 1);
        start++;
    }
}
