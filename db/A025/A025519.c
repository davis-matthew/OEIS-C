/*
 * A025519  Least k>1 such that first n terms of A022303 repeat beginning at
 *          k-th term.
 * https://oeis.org/A025519
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k>1 such that A022303(k..k+n-1) = A022303(1..n);
 *            computed by direct search over generated A022303 terms
 * Range:     u8 n <= 24, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *K_buf = NULL;
static uint64_t K_len = 0, K_cap = 0, K_run_idx = 0, K_run_rem = 0;
static unsigned char K_run_val = 0;

static void K_ensure(uint64_t need)
{
    if (K_buf == NULL) {
        K_cap = 1024;
        K_buf = (unsigned char *)malloc((size_t)K_cap);
        K_buf[0] = 1; K_buf[1] = 2; K_buf[2] = 1;
        K_len = 3;
        K_run_idx = 4;
        K_run_val = 2;
        K_run_rem = K_buf[1];
    }
    while (K_len < need) {
        if (K_len == K_cap) {
            K_cap *= 2;
            K_buf = (unsigned char *)realloc(K_buf, (size_t)K_cap);
        }
        K_buf[K_len++] = K_run_val;
        if (--K_run_rem == 0) {
            ++K_run_idx;
            K_run_val = (K_run_idx & 1) ? 1 : 2;
            K_run_rem = K_buf[K_run_idx - 3];
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t k;
    for (k = 2;; k++) {
        K_ensure(k + n - 1);
        uint64_t i;
        for (i = 0; i < n; i++) {
            if (K_buf[k - 1 + i] != K_buf[i]) break;
        }
        if (i == n) return (seq_t)k;
    }
}
