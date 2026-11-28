/*
 * A031333  Position of n-th 8 in A031324.
 * https://oeis.org/A031333
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (0-based index in the digit string of concatenated
 *            Fibonacci numbers 0,1,1,2,3,5,8,13,... of the n-th digit 8) - 1;
 *            computed by generating Fibonacci digits and recording positions
 *            of 8s
 * Range:     u8 n <= 22, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static uint8_t *fa = NULL, *fb = NULL;
    static size_t la = 0, lb = 0;
    static seq_t *pos = NULL;
    static size_t cnt = 0, cap = 0, total = 0;
    static bool init = false;

    if (!init) {
        fa = (uint8_t*)malloc(1);
        fb = (uint8_t*)malloc(1);
        if (!fa || !fb) abort();
        fa[0] = 0; la = 1;
        fb[0] = 1; lb = 1;
        total = 2;
        cap = 256;
        pos = mem_new(seq_t, cap);
        cnt = 0;
        init = true;
    }

    while (cnt < (size_t)n) {
        size_t maxlen = la > lb ? la : lb;
        uint8_t *nx = (uint8_t*)malloc(maxlen + 1);
        if (!nx) abort();
        unsigned carry = 0;
        size_t i;
        for (i = 0; i < maxlen; ++i) {
            unsigned da = i < la ? fa[i] : 0;
            unsigned db = i < lb ? fb[i] : 0;
            unsigned s = da + db + carry;
            nx[i] = (uint8_t)(s % 10);
            carry = s / 10;
        }
        if (carry) nx[i++] = (uint8_t)carry;
        size_t ln = i;
        free(fa);
        fa = fb; la = lb;
        fb = nx; lb = ln;

        for (size_t k = ln; k-- > 0; ) {
            if (nx[k] == 8) {
                if (cnt >= cap) {
                    size_t nc = cap * 2;
                    seq_t *t = mem_resize(seq_t, pos, nc);
                    if (!t) abort();
                    pos = t;
                    cap = nc;
                }
                pos[cnt++] = (seq_t)(total - 1);
            }
            total++;
        }
    }
    return pos[(size_t)n - 1];
}
