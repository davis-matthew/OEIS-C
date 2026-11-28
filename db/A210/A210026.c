/*
 * A210026  List of successive digits in A210025.
 * https://oeis.org/A210026
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = n-th digit of the concatenation of the terms of A210025,
 *            where A210025(0)=1 and A210025(k+1) = A210025(k)-d if that is
 *            positive, else A210025(k)+d, d = next digit of the stream
 * Range:     u8 n <= 82, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint8_t *A210026_digits = NULL;
static size_t A210026_len = 0, A210026_cap = 0, A210026_pos = 0;
static seq_t A210026_cur;
static bool A210026_init = false;

static void A210026_push(uint8_t d)
{
    if (A210026_len == A210026_cap) {
        size_t nc = A210026_cap ? A210026_cap * 2 : 64;
        uint8_t *t = (uint8_t *)realloc(A210026_digits, nc);
        if (!t) abort();
        A210026_digits = t;
        A210026_cap = nc;
    }
    A210026_digits[A210026_len++] = d;
}

static void A210026_push_value(seq_t v)
{
    uint8_t rev[200];
    int k = 0;
    if (v == 0) { A210026_push(0); return; }
    while (v > 0) {
        rev[k++] = (uint8_t)(long long)(v % 10);
        v /= 10;
    }
    while (k > 0) A210026_push(rev[--k]);
}

seq_t a(idx_t n)
{
    if (!A210026_init) {
        A210026_init = true;
        A210026_cur = (seq_t)1;
        A210026_push(1);
        A210026_pos = 0;
    }
    while ((idx_t)A210026_len < n) {
        uint8_t d = A210026_digits[A210026_pos++];
        if (A210026_cur > (seq_t)d) A210026_cur = A210026_cur - (seq_t)d;
        else A210026_cur = A210026_cur + (seq_t)d;
        A210026_push_value(A210026_cur);
    }
    return (seq_t)A210026_digits[n - 1];
}
