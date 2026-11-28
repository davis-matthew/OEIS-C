/*
 * A126069  Generates A001350, the associated Mersenne numbers;
 *          A001350(n)=Product[a(d)] for d|n.
 * https://oeis.org/A126069
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{d|n} A001350(n/d)^mu(d), with A001350(n) =
 *            Lucas(n) - 1 - (-1)^n (Mobius inversion of A001350(n) =
 *            Product_{d|n} a(d))
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 25, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A126069_assoc(idx_t n) {
    if (n == 0) return (seq_t)0;
    seq_t prev = (seq_t)2, cur = (seq_t)1;
    for (idx_t i = 1; i < n; i++) {
        seq_t nx = cur + prev;
        prev = cur;
        cur = nx;
    }
    if (n % 2 == 0) return cur - 2;
    return cur;
}

seq_t a(idx_t n) {
    idx_t pr[24];
    int k = 0;
    idx_t m = n;
    for (idx_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            pr[k++] = p;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) pr[k++] = m;

    seq_t num = (seq_t)1, den = (seq_t)1;
    for (unsigned mask = 0; mask < (1u << k); mask++) {
        idx_t d = 1;
        int bits = 0;
        for (int i = 0; i < k; i++) {
            if (mask & (1u << i)) {
                d *= pr[i];
                bits++;
            }
        }
        seq_t v = A126069_assoc(n / d);
        if (bits % 2 == 0) num = num * v;
        else den = den * v;
    }
    return num / den;
}
