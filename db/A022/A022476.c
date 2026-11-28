/*
 * A022476  Length of n-th term of A006711.
 * https://oeis.org/A022476
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of decimal digits of A006711(n); A006711(1) = 1,
 *            A006711(n+1) = read digits of A006711(n) from right to left,
 *            writing each run as count followed by digit. Computed by direct
 *            digit-string simulation
 * Range:     u8 n <= 19, u16 n <= 39, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static unsigned char *A022476_cur = NULL;
static size_t A022476_len = 0;
static idx_t A022476_n = 0;

static void A022476_reset(void) {
    if (A022476_cur) free(A022476_cur);
    A022476_cur = (unsigned char *)malloc(1);
    A022476_cur[0] = 1;
    A022476_len = 1;
    A022476_n = 1;
}

static void A022476_step(void) {
    size_t cap = 2 * A022476_len + 32;
    unsigned char *out = (unsigned char *)malloc(cap);
    size_t olen = 0;
    size_t i = A022476_len;
    while (i > 0) {
        unsigned char d = A022476_cur[i - 1];
        size_t cnt = 0;
        while (i > 0 && A022476_cur[i - 1] == d) { cnt++; i--; }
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
    free(A022476_cur);
    A022476_cur = out;
    A022476_len = olen;
    A022476_n++;
}

seq_t a(idx_t n) {
    if (A022476_cur == NULL || n < A022476_n) A022476_reset();
    while (A022476_n < n) A022476_step();
    return (seq_t)A022476_len;
}
