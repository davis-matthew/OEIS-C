/*
 * A182857  Smallest number that requires exactly n iterations to reach a
 *          fixed point under the x -> A181819(x) map.
 * https://oeis.org/A182857
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=1, a(1)=3; for n>=1, a(n+1) = Product_k prime(k)^(k-th
 *            largest prime index of a(n)) (inverse of A181819). Computed on
 *            exponent vectors; a(n) for n>=10 is astronomically large, so 0
 *            is returned there
 * Range:     u8 n <= 5, u16 n <= 6, u32 n <= 7, u64 n <= 7, u128 n <= 8,
 *            big any n
 * Validated: full, pass, 10 terms through n = 9 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define A182857_K 4096

static long long A182857_prime(int k)
{
    static long long pr[A182857_K + 1];
    static int cnt = 0;
    if (cnt == 0) {
        long long c = 2;
        while (cnt < A182857_K) {
            bool ok = true;
            for (long long d = 2; d * d <= c; d++)
                if (c % d == 0) { ok = false; break; }
            if (ok) pr[++cnt] = c;
            c++;
        }
    }
    return pr[k];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n > 9) return (seq_t)0;

    static long long ex[A182857_K + 2];
    static long long lst[A182857_K + 2];
    for (int i = 0; i < A182857_K + 2; i++) ex[i] = 0;
    ex[2] = 1;  /* a(1) = 3 = prime(2) */
    int maxk = 2;

    for (idx_t step = 1; step < n; step++) {
        int len = 0;
        for (int k = maxk; k >= 1; k--) {
            for (long long j = 0; j < ex[k]; j++) {
                if (len >= A182857_K) return (seq_t)0;
                lst[len++] = k;
            }
        }
        for (int i = 0; i < A182857_K + 2; i++) ex[i] = 0;
        for (int j = 0; j < len; j++) ex[j + 1] = lst[j];
        maxk = len;
    }

    seq_t res = (seq_t)1;
    for (int k = 1; k <= maxk; k++) {
        seq_t p = (seq_t)A182857_prime(k);
        for (long long j = 0; j < ex[k]; j++) res = res * p;
    }
    return res;
}
