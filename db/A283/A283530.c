/*
 * A283530  The number of reduced phi-partitions of n.
 * https://oeis.org/A283530
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of partitions of n into >=2 parts from
 *            {1,2,6,30,210,...} (A002110) with sum of phi(parts) = phi(n);
 *            counted by enumerating multiplicities of the parts >= 6 and
 *            solving for the 2s and 1s
 * Range:     u8 n <= 385, u16 n <= 3037, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A283530_s[24];
static uint64_t A283530_w[24];
static int A283530_k;

static seq_t A283530_rec(int k, uint64_t remD, uint64_t remS)
{
    if (k == 0) {
        /* x2 = remD must satisfy 2*x2 <= remS (the rest are 1s) */
        return (remD <= remS / 2) ? (seq_t)1 : (seq_t)0;
    }
    seq_t total = 0;
    uint64_t x = 0;
    for (;;) {
        total += A283530_rec(k - 1, remD - x * A283530_w[k], remS - x * A283530_s[k]);
        if (A283530_w[k] * (x + 1) > remD || A283530_s[k] * (x + 1) > remS)
            break;
        x++;
    }
    return total;
}

seq_t a(idx_t n)
{
    static const uint64_t pr[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67};
    uint64_t N = (uint64_t)n;
    uint64_t prod = 1, ph = 1;
    int cnt = 0;
    int i;
    int simple = (N == 1);
    uint64_t m, p, phi;
    seq_t res;

    /* parts: index 0 -> 2, index 1 -> 6, ... */
    for (i = 0; i < 19; i++) {
        if (prod > N / pr[i]) break;
        prod *= pr[i];
        ph *= (pr[i] - 1);
        if (prod > N) break;
        A283530_s[cnt] = prod;
        A283530_w[cnt] = prod - ph;
        cnt++;
        if (prod == N) simple = 1;
    }
    A283530_k = cnt;
    if (cnt == 0) return 0;

    /* phi(n) */
    phi = 1;
    m = N;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            m /= p;
            phi *= (p - 1);
            while (m % p == 0) { m /= p; phi *= p; }
        }
    }
    if (m > 1) phi *= (m - 1);

    res = A283530_rec(cnt - 1, N - phi, N);
    if (simple) res -= 1;
    return res;
}
