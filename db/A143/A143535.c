/*
 * A143535  Triangle read by rows, A122414 * A000012; 1<=k<=n.
 * https://oeis.org/A143535
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n} [j is prime and j | n], i.e. the number of
 *            distinct primes p dividing n with p >= k; read by rows, 1 <= k
 *            <= n. (Row sums are A008472(n).)
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n) {
    if (n == 0) return 0;
    /* find smallest r with r(r+1)/2 >= n */
    uint64_t lo = 1, hi = 1ULL << 33;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 t = (unsigned __int128)mid * (mid + 1) / 2;
        if (t >= (unsigned __int128)n) hi = mid;
        else lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t prev = (uint64_t)((unsigned __int128)(r - 1) * r / 2);
    uint64_t k = (uint64_t)n - prev;

    /* count distinct prime divisors p of r with p >= k */
    uint64_t m = r, cnt = 0;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            if (p >= k) cnt++;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1 && m >= k) cnt++;
    return (seq_t)cnt;
}
