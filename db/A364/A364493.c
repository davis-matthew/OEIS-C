/*
 * A364493  a(n) = A364491(n) * A364492(n).
 * https://oeis.org/A364493
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A364491(n)*A364492(n) = (n/g) * (A163511(n)/g), g =
 *            gcd(n, A163511(n)); A163511(0)=1, A163511(n) = p(r) *
 *            Product_{i=1..r} p(i)^(b_i - b_{i-1} - 1), r = A000120(n), b_i =
 *            1-based position of i-th set bit
 * Range:     u8 n <= 10, u16 n <= 66, u32 n <= 1030, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A364493_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static seq_t A364493_A163511(idx_t n)
{
    if (n == 0) return (seq_t)1;
    uint32_t pr[70];
    int np = 0;
    for (uint32_t c = 2; np < 66; c++) {
        int ok = 1;
        for (int j = 0; j < np && pr[j] * pr[j] <= c; j++) {
            if (c % pr[j] == 0) { ok = 0; break; }
        }
        if (ok) pr[np++] = c;
    }
    int cnt = 0;
    idx_t pos[64];
    idx_t bitpos = 1;
    idx_t tmp = n;
    while (tmp) {
        if (tmp & 1) pos[cnt++] = bitpos;
        ++bitpos;
        tmp >>= 1;
    }
    seq_t result = (seq_t)pr[cnt - 1];
    idx_t prev = 0;
    for (int i = 0; i < cnt; ++i) {
        idx_t ex = pos[i] - prev - 1;
        for (idx_t e = 0; e < ex; ++e) result *= (seq_t)pr[i];
        prev = pos[i];
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t A = A364493_A163511(n);
    seq_t g = A364493_gcd((seq_t)n, A);
    return ((seq_t)n / g) * (A / g);
}
