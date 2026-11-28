/*
 * A101085  Diagonal below the main diagonal of A083796, i.e., a(n) =
 *          A083796(n, n-1).
 * https://oeis.org/A101085
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  easy, nonn, less
 * Formula:   a(n) = least k >= n-1 with n | k + (n-1)(n-2)/2 and A048671(n-1)
 *            | k; found by searching k = L*m, L = A048671(n-1)
 * Range:     u8 n <= 33, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A101085_A048671_a(uint64_t nn)
{
    if (nn <= 1) return (seq_t)1;
    uint64_t p = 0;
    if (nn % 2 == 0) {
        p = 2;
    } else {
        for (uint64_t d = 3; d * d <= nn; d += 2) {
            if (nn % d == 0) { p = d; break; }
        }
    }
    if (p == 0) p = nn;
    uint64_t t = nn;
    while (t % p == 0) t /= p;
    if (t == 1) return (seq_t)(nn / p);
    return (seq_t)nn;
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t L = A101085_A048671_a((uint64_t)(n - 1));
    seq_t T = ((N - 1) * (N - 2) / 2) % N;
    seq_t r = (N - T) % N;
    seq_t m = (N - 2) / L + 1;          /* smallest m with L*m > n-2 (conservative start) */
    if (m > 0 && L * (m - 1) > N - 2) m = m - 1;
    while (m > 0 && L * (m - 1) >= N - 1) m = m - 1;
    seq_t step = L % N;
    seq_t cur = ((L % N) * (m % N)) % N;
    for (idx_t i = 0; i <= n; i++) {
        if (L * m >= N - 1 && cur == r) return L * m;
        cur = (cur + step) % N;
        m = m + 1;
    }
    return (seq_t)0;
}
