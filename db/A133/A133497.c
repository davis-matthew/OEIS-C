/*
 * A133497  Numbers k such that A098572(k) - A098572(k-1) = 2.
 * https://oeis.org/A133497
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th k such that floor(Sum_{m=1..k} m^(1/m)) -
 *            floor(Sum_{m=1..k-1} m^(1/m)) = 2 (scan with running sum)
 * Range:     u8 n <= 16, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <math.h>
#include <stdint.h>

static idx_t *A133497_found = NULL;
static idx_t A133497_cnt = 0;
static idx_t A133497_cap = 0;
static idx_t A133497_k = 1;
static long double A133497_sum = 1.0L;
static long long A133497_prev = 1;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A133497_cnt < n) {
        idx_t k = ++A133497_k;
        A133497_sum += powl((long double)k, 1.0L / (long double)k);
        long long f = (long long)floorl(A133497_sum + 1e-13L);
        if (f - A133497_prev == 2) {
            if (A133497_cnt >= A133497_cap) {
                idx_t nc = A133497_cap ? A133497_cap * 2 : 64;
                idx_t *t = (idx_t *)realloc(A133497_found, nc * sizeof(idx_t));
                if (!t) return 0;
                A133497_found = t;
                A133497_cap = nc;
            }
            A133497_found[A133497_cnt++] = k;
        }
        A133497_prev = f;
    }
    return (seq_t)A133497_found[n - 1];
}
