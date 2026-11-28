/*
 * A191268  Positions of 2 in A191265.
 * https://oeis.org/A191268
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: generate the fixed point of the morphism 0 -> 001, 1 ->
 *            002, 2 -> 01 (A191265) and list the 1-based positions n where
 *            A191265(n) = 2
 * Range:     u8 n <= 21, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *w_buf = NULL;
static idx_t w_len = 0, w_cap = 0, w_read = 0;
static idx_t *p_buf = NULL;
static idx_t p_cnt = 0, p_cap = 0;

static void A191268_push(unsigned char c)
{
    if (w_len == w_cap) {
        idx_t nc = w_cap ? w_cap * 2 : 1024;
        unsigned char *nb = (unsigned char *)realloc(w_buf, (size_t)nc);
        if (!nb) abort();
        w_buf = nb;
        w_cap = nc;
    }
    w_buf[w_len++] = c;
    if (c == 2) {
        if (p_cnt == p_cap) {
            idx_t nc = p_cap ? p_cap * 2 : 256;
            idx_t *np = (idx_t *)realloc(p_buf, (size_t)nc * sizeof(idx_t));
            if (!np) abort();
            p_buf = np;
            p_cap = nc;
        }
        p_buf[p_cnt++] = w_len; /* 1-based position */
    }
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    if (w_len == 0) {
        /* w = phi(w); phi(w[0]) = phi(0) = 001 is already the prefix,
           so expansion continues from w[1]. */
        A191268_push(0);
        A191268_push(0);
        A191268_push(1);
        w_read = 1;
    }
    while (p_cnt < n) {
        unsigned char c = w_buf[w_read++];
        if (c == 0) {
            A191268_push(0); A191268_push(0); A191268_push(1);
        } else if (c == 1) {
            A191268_push(0); A191268_push(0); A191268_push(2);
        } else {
            A191268_push(0); A191268_push(1);
        }
    }
    return (seq_t)p_buf[n - 1];
}
