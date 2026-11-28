/*
 * A225538  Let r(n) denote the reverse of n. For every n, consider the
 *          sequence n_1 = n + 1 + r(n+1), and for m >= 2, n_m = n_(m-1) + 1 +
 *          r(n_(m-1) + 1). a(n) is the least m for which n_m is a palindrome,
 *          or 0 if there is no such m.
 * https://oeis.org/A225538
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   x_1 = n + 1 + R(n+1), x_m = x_(m-1) + 1 + R(x_(m-1) + 1); a(n) = least m with x_m a
 *            palindrome, 0 if none within 2000 steps (the entry's conjectured zeros, e.g. 1895)
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5001 terms through n = 5000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* decimal digit arrays (least significant first): exact at any length */
static int step(unsigned char *d, int len)          /* d = d + 1 + R(d + 1) */
{
    int i = 0, c = 1;
    while (c) { if (i == len) d[len++] = 0; int s = d[i] + c; d[i] = (unsigned char)(s % 10); c = s / 10; i++; }
    unsigned char t[8192];
    for (int j = 0; j < len; j++) t[j] = d[len - 1 - j];
    c = 0;
    for (int j = 0; j < len; j++) { int s = d[j] + t[j] + c; d[j] = (unsigned char)(s % 10); c = s / 10; }
    if (c) d[len++] = (unsigned char)c;
    return len;
}

static int pal(const unsigned char *d, int len)
{
    for (int i = 0; i < len / 2; i++) if (d[i] != d[len - 1 - i]) return 0;
    return 1;
}

seq_t a(idx_t n)
{
    unsigned char d[8192];
    int len = 0;
    uint64_t v = (uint64_t)n;
    do { d[len++] = (unsigned char)(v % 10); v /= 10; } while (v);
    for (int m = 1; m <= 2000; m++) {                 /* about 1 digit per 2 steps: < 8192 */
        len = step(d, len);
        if (pal(d, len)) return (seq_t)m;
    }
    return 0;
}
