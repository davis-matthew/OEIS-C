/*
 * A364568  a(n) = A290077(n) - A364567(n).
 * https://oeis.org/A364568
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(0) = 1; for n > 0, a(n) = A000010(A005940(1+n)) - 2^A033265(n)
 * Range:     i8 n <= 51, i16 n <= 471, i32 n <= 12271, i64 n <= 16383,
 *            i128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static idx_t A364568_cnt(idx_t n) {
    idx_t decreases = 0;
    idx_t i = 0;
    idx_t prev = n & 1ULL;
    for (idx_t t = n >> 1; t; t >>= 1) {
        idx_t cur = t & 1ULL;
        if (prev == 1 && cur == 0) decreases++;
        prev = cur;
        i++;
    }
    return i - decreases;
}

static uint64_t A364568_prime(int k) { /* k-th prime, k >= 1 */
    static uint64_t cache[80];
    if (k < 80 && cache[k]) return cache[k];
    uint64_t p = 1;
    int c = 0;
    while (c < k) {
        p++;
        bool ok = true;
        for (uint64_t d = 2; d * d <= p; d++)
            if (p % d == 0) { ok = false; break; }
        if (ok) c++;
    }
    if (k < 80) cache[k] = p;
    return p;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    idx_t m = n; /* (1+n) - 1 */
    seq_t phi = 1;
    int i = 1;
    unsigned char seen[80];
    for (int k = 0; k < 80; k++) seen[k] = 0;
    while (m > 0) {
        if (m & 1) {
            seq_t p = (seq_t)A364568_prime(i);
            if (seen[i]) phi *= p;
            else { phi *= (p - 1); seen[i] = 1; }
            m = (m - 1) / 2;
        } else {
            m /= 2;
            i++;
        }
    }
    idx_t e = A364568_cnt(n);
    seq_t r = 1;
    for (idx_t k = 0; k < e; k++) r *= 2;
    return phi - r;
}
