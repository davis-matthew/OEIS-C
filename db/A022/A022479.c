/*
 * A022479  Number of 3's in n-th term of A006711.
 * https://oeis.org/A022479
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of 3's in decimal digits of A006711(n);
 *            A006711(1)=1, A006711(n+1) = describe A006711(n) read from the
 *            right (count then digit per run)
 * Range:     u8 n <= 25, u16 n <= 45, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static unsigned char *A022479_cur = NULL;
static size_t A022479_len = 0;
static idx_t A022479_n = 0;

static void A022479_reset(void) {
    if (A022479_cur) free(A022479_cur);
    A022479_cur = (unsigned char *)malloc(1);
    A022479_cur[0] = 1;
    A022479_len = 1;
    A022479_n = 1;
}

static void A022479_step(void) {
    size_t cap = 2 * A022479_len + 32;
    unsigned char *out = (unsigned char *)malloc(cap);
    size_t olen = 0;
    size_t i = A022479_len;
    while (i > 0) {
        unsigned char d = A022479_cur[i - 1];
        size_t cnt = 0;
        while (i > 0 && A022479_cur[i - 1] == d) { cnt++; i--; }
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
    free(A022479_cur);
    A022479_cur = out;
    A022479_len = olen;
    A022479_n++;
}

seq_t a(idx_t n) {
    if (A022479_cur == NULL || n < A022479_n) A022479_reset();
    while (A022479_n < n) A022479_step();
    unsigned long long c = 0;
    for (size_t i = 0; i < A022479_len; i++) {
        if (A022479_cur[i] == 3) c++;
    }
    return (seq_t)c;
}
