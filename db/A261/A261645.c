/*
 * A261645  First differences of A261644, seen as flattened list.
 * https://oeis.org/A261645
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A261644(n+1) - A261644(n), where A261644(n) = 2^k -
 *            A260273(n) with 2^k the least power of 2 above A260273(n);
 *            A260273(1)=1, A260273(k+1) = A260273(k) + (least m>0 whose
 *            binary form is not a substring of A260273(k)'s binary form).
 *            Computed by direct iteration with cached values
 * Range:     i8 n <= 17, i16 n <= 2482, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <string.h>
#include <stddef.h>
#include "../utils/mem.h"

static unsigned A261644_bitlen(seq_t v)
{
    unsigned len = 0;
    seq_t tmp = v;
    while (tmp != (seq_t)0) {
        ++len;
        tmp >>= 1;
    }
    return len;
}

static void A261644_bits(seq_t v, char *buf, size_t bufsize)
{
    unsigned len = A261644_bitlen(v);
    if (len == 0) {
        buf[0] = '0';
        buf[1] = '\0';
        return;
    }
    if (len >= bufsize) len = (unsigned)(bufsize - 1);
    unsigned i;
    for (i = 0; i < len; ++i)
        buf[len - 1 - i] = ((v >> i) & (seq_t)1) ? '1' : '0';
    buf[len] = '\0';
}

static seq_t A261644_missing(seq_t x)
{
    static char bitsx[8192];
    static char bitsp[512];

    A261644_bits(x, bitsx, sizeof(bitsx));

    seq_t k = (seq_t)1;
    while (true) {
        A261644_bits(k, bitsp, sizeof(bitsp));
        if (strstr(bitsx, bitsp) == NULL)
            return k;
        ++k;
    }
}

static seq_t A261644_dist(seq_t v)
{
    seq_t p = (seq_t)1;
    while (p <= v) {
        p <<= 1;
        if (p == (seq_t)0) break;
    }
    return (seq_t)(p - v);
}

static seq_t *A261645_d = NULL;
static idx_t A261645_cap = 0;
static idx_t A261645_cnt = 0;
static seq_t A261645_cv = 1;

static void A261645_ensure(idx_t m)
{
    if (A261645_cnt == 0) {
        A261645_cap = 1024;
        A261645_d = mem_new(seq_t, (size_t)A261645_cap + 1);
        A261645_cnt = 1;
        A261645_cv = (seq_t)1;
        A261645_d[1] = A261644_dist(A261645_cv);
    }
    if (m > A261645_cap) {
        idx_t nc = A261645_cap;
        while (nc < m) nc *= 2;
        A261645_d = mem_resize(seq_t, A261645_d, (size_t)nc + 1);
        A261645_cap = nc;
    }
    while (A261645_cnt < m) {
        seq_t add = A261644_missing(A261645_cv);
        A261645_cv = A261645_cv + add;
        ++A261645_cnt;
        A261645_d[A261645_cnt] = A261644_dist(A261645_cv);
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A261645_ensure(n + 1);
    return A261645_d[n + 1] - A261645_d[n];
}
