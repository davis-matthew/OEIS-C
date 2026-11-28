/*
 * A369666  Numbers k > 1 for which A276085(A003415(k)) == k (mod 4), where
 *          A003415 is the arithmetic derivative, and A276085 is the primorial
 *          base log-function.
 * https://oeis.org/A369666
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k > 1 with A276085(A003415(k)) == k (mod 4). Search
 *            over k. Mod 4, A276085(m) = v2(m) + 2*(number of odd prime
 *            factors of m with multiplicity)
 * Range:     u8 n <= 69, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A369666_deriv(uint64_t k) {
    uint64_t rem = k, res = 0;
    for (uint64_t p = 2; p * p <= rem; p++) {
        if (rem % p == 0) {
            uint64_t e = 0;
            while (rem % p == 0) { rem /= p; e++; }
            res += (k / p) * e;
        }
    }
    if (rem > 1) res += k / rem;
    return res;
}

static unsigned A369666_log_mod4(uint64_t m) {
    if (m <= 1) return 0;
    unsigned v2 = 0, odd = 0;
    while ((m & 1) == 0) { m >>= 1; v2++; }
    for (uint64_t p = 3; p * p <= m; p += 2) {
        while (m % p == 0) { m /= p; odd++; }
    }
    if (m > 1) odd++;
    return (v2 + 2 * odd) & 3;
}

static int A369666_ok(uint64_t k) {
    uint64_t d = A369666_deriv(k);
    return A369666_log_mod4(d) == (unsigned)(k & 3);
}

static idx_t A369666_last_n = 0;
static uint64_t A369666_last_k = 1;

seq_t a(idx_t n) {
    if (n < A369666_last_n || A369666_last_n == 0) {
        A369666_last_n = 0;
        A369666_last_k = 1;
    }
    idx_t cnt = A369666_last_n;
    uint64_t k = A369666_last_k;
    while (cnt < n) {
        k++;
        if (A369666_ok(k)) cnt++;
    }
    A369666_last_n = cnt;
    A369666_last_k = k;
    return (seq_t)k;
}
