/*
 * A020950  a(n) = k-1, where k is smallest number such that A002487(k) = n.
 * https://oeis.org/A020950
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-1 where k is the smallest index with A002487(k) = n;
 *            found by searching fractions n/m (gcd(n,m)=1) in the Calkin-Wilf
 *            tree, where s(k)/s(k+1) is the fraction at index k, and taking
 *            the shortest/smallest path index
 * Range:     u8 n <= 27, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static long A020950_len(uint64_t p, uint64_t q) {
    long L = 0;
    while (p != q) {
        if (p > q) p -= q; else q -= p;
        L++;
        if (p == 0 || q == 0) return -1;
    }
    return p == 1 ? L : -1;
}

static seq_t A020950_val(uint64_t p, uint64_t q, long L) {
    seq_t k = 0;
    seq_t w = 1;
    while (p != q) {
        if (p > q) { p -= q; k += w; } else { q -= p; }
        w = w * 2;
    }
    (void)L;
    return k + w;
}

seq_t a(idx_t n) {
    if (n <= 1) return 0;
    long best = -1;
    uint64_t m;
    for (m = 1; m <= n; m++) {
        long L = A020950_len((uint64_t)n, m);
        if (L < 0) continue;
        if (best < 0 || L < best) best = L;
    }
    bool have = false;
    seq_t bestk = 0;
    for (m = 1; m <= n; m++) {
        long L = A020950_len((uint64_t)n, m);
        if (L != best) continue;
        seq_t k = A020950_val((uint64_t)n, m, L);
        if (!have || k < bestk) { bestk = k; have = true; }
    }
    return bestk - 1;
}
