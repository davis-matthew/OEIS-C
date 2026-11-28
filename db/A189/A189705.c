/*
 * A189705  Partial sums of A189702.
 * https://oeis.org/A189705
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A189702(k), where A189702 is the fixed point
 *            of the morphism 0->011, 1->10 starting with 0
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *w189705 = NULL;   /* generated word (A189702) */
static size_t w_len = 0, w_cap = 0, w_read = 0;
static uint64_t *ps189705 = NULL;       /* prefix sums */
static size_t ps_len = 0;

static void w_push(unsigned char c)
{
    if (w_len == w_cap) {
        size_t nc = w_cap ? w_cap * 2 : 64;
        unsigned char *p = (unsigned char *)realloc(w189705, nc);
        if (!p) abort();
        w189705 = p;
        w_cap = nc;
    }
    w189705[w_len++] = c;
}

static void ensure_word(size_t need)
{
    if (w_len == 0) {
        /* image of the first symbol 0 is 011; continue reading from index 1 */
        w_push(0); w_push(1); w_push(1);
        w_read = 1;
    }
    while (w_len < need) {
        unsigned char c = w189705[w_read++];
        if (c == 0) {
            w_push(0); w_push(1); w_push(1);
        } else {
            w_push(1); w_push(0);
        }
    }
}

seq_t a(idx_t n)
{
    size_t need = (size_t)n;
    ensure_word(need);
    if (ps_len < need) {
        uint64_t *p = (uint64_t *)realloc(ps189705, need * sizeof(uint64_t));
        if (!p) abort();
        ps189705 = p;
        uint64_t s = ps_len ? ps189705[ps_len - 1] : 0;
        for (size_t i = ps_len; i < need; ++i) {
            s += w189705[i];
            ps189705[i] = s;
        }
        ps_len = need;
    }
    return (seq_t)ps189705[need - 1];
}
