/*
 * A324182  a(n) = A083254(A163511(n)), where A083254(n) = 2*phi(n) - n, the
 *          Möbius transform of the deficiency of n.
 * https://oeis.org/A324182
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, look
 * Formula:   a(n) = A083254(A163511(n)) = 2*phi(m) - m, m = A163511(n),
 *            computed from the prime factorization of m
 * Range:     i8 n <= 34, i16 n <= 258, i32 n <= 8206, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static void A324182_primes(uint64_t *pr, int cnt)
{
    int k = 0;
    uint64_t c = 2;
    while (k < cnt) {
        int ok = 1;
        for (int j = 0; j < k; j++) {
            if (pr[j] * pr[j] > c) break;
            if (c % pr[j] == 0) { ok = 0; break; }
        }
        if (ok) pr[k++] = c;
        c++;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;   /* A163511(0)=1, 2*phi(1)-1 = 1 */

    uint64_t pr[72];
    int ex[72];
    A324182_primes(pr, 72);
    for (int i = 0; i < 72; i++) ex[i] = 0;

    int cnt = 0;
    int prev = 0;
    int bitpos = 1;
    idx_t tmp = n;
    while (tmp) {
        if (tmp & 1) {
            ex[cnt] += bitpos - prev - 1;
            prev = bitpos;
            cnt++;
        }
        bitpos++;
        tmp >>= 1;
    }
    ex[cnt - 1] += 1;   /* extra factor p(r) */

    seq_t M = 1, phi = 1;
    for (int k = 0; k < cnt; k++) {
        for (int e = 0; e < ex[k]; e++) {
            M *= (seq_t)pr[k];
            if (e == 0) phi *= (seq_t)(pr[k] - 1);
            else phi *= (seq_t)pr[k];
        }
    }
    return 2 * phi - M;
}
