/*
 * A076412  Number of n's in A076411.
 * https://oeis.org/A076412
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = A001597(n+1) - A001597(n) for n >= 1, where
 *            A001597 lists the perfect powers (value n appears once for each
 *            m with A076411(m) = n). Computed by binary search on the Moebius
 *            perfect-power counting function
 * Range:     u8 n <= 155, u16 n <= 10488, u32 n <= 10488, u64 n <= 10488,
 *            u128 n <= 10488, big any n
 * Validated: full, pass, 10489 terms through n = 10488 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A076412_mu(int k) {
    int r = 1;
    for (int p = 2; p * p <= k; p++) {
        if (k % p == 0) {
            k /= p;
            if (k % p == 0) return 0;
            r = -r;
        }
    }
    if (k > 1) r = -r;
    return r;
}

static bool A076412_pow_le(uint64_t b, int k, uint64_t x) {
    uint64_t r = 1;
    for (int i = 0; i < k; i++) {
        if (r > x / b) return false;
        r *= b;
    }
    return true;
}

static uint64_t A076412_iroot(uint64_t x, int k) {
    if (x == 0) return 0;
    uint64_t lo = 1, hi = (k == 2) ? ((uint64_t)1 << 32) : ((uint64_t)1 << (64 / k + 1));
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (A076412_pow_le(mid, k, x)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

/* number of perfect powers <= x (including 1) */
static uint64_t A076412_count(uint64_t x) {
    long long c = 1;
    for (int k = 2; k < 64; k++) {
        uint64_t r = A076412_iroot(x, k);
        if (r < 2) break;
        c -= (long long)A076412_mu(k) * (long long)(r - 1);
    }
    return (uint64_t)c;
}

/* m-th perfect power, m >= 1 */
static uint64_t A076412_nth(uint64_t m) {
    if (m <= 1) return 1;
    uint64_t lo = 1, hi = m * m;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A076412_count(mid) >= m) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    uint64_t d = A076412_nth((uint64_t)n + 1) - A076412_nth((uint64_t)n);
    return (seq_t)d;
}
