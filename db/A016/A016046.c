/*
 * A016046  First occurrence of exactly n identical terms in A007448.
 * https://oeis.org/A016046
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = value of the first run of exactly n equal consecutive
 *            terms in A007448, where A007448(0)=1 and A007448(k+1) = 1 +
 *            min(2*A007448(floor(k/2)), 3*A007448(floor(k/3))); found by
 *            scanning the sequence
 * Range:     u8 n <= 6, u16 n <= 24, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

#define A016046_MAXRUN 64

static seq_t *A016046_s = NULL;
static idx_t A016046_len = 0;
static idx_t A016046_cap = 0;
static seq_t A016046_first[A016046_MAXRUN + 1];
static bool A016046_has[A016046_MAXRUN + 1];
static seq_t A016046_runval;
static idx_t A016046_runlen = 0;

static void A016046_push(seq_t v) {
    if (A016046_len == A016046_cap) {
        A016046_cap = A016046_cap == 0 ? 1024 : A016046_cap * 2;
        A016046_s = mem_resize(seq_t, A016046_s, A016046_cap);
    }
    A016046_s[A016046_len++] = v;
}

static void A016046_feed(seq_t v) {
    if (A016046_runlen > 0 && v == A016046_runval) {
        A016046_runlen++;
        return;
    }
    if (A016046_runlen > 0 && A016046_runlen <= A016046_MAXRUN &&
        !A016046_has[A016046_runlen]) {
        A016046_has[A016046_runlen] = true;
        A016046_first[A016046_runlen] = A016046_runval;
    }
    A016046_runval = v;
    A016046_runlen = 1;
}

static void A016046_step(void) {
    seq_t v;
    if (A016046_len == 0) {
        v = 1;
    } else {
        idx_t m = A016046_len - 1;
        seq_t x = 2 * A016046_s[m / 2];
        seq_t y = 3 * A016046_s[m / 3];
        v = 1 + (x < y ? x : y);
    }
    A016046_push(v);
    A016046_feed(v);
}

seq_t a(idx_t n) {
    if (n < 1 || n > A016046_MAXRUN) return 0;
    while (!A016046_has[n]) A016046_step();
    return A016046_first[n];
}
