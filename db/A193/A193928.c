/*
 * A193928  Numbers m such that A062039(m) <= A062039(m+1).
 * https://oeis.org/A193928
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 0 with A062039(m) <= A062039(m+1);
 *            A062039(0)=1, A062039(k+1) = A062039(k)-k if A062039(k)>k else
 *            A062039(k)+A062039(A062039(k)); computed by direct scan
 * Range:     u8 n <= 205, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t cap = 1024;
    seq_t *arr = mem_new(seq_t, cap);
    if (!arr) exit(EXIT_FAILURE);
    arr[0] = (seq_t)1;
    idx_t count = 0;
    size_t m = 0;
    for (;;) {
        /* compute arr[m+1] */
        if (m + 1 >= cap) {
            cap <<= 1;
            seq_t *tmp = mem_resize(seq_t, arr, cap);
            if (!tmp) exit(EXIT_FAILURE);
            arr = tmp;
        }
        seq_t prev = arr[m];
        seq_t cur;
        if (prev > (seq_t)m) {
            cur = prev - (seq_t)m;
        } else {
            cur = prev + arr[(size_t)(long long)prev];
        }
        arr[m + 1] = cur;
        if (prev <= cur) {
            count++;
            if (count == n) {
                mem_free(arr);
                return (seq_t)m;
            }
        }
        m++;
    }
}
