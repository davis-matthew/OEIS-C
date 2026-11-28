/*
 * A391714  Numerators of the convergents given by treating A072193 as
 *          continued fraction coefficients after the leading 0.
 * https://oeis.org/A391714
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = h_n where h_k = c_k*h_{k-1} + h_{k-2}, h_0 = 0, h_{-1} =
 *            1, and c_k = A072193(k) are the partial quotients of [0; c_1,
 *            c_2, ...]
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 23, u64 n <= 49, u128 n <= 91,
 *            big any n
 * Validated: full, pass, 2192 terms through n = 2192 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A072193_a(idx_t n)
{
    static seq_t *data      = NULL;
    static size_t   cap     = 0;
    static size_t   len     = 0;
    static idx_t    next_k  = 1;

    while (len < (size_t)n) {
        idx_t k = next_k++;
        idx_t q = 2;
        while ((q - 1) * q / 2 < k) q++;

        idx_t prev = (q - 2) * (q - 1) / 2;
        idx_t p   = k - prev;

        seq_t a1 = (seq_t)p;
        seq_t b1 = (seq_t)q;
        bool skip_zero = true;

        while (b1 != 0) {
            seq_t a_val = a1 / b1;
            seq_t r     = a1 % b1;

            if (!(skip_zero && a_val == 0)) {
                if (len == cap) {
                    size_t new_cap = (cap == 0) ? 128 : cap * 2;
                    seq_t *tmp = mem_resize(seq_t, data, new_cap);
                    if (!tmp) abort();
                    data = tmp;
                    cap  = new_cap;
                }
                data[len++] = a_val;
            }

            skip_zero = false;
            a1 = b1;
            b1 = r;
        }
    }
    return data[n - 1];
}

seq_t a(idx_t n)
{
    /* arr[k] = h_{k-1}; arr[0]=1, arr[1]=0 */
    static seq_t *arr = NULL;
    static size_t cap = 0;
    static size_t cnt = 0;

    if (cnt == 0) {
        cap = 256;
        arr = mem_new(seq_t, cap);
        if (!arr) abort();
        arr[0] = 1;
        arr[1] = 0;
        cnt = 2;
    }
    while (cnt < (size_t)n + 2) {
        if (cnt == cap) {
            size_t new_cap = cap * 2;
            seq_t *tmp = mem_resize(seq_t, arr, new_cap);
            if (!tmp) abort();
            arr = tmp;
            cap = new_cap;
        }
        seq_t c = A072193_a((idx_t)(cnt - 1));
        arr[cnt] = c * arr[cnt - 1] + arr[cnt - 2];
        cnt++;
    }
    return arr[n + 1];
}
