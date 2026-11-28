/*
 * A022477  Number of 1's in n-th term of A006711.
 * https://oeis.org/A022477
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of digits equal to 1 in A006711(n), where
 *            A006711(1) = 1 and A006711(k+1) describes A006711(k) read from
 *            the right (each run written as count then digit); computed on
 *            decimal digit strings
 * Range:     u8 n <= 22, u16 n <= 41, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static unsigned char *A022477_cur = NULL;
static size_t A022477_len = 0;
static idx_t A022477_n = 0;

static void A022477_reset(void) {
    if (A022477_cur) free(A022477_cur);
    A022477_cur = (unsigned char *)malloc(1);
    A022477_cur[0] = 1;
    A022477_len = 1;
    A022477_n = 1;
}

static void A022477_step(void) {
    size_t cap = 2 * A022477_len + 32;
    unsigned char *out = (unsigned char *)malloc(cap);
    size_t olen = 0;
    size_t i = A022477_len;
    while (i > 0) {
        unsigned char d = A022477_cur[i - 1];
        size_t cnt = 0;
        while (i > 0 && A022477_cur[i - 1] == d) { cnt++; i--; }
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
    free(A022477_cur);
    A022477_cur = out;
    A022477_len = olen;
    A022477_n++;
}

seq_t a(idx_t n) {
    if (A022477_cur == NULL || n < A022477_n) A022477_reset();
    while (A022477_n < n) A022477_step();
    unsigned long long c = 0;
    for (size_t i = 0; i < A022477_len; i++) {
        if (A022477_cur[i] == 1) c++;
    }
    return (seq_t)c;
}
