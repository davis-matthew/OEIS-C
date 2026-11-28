/*
 * A165592  Partial sums of A165591.
 * https://oeis.org/A165592
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} Jacobi(k,59701), where 59701 = 227*263; the
 *            sum over a full period is 0, so a(n) = a(n mod 59701)
 * Range:     i8 n <= 16159, i16 n <= 59701, i32 n <= 59701, i64 n <= 59701,
 *            i128 n <= 59701, big any n
 * Validated: full, pass, 59702 terms through n = 59701 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A165592_qr(uint64_t k, uint64_t p, const unsigned char *tab)
{
    uint64_t r = k % p;
    if (r == 0) return 0;
    return tab[r] ? 1 : -1;
}

seq_t a(idx_t n)
{
    static unsigned char t1[227], t2[263];
    static int init = 0;
    if (!init) {
        for (uint64_t i = 1; i < 227; i++) t1[(i * i) % 227] = 1;
        for (uint64_t i = 1; i < 263; i++) t2[(i * i) % 263] = 1;
        init = 1;
    }
    uint64_t r = (uint64_t)n % 59701ULL;
    long long sum = 0;
    for (uint64_t k = 1; k <= r; k++) {
        int s1 = A165592_qr(k, 227, t1);
        if (s1 == 0) continue;
        int s2 = A165592_qr(k, 263, t2);
        sum += s1 * s2;
    }
    return (seq_t)sum;
}
