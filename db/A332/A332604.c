/*
 * A332604  Limiting word over the alphabet {1,2,3} defined by the process in
 *          A332603, or, in case that process terminates, the final term in
 *          A332603.
 * https://oeis.org/A332604
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th letter of the limiting word of A332603; computed by
 *            simulating the insertion process (rightmost insertion keeping
 *            the word squarefree) until the first n letters stop changing
 * Range:     u8 n <= 88, u16 n <= 88, u32 n <= 88, u64 n <= 88, u128 n <= 88,
 *            big any n
 * Validated: partial, pass, 88 terms through n = 88 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A332604_MAXL 30000

static uint8_t A332604_w[A332604_MAXL + 2];
static int A332604_pos[A332604_MAXL + 2];
static size_t A332604_len = 0;

static int A332604_ok(const uint8_t *b, size_t len, size_t pos)
{
    for (size_t l = 1; 2 * l <= len; ++l) {
        size_t lo = (pos + 1 >= 2 * l) ? pos + 1 - 2 * l : 0;
        size_t hi = pos;
        if (hi + 2 * l > len) hi = len - 2 * l;
        for (size_t i = lo; i <= hi; ++i) {
            size_t k = 0;
            while (k < l && b[i + k] == b[i + l + k]) ++k;
            if (k == l) return 0;
        }
    }
    return 1;
}

static void A332604_step(void)
{
    static uint8_t cand[A332604_MAXL + 2];
    size_t L = A332604_len;
    for (size_t pos = L;; --pos) {
        for (uint8_t c = 1; c <= 3; ++c) {
            for (size_t i = 0; i < pos; ++i) cand[i] = A332604_w[i];
            cand[pos] = c;
            for (size_t i = pos; i < L; ++i) cand[i + 1] = A332604_w[i];
            if (A332604_ok(cand, L + 1, pos)) {
                for (size_t i = 0; i <= L; ++i) A332604_w[i] = cand[i];
                A332604_pos[L] = (int)pos;
                A332604_len = L + 1;
                return;
            }
        }
        if (pos == 0) break;
    }
    /* no insertion possible: process terminated */
    A332604_pos[L] = 1 << 30;
}

seq_t a(idx_t n)
{
    if (A332604_len == 0) {
        A332604_w[0] = 1;
        A332604_len = 1;
    }
    size_t nn = (size_t)n;
    for (;;) {
        size_t L = A332604_len;
        size_t s = 0;
        for (size_t i = L - 1; i >= 1; --i) {
            if ((size_t)A332604_pos[i] < nn && A332604_pos[i] >= 0) { s = i; break; }
        }
        if (L >= nn + 50 && L >= 2 * s + 50) break;
        if (L >= A332604_MAXL) break;
        size_t before = A332604_len;
        A332604_step();
        if (A332604_len == before) break;
    }
    if (nn > A332604_len) return 0;
    return (seq_t)A332604_w[nn - 1];
}
