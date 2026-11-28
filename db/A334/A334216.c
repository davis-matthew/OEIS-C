/*
 * A334216  a(n) is the number of distinct terms in the n-th row of A334215.
 * https://oeis.org/A334216
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of distinct values of T(n,k) = Product_{p^e||n}
 *            p^floor(e/k) over k >= 1; T(n,k) is nonincreasing in k, so count
 *            the changes
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t pr[20];
    unsigned ex[20];
    int cnt = 0;
    uint64_t m = (uint64_t)n;
    uint64_t p;
    unsigned maxe = 0;
    int i;
    unsigned k;
    uint64_t prev = 0;
    unsigned long long distinct = 0;

    if (m == 0) return (seq_t)0;

    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) { m /= p; e++; }
            pr[cnt] = p; ex[cnt] = e; cnt++;
            if (e > maxe) maxe = e;
        }
    }
    if (m > 1) {
        pr[cnt] = m; ex[cnt] = 1; cnt++;
        if (maxe < 1) maxe = 1;
    }

    for (k = 1; k <= maxe + 1; k++) {
        uint64_t v = 1;
        for (i = 0; i < cnt; i++) {
            unsigned q = ex[i] / k;
            while (q--) v *= pr[i];
        }
        if (k == 1 || v != prev) distinct++;
        prev = v;
    }
    return (seq_t)distinct;
}
