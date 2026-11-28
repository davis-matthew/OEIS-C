/*
 * A030608  Position of n-th 3 in A030604.
 * https://oeis.org/A030608
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (1-based) of the n-th digit 3 in the base-6
 *            expansions of Fibonacci numbers 1,2,3,5,8,... concatenated
 *            (A030604); computed by direct generation
 * Range:     u8 n <= 4, u16 n <= 10, u32 n <= 46, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    static size_t *pos = NULL;
    static size_t cnt = 0, cap = 0;
    static size_t total = 0;
    static seq_t fa = 1, fb = 2;
    static bool init = false;

    if (!init) {
        cap = 64;
        pos = (size_t *)malloc(cap * sizeof(size_t));
        if (!pos) return 0;
        init = true;
    }

    while ((idx_t)cnt < n) {
        uint8_t buf[1024];
        size_t k = 0;
        seq_t t = fa;
        while (t > 0 && k < 1024) {
            buf[k++] = (uint8_t)(t % 6);
            t = t / 6;
        }
        for (size_t i = k; i > 0; --i) {
            total++;
            if (buf[i - 1] == 3) {
                if (cnt == cap) {
                    size_t nc = cap * 2;
                    size_t *np = (size_t *)realloc(pos, nc * sizeof(size_t));
                    if (!np) return 0;
                    pos = np;
                    cap = nc;
                }
                pos[cnt++] = total;
            }
        }
        seq_t nx = fa + fb;
        fa = fb;
        fb = nx;
    }

    return (seq_t)pos[(size_t)(n - 1)];
}
