/*
 * A038834  Past of komet 'k2' (A038807).
 * https://oeis.org/A038834
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, nice
 * Formula:   a(0) = 2; a(n) = A006852(a(n-1)). A006852(m) is found by
 *            simulating Kimberling's expulsion for the number m. First, the
 *            steps where m's position p is >= 2i (p -> p-1) are skipped in
 *            O(1). After that, let P = 2p+1 and M = 4i+3. Each step is P ->
 *            |2P - M|, M -> M+4, and m is expelled at step i = (M...
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 14, u64 n <= 14, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 14 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A006852_fast(uint64_t m)
{
    uint64_t cnt, i, p;
    int64_t P, M;
    if (m <= 1)
        return 1;
    /* steps j = 0..floor((m-2)/3) have p = m-j >= 2(1+j) = 2i: p just decrements */
    cnt = (m - 2) / 3 + 1;
    i = 1 + cnt;
    p = m - cnt;          /* now 1 <= p <= 2i-1 and stays so */
    P = (int64_t)(2 * p + 1);
    M = (int64_t)(4 * i + 3);
    for (;;) {
        int64_t x = 2 * P - M;
        int64_t s;
        if (x == -1)
            return (uint64_t)((M - 3) / 4);
        s = x >> 63;
        P = (x ^ s) - s;
        M += 4;

        x = 2 * P - M;
        if (x == -1)
            return (uint64_t)((M - 3) / 4);
        s = x >> 63;
        P = (x ^ s) - s;
        M += 4;
    }
}

seq_t a(idx_t n)
{
    static uint64_t memo[64];
    static unsigned cnt = 0;
    uint64_t v;
    idx_t k;
    if (cnt == 0) {
        memo[0] = 2;
        cnt = 1;
    }
    if (n < 64) {
        while (cnt <= (unsigned)n) {
            memo[cnt] = A006852_fast(memo[cnt - 1]);
            cnt++;
        }
        return (seq_t)memo[n];
    }
    while (cnt < 64) {
        memo[cnt] = A006852_fast(memo[cnt - 1]);
        cnt++;
    }
    v = memo[63];
    for (k = 64; k <= n; k++)
        v = A006852_fast(v);
    return (seq_t)v;
}
