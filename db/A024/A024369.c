/*
 * A024369  s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n+1-k), where k = [ (n+1)/2 ],
 *          s = A023532, t = (1, p(1), p(2), ...).
 * https://oeis.org/A024369
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..floor((n+1)/2)} s(i)*t(n+1-i), where s =
 *            A023532 (s(i) = 0 iff i = m*(m+3)/2, else 1) and t(1) = 1, t(j)
 *            = prime(j-1) for j >= 2
 * Range:     u8 n <= 18, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    /* t[1..N]: t[1] = 1, t[j] = (j-1)-th prime */
    uint64_t *t = (uint64_t *)malloc((N + 2) * sizeof(uint64_t));
    t[1] = 1;
    size_t cnt = 1;
    uint64_t cand = 2;
    while (cnt < N) {
        int isp = 1;
        for (size_t j = 2; j <= cnt; j++) {
            uint64_t p = t[j];
            if (p * p > cand) break;
            if (cand % p == 0) { isp = 0; break; }
        }
        if (isp) t[++cnt] = cand;
        cand++;
    }

    size_t K = (size_t)((n + 1) / 2);
    seq_t sum = 0;
    size_t m = 1;
    size_t z = 2; /* next index i with s(i) = 0: m*(m+3)/2 */
    for (size_t i = 1; i <= K; i++) {
        if (i == z) {
            m++;
            z = m * (m + 3) / 2;
            continue;
        }
        sum += (seq_t)t[N + 1 - i];
    }
    free(t);
    return sum;
}
