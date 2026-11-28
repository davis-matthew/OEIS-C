/*
 * A088199  Primes where the difference sequence (A088197) of LQnR(p_n)
 *          (A088196) is <= 0.
 * https://oeis.org/A088199
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p with LQnR(p) <= LQnR(previous prime), where
 *            LQnR(p) = A088196 = largest quadratic non-residue mod p; found
 *            by search (only p == 1 mod 8 can qualify)
 * Range:     u8 n <= 3, u16 n <= 43, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A088199_pm(uint64_t a, uint64_t e, uint64_t m) {
    uint64_t r = 1 % m;
    a %= m;
    while (e) {
        if (e & 1) r = (uint64_t)((unsigned __int128)r * a % m);
        a = (uint64_t)((unsigned __int128)a * a % m);
        e >>= 1;
    }
    return r;
}

static bool A088199_isp(uint64_t n) {
    if (n < 2) return false;
    static const uint64_t sp[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
    for (int i = 0; i < 12; i++) {
        if (n == sp[i]) return true;
        if (n % sp[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        uint64_t x = A088199_pm(sp[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = (uint64_t)((unsigned __int128)x * x % n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

/* largest quadratic non-residue below odd prime p */
static uint64_t A088199_lnr(uint64_t p) {
    if (p == 2) return 1;
    if ((p & 3) == 3) return p - 1;
    for (uint64_t k = 2; k < p; k++)
        if (A088199_pm(k, (p - 1) / 2, p) == p - 1) return p - k;
    return 1;
}

seq_t a(idx_t n) {
    idx_t cnt = 0;
    uint64_t p = 1;
    for (;;) {
        p += 8;
        if (!A088199_isp(p)) continue;
        uint64_t q = p - 1;
        while (!A088199_isp(q)) --q;
        if (A088199_lnr(p) <= A088199_lnr(q)) {
            if (++cnt == n) return (seq_t)p;
        }
    }
}
