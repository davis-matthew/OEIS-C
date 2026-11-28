/*
 * A022478  Number of 2's in n-th term of A006711.
 * https://oeis.org/A022478
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of 2's in decimal expansion of A006711(n);
 *            A006711(1)=1, A006711(n+1) = describe A006711(n) from the right
 *            (count then digit, runs read right to left). Computed on digit
 *            strings
 * Range:     u8 n <= 23, u16 n <= 43, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static unsigned char *A022478_cur = NULL;
static size_t A022478_len = 0;
static idx_t A022478_n = 0;

static void A022478_reset(void) {
    if (A022478_cur) free(A022478_cur);
    A022478_cur = (unsigned char *)malloc(1);
    A022478_cur[0] = 1;
    A022478_len = 1;
    A022478_n = 1;
}

static void A022478_step(void) {
    size_t cap = 2 * A022478_len + 32;
    unsigned char *out = (unsigned char *)malloc(cap);
    size_t olen = 0;
    size_t i = A022478_len;
    while (i > 0) {
        unsigned char d = A022478_cur[i - 1];
        size_t cnt = 0;
        while (i > 0 && A022478_cur[i - 1] == d) { cnt++; i--; }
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
    free(A022478_cur);
    A022478_cur = out;
    A022478_len = olen;
    A022478_n++;
}

seq_t a(idx_t n) {
    if (A022478_cur == NULL || n < A022478_n) A022478_reset();
    while (A022478_n < n) A022478_step();
    size_t c = 0;
    for (size_t i = 0; i < A022478_len; i++) {
        if (A022478_cur[i] == 2) c++;
    }
    return (seq_t)c;
}
