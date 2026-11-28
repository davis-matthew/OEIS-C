/*
 * A022480  Sum of digits in n-th term of A006711.
 * https://oeis.org/A022480
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = sum of decimal digits of A006711(n); A006711(1)=1,
 *            A006711(n+1) = read digits of A006711(n) from right to left,
 *            writing each run as count followed by digit
 * Range:     u8 n <= 17, u16 n <= 37, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static unsigned char *A022480_cur = NULL;
static size_t A022480_len = 0;
static idx_t A022480_n = 0;

static void A022480_reset(void) {
    if (A022480_cur) free(A022480_cur);
    A022480_cur = (unsigned char *)malloc(1);
    A022480_cur[0] = 1;
    A022480_len = 1;
    A022480_n = 1;
}

static void A022480_step(void) {
    size_t cap = 2 * A022480_len + 32;
    unsigned char *out = (unsigned char *)malloc(cap);
    size_t olen = 0;
    size_t i = A022480_len;
    while (i > 0) {
        unsigned char d = A022480_cur[i - 1];
        size_t cnt = 0;
        while (i > 0 && A022480_cur[i - 1] == d) { cnt++; i--; }
        unsigned char tmp[24];
        int t = 0;
        while (cnt > 0) { tmp[t++] = (unsigned char)(cnt % 10); cnt /= 10; }
        if (olen + (size_t)t + 1 > cap) {
            cap = cap * 2 + (size_t)t + 1;
            out = (unsigned char *)realloc(out, cap);
        }
        while (t > 0) out[olen++] = tmp[--t];
        out[olen++] = d;
    }
    free(A022480_cur);
    A022480_cur = out;
    A022480_len = olen;
    A022480_n++;
}

seq_t a(idx_t n) {
    if (A022480_cur == NULL || n < A022480_n) A022480_reset();
    while (A022480_n < n) A022480_step();
    seq_t r = 0;
    for (size_t i = 0; i < A022480_len; i++) {
        r += (seq_t)(int)A022480_cur[i];
    }
    return r;
}
