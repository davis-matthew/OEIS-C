/*
 * A030618  (# 1's)-(# 2's) in first n terms of A030604.
 * https://oeis.org/A030618
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (#1's) - (#2's) among the first n base-6 digits of the
 *            Fibonacci numbers F(2), F(3), ... (1, 2, 3, 5, 12, 21, 33, ...)
 *            written in base 6 and juxtaposed, as A030604
 * Range:     i8 n <= 21, i16 n <= 75, i32 n <= 85, i64 n <= 85, i128 n <= 85,
 *            big any n
 * Validated: partial, pass, 85 terms through n = 85 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *cum = NULL;
    static size_t len = 0, cap = 0;
    static seq_t fa = 1, fb = 2;
    static bool overflow = false;

    if (n < 1) return 0;
    size_t need = (size_t)n;

    while (len < need && !overflow) {
        if (fa <= 0) { overflow = true; break; }
        int tmp[300];
        int c = 0;
        seq_t t = fa;
        while (t > 0 && c < 300) {
            tmp[c++] = (int)(t % 6);
            t = t / 6;
        }
        if (len + (size_t)c > cap) {
            size_t nc = cap ? cap * 2 : 64;
            while (nc < len + (size_t)c) nc *= 2;
            cum = mem_resize(seq_t, cum, nc);
            cap = nc;
        }
        for (int i = c - 1; i >= 0; --i) {
            seq_t prev = (len > 0) ? cum[len - 1] : (seq_t)0;
            if (tmp[i] == 1) prev = prev + 1;
            else if (tmp[i] == 2) prev = prev - 1;
            cum[len++] = prev;
        }
        seq_t nx = fa + fb;
        fa = fb;
        fb = nx;
    }

    if (need > len) return 0;
    return cum[need - 1];
}
