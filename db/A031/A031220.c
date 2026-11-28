/*
 * A031220  Position of n-th 0 in A031219.
 * https://oeis.org/A031220
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n-th 0 in the base-5 Champernowne digit
 *            string A031219; computed by locating the digit block, then
 *            binary search on the number with digit counting
 * Range:     u8 n <= 33, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A031220_pw5(int e) {
    seq_t r = 1;
    for (int i = 0; i < e; i++) r *= 5;
    return r;
}

/* zeros in all k-digit base-5 numbers in [5^(k-1), m) */
static seq_t A031220_g(seq_t m, int k) {
    int d[300];
    seq_t t = m;
    for (int i = k - 1; i >= 0; i--) {
        d[i] = (int)(t % 5);
        t /= 5;
    }
    seq_t total = 0, pref = 0;
    for (int i = 0; i < k; i++) {
        int rem = k - 1 - i;
        seq_t p = A031220_pw5(rem);
        seq_t freeZ = rem > 0 ? (seq_t)rem * (p / 5) : (seq_t)0;
        for (int c = (i == 0 ? 1 : 0); c < d[i]; c++) {
            total += (pref + (seq_t)(c == 0 ? 1 : 0)) * p + freeZ;
        }
        if (d[i] == 0) pref++;
    }
    return total;
}

seq_t a(idx_t n) {
    seq_t r = (seq_t)n;
    seq_t before = 0;
    int k = 1;
    for (;; k++) {
        seq_t zk = 0;
        if (k >= 2) zk = (seq_t)(k - 1) * 4 * A031220_pw5(k - 2);
        if (r <= zk) break;
        r -= zk;
        before += (seq_t)k * 4 * A031220_pw5(k - 1);
    }
    seq_t base = A031220_pw5(k - 1);
    seq_t lo = base, hi = base * 5 - 1;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (A031220_g(mid, k) < r) lo = mid;
        else hi = mid - 1;
    }
    seq_t m = lo;
    seq_t j = r - A031220_g(m, k);
    int d[300];
    seq_t t = m;
    for (int i = k - 1; i >= 0; i--) {
        d[i] = (int)(t % 5);
        t /= 5;
    }
    int idx = 0;
    for (int i = 0; i < k; i++) {
        if (d[i] == 0) {
            j--;
            if (j == 0) { idx = i + 1; break; }
        }
    }
    return before + (m - base) * (seq_t)k + (seq_t)idx;
}
