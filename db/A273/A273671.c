/*
 * A273671  Permutation of natural numbers: a(n) = A270436(A007305(n+1)) *
 *          A270437(A047679(n-1)).
 * https://oeis.org/A273671
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = A270436(A007305(n+1)) * A270437(A047679(n-1));
 *            A047679(n-1) is the Stern-Brocot denominator at position n, i.e.
 *            the A007305 numerator at the mirrored position in the same row
 * Range:     u8 n <= 9, u16 n <= 41, u32 n <= 1162, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static uint64_t sb_num(idx_t k)
{
    /* numerator of the Stern-Brocot entry for index k >= 1 (A007305(k+1)) */
    int m = 0;
    while ((k >> (m + 1)) != 0) m++;
    idx_t p = k - ((idx_t)1 << m);
    uint64_t ln = 0, ld = 1, rn = 1, rd = 1;
    for (int b = m - 1; b >= 0; b--) {
        uint64_t mn = ln + rn, md = ld + rd;
        if ((p >> b) & 1) { ln = mn; ld = md; }
        else { rn = mn; rd = md; }
    }
    return ln + rn;
}

static seq_t pw_pow(uint64_t p, uint64_t e)
{
    seq_t r = 1;
    seq_t b = (seq_t)p;
    while (e) {
        if (e & 1) r *= b;
        e >>= 1;
        if (e) b *= b;
    }
    return r;
}

/* A065621(e) = A048724(e-1) XOR 1 = ((e-1) XOR 2(e-1)) XOR 1 */
static uint64_t exp_436(uint64_t e)
{
    return ((e - 1) ^ ((e - 1) << 1)) ^ 1;
}

/* mode 0: A270436 exponents, mode 1: A270437 exponents */
static seq_t f_mult(uint64_t m, int mode)
{
    seq_t res = 1;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            uint64_t ex = mode ? (e ^ (e << 1)) : exp_436(e);
            res *= pw_pow(p, ex);
        }
    }
    if (m > 1) {
        uint64_t ex = mode ? (uint64_t)3 : (uint64_t)1;
        res *= pw_pow(m, ex);
    }
    return res;
}

seq_t a(idx_t n)
{
    int m = 0;
    while ((n >> (m + 1)) != 0) m++;
    idx_t p = n - ((idx_t)1 << m);
    idx_t pr = ((idx_t)1 << m) - 1 - p;
    uint64_t num = sb_num(n);
    uint64_t den = sb_num(((idx_t)1 << m) + pr);
    return f_mult(num, 0) * f_mult(den, 1);
}
