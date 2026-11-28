/*
 * A324540  Numbers not in range of A324580.
 * https://oeis.org/A324540
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with no m such that m*A276086(m) = k (A324580
 *            range complement); found by search, testing divisors of k
 * Range:     u8 n <= 246, u16 n <= 19955, u32 n <= 19955, u64 n <= 19955,
 *            u128 n <= 19955, big any n
 * Validated: full, pass, 19955 terms through n = 19955 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A324540_eq(uint64_t m, uint64_t t)
{
    static const uint64_t pr[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};
    uint64_t r = 1;
    int i = 0;
    while (m > 0) {
        if (i >= 20) return false;
        uint64_t p = pr[i++];
        uint64_t d = m % p;
        m /= p;
        for (uint64_t j = 0; j < d; ++j) {
            if (r > t / p) return false;
            r *= p;
        }
    }
    return r == t;
}

static bool A324540_inrange(uint64_t k)
{
    for (uint64_t m = 1; m <= k / m; ++m) {
        if (k % m == 0) {
            uint64_t q = k / m;
            if (A324540_eq(m, q)) return true;
            if (q != m && A324540_eq(q, m)) return true;
        }
    }
    return false;
}

seq_t a(idx_t n)
{
    static uint64_t cache[20000];
    static uint64_t cnt = 0;
    static uint64_t next = 1;
    uint64_t N = (uint64_t)n;
    while (cnt < N && cnt < 20000) {
        if (!A324540_inrange(next)) cache[cnt++] = next;
        next++;
    }
    if (N <= cnt) return (seq_t)cache[N - 1];
    /* beyond cache: continue search without storing */
    uint64_t c = cnt, k = next;
    for (;; k++) {
        if (!A324540_inrange(k)) {
            c++;
            if (c == N) return (seq_t)k;
        }
    }
}
