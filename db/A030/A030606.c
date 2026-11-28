/*
 * A030606  Position of n-th 1 in A030604.
 * https://oeis.org/A030606
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 1 in the base-6 digits of
 *            1,2,3,5,8,13,... (Fibonacci numbers written in base 6 and
 *            juxtaposed, A030604); computed by generating the digits
 * Range:     u8 n <= 6, u16 n <= 18, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A030606_pos = NULL;
static size_t A030606_cnt = 0, A030606_cap = 0;
static seq_t A030606_fa = 1, A030606_fb = 2;   /* current Fibonacci number, next */
static seq_t A030606_len = 0;                  /* digits written so far */

static void A030606_push(seq_t p)
{
    if (A030606_cnt >= A030606_cap) {
        size_t nc = A030606_cap ? A030606_cap * 2 : 64;
        A030606_pos = mem_resize(seq_t, A030606_pos, nc);
        A030606_cap = nc;
    }
    A030606_pos[A030606_cnt++] = p;
}

seq_t a(idx_t n)
{
    while (A030606_cnt < (size_t)n) {
        unsigned char tmp[4096];
        size_t k = 0;
        seq_t v = A030606_fa;
        if (v == 0) {
            tmp[k++] = 0;
        } else {
            while (v > 0) {
                tmp[k++] = (unsigned char)(long long)(v % 6);
                v = v / 6;
            }
        }
        /* tmp is least significant first; walk from most significant */
        for (size_t i = 0; i < k; ++i) {
            A030606_len++;
            if (tmp[k - 1 - i] == 1) A030606_push(A030606_len);
        }
        seq_t nx = A030606_fa + A030606_fb;
        A030606_fa = A030606_fb;
        A030606_fb = nx;
    }
    return A030606_pos[(size_t)n - 1];
}
