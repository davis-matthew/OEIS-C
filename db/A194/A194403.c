/*
 * A194403  (A194402)/2.
 * https://oeis.org/A194403
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A194402(n)/2; A194402 found by search: m even with
 *            #{k<=m: {k*phi}<1/2} = m/2, using exact integer test
 *            floor(2k*phi) = k + isqrt(5k^2) even
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A194403_vals = NULL;
static size_t A194403_cap = 0;
static uint64_t A194403_len = 0;
static uint64_t A194403_k = 0;
static long long A194403_bal = 0;

static uint64_t A194403_isqrt(unsigned __int128 x)
{
    if (x == 0) return 0;
    unsigned __int128 r = x, y = (r + 1) / 2;
    while (y < r) { r = y; y = (r + x / r) / 2; }
    return (uint64_t)r;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A194403_len < n) {
        uint64_t k = ++A194403_k;
        uint64_t s = A194403_isqrt((unsigned __int128)5 * k * k);
        if (((k + s) & 1ULL) == 0) ++A194403_bal; else --A194403_bal;
        if ((k & 1ULL) == 0 && A194403_bal == 0) {
            if (A194403_len >= A194403_cap) {
                size_t nc = A194403_cap ? A194403_cap * 2 : 64;
                A194403_vals = (uint64_t *)realloc(A194403_vals, nc * sizeof(uint64_t));
                A194403_cap = nc;
            }
            A194403_vals[A194403_len++] = k / 2;
        }
    }
    return (seq_t)A194403_vals[n - 1];
}
