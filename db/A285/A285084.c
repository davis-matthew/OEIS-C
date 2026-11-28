/*
 * A285084  Positions of 0 in A285083; complement of A285085.
 * https://oeis.org/A285084
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A285083, the 1-limiting word of
 *            the morphism 0->10, 1->011 (word built by iterating the
 *            morphism, then scanned)
 * Range:     u8 n <= 97, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint8_t *A285084_buf = NULL;
static size_t A285084_len = 0;

static void A285084_grow(void) {
    size_t new_len = 0;
    for (size_t i = 0; i < A285084_len; ++i)
        new_len += (A285084_buf[i] == 0 ? 5 : 8);
    uint8_t *nb = (uint8_t*)malloc(new_len);
    size_t pos = 0;
    for (size_t i = 0; i < A285084_len; ++i) {
        if (A285084_buf[i] == 0) {
            nb[pos++] = 0; nb[pos++] = 1; nb[pos++] = 1; nb[pos++] = 1; nb[pos++] = 0;
        } else {
            nb[pos++] = 1; nb[pos++] = 0; nb[pos++] = 0; nb[pos++] = 1;
            nb[pos++] = 1; nb[pos++] = 0; nb[pos++] = 1; nb[pos++] = 1;
        }
    }
    free(A285084_buf);
    A285084_buf = nb;
    A285084_len = new_len;
}

seq_t a(idx_t n) {
    if (A285084_len == 0) {
        A285084_len = 2;
        A285084_buf = (uint8_t*)malloc(2);
        A285084_buf[0] = 1;
        A285084_buf[1] = 0;
    }
    size_t target = (size_t)n;
    for (;;) {
        while (A285084_len < 3 * target + 10) A285084_grow();
        size_t cnt = 0;
        for (size_t i = 0; i < A285084_len; ++i) {
            if (A285084_buf[i] == 0) {
                ++cnt;
                if (cnt == target) return (seq_t)(i + 1);
            }
        }
        A285084_grow();
    }
}
