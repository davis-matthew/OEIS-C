/*
 * A085134  Palindromes in A002473, that is, palindromes with the largest
 *          prime divisor < 10.
 * https://oeis.org/A085134
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   search: list every 7-smooth number 2^a*3^b*5^c*7^d up to 10^30
 *            (or up to the largest seq_t value, if that is smaller), skipping
 *            multiples of 10, keep the ones that are base-10 palindromes, and
 *            sort them. The OEIS entry says no more terms exist below 10^100
 * Range:     u8 n <= 10, u16 n <= 14, u32 n <= 15, u64 n <= 15, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 15 (2026-11-21)
 * Helpers:   is_palindrome, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/is_palindrome.h"

static seq_t *A085134_res = NULL;
static idx_t A085134_cnt = 0;
static const idx_t A085134_cap = 4096;

static bool A085134_mul(seq_t x, int p, seq_t *out, bool hasCap, seq_t lim) {
    seq_t y = x * (seq_t)p;
    if (y / (seq_t)p != x) return false;
    if (hasCap && y > lim) return false;
    *out = y;
    return true;
}

static void A085134_add(seq_t v) {
    if (A085134_cnt >= A085134_cap) return;
    idx_t i = A085134_cnt++;
    while (i > 0 && A085134_res[i - 1] > v) {
        A085134_res[i] = A085134_res[i - 1];
        i--;
    }
    A085134_res[i] = v;
}

static void A085134_build(void) {
    A085134_res = mem_new(seq_t, A085134_cap);
    seq_t lim = 1;
    bool hasCap = true;
    for (int i = 0; i < 30; i++) {
        seq_t t = lim * (seq_t)10;
        if (t / (seq_t)10 != lim) { hasCap = false; break; }
        lim = t;
    }
    seq_t v7 = 1;
    for (;;) {
        seq_t v5 = v7;
        for (int c = 0;; c++) {
            seq_t v3 = v5;
            for (;;) {
                seq_t v2 = v3;
                for (int a2 = 0;; a2++) {
                    if (!(a2 > 0 && c > 0)) {
                        if (is_palindrome(v2)) A085134_add(v2);
                    }
                    if (c > 0) break; /* any factor 2 together with 5 ends in 0 */
                    seq_t nx;
                    if (!A085134_mul(v2, 2, &nx, hasCap, lim)) break;
                    v2 = nx;
                }
                seq_t n3;
                if (!A085134_mul(v3, 3, &n3, hasCap, lim)) break;
                v3 = n3;
            }
            seq_t n5;
            if (!A085134_mul(v5, 5, &n5, hasCap, lim)) break;
            v5 = n5;
        }
        seq_t n7;
        if (!A085134_mul(v7, 7, &n7, hasCap, lim)) break;
        v7 = n7;
    }
}

seq_t a(idx_t n) {
    if (A085134_res == NULL) A085134_build();
    if (n < 1 || n > A085134_cnt) return 0;
    return A085134_res[n - 1];
}
