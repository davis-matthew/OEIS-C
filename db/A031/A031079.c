/*
 * A031079  Position of n-th 2 in A031076.
 * https://oeis.org/A031079
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in the base-9 Champernowne
 *            string A031076. Count digit-2 occurrences per digit-length
 *            block, then binary-search for the number that holds the n-th 2
 * Range:     u8 n <= 31, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* number of digit 2s in base-9 representations of 0..N (inclusive) */
static seq_t A031079_cnt2(seq_t N)
{
    seq_t total = 0;
    seq_t w = 1;
    for (;;) {
        seq_t q = N / w;
        if (q == 0) break;
        seq_t high = q / 9;
        seq_t cur = q % 9;
        seq_t low = N % w;
        total += high * w;
        if (cur > 2) total += w;
        else if (cur == 2) total += low + 1;
        if (q < 9) break;
        w *= 9;
    }
    return total;
}

seq_t a(idx_t n)
{
    seq_t k = (seq_t)n;
    seq_t before = 0;
    seq_t pow9 = 1;
    int L = 1;
    for (;; ++L) {
        /* digit 2s among all L-digit base-9 numbers */
        seq_t cnt = pow9;
        if (L > 1) cnt += (seq_t)(L - 1) * 8 * (pow9 / 9);
        if (k > cnt) {
            k -= cnt;
            before += (seq_t)8 * pow9 * (seq_t)L;
            pow9 *= 9;
        } else break;
    }
    seq_t base = A031079_cnt2(pow9 - 1);
    seq_t lo = pow9, hi = pow9 * 9 - 1;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A031079_cnt2(mid) - base >= k) hi = mid;
        else lo = mid + 1;
    }
    seq_t m = lo;
    seq_t r = k - (A031079_cnt2(m - 1) - base);
    unsigned char dg[160];
    seq_t t = m;
    for (int i = 0; i < L; ++i) {
        dg[i] = (unsigned char)(long long)(t % 9);
        t /= 9;
    }
    int d = 0;
    for (int i = L - 1; i >= 0; --i) {
        if (dg[i] == 2) {
            if (r == 1) { d = L - 1 - i; break; }
            --r;
        }
    }
    return before + (m - pow9) * (seq_t)L + (seq_t)(d + 1);
}
