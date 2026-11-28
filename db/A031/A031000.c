/*
 * A031000  Position of n-th 1 in A030998.
 * https://oeis.org/A031000
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (offset 0) of the n-th digit 1 in the base-7
 *            Champernowne string A030998; computed by counting 1-digits per
 *            place value, binary search on the number containing it
 * Range:     u8 n <= 35, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* number of digit 1s in base-7 representations of 0..N-1 */
static seq_t A031000_ones(seq_t N)
{
    seq_t total = 0;
    seq_t p = 1;
    while (p <= N) {
        seq_t p7 = p * 7;
        seq_t high = N / p7;
        seq_t rem = N % p7;
        total += high * p;
        if (rem > p) {
            seq_t e = rem - p;
            total += (e > p) ? p : e;
        }
        p = p7;
    }
    return total;
}

seq_t a(idx_t n)
{
    seq_t nn = (seq_t)n;
    seq_t lo = 1, hi = nn * 7 + 7;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A031000_ones(mid + 1) >= nn)
            hi = mid;
        else
            lo = mid + 1;
    }
    seq_t M = lo;
    seq_t k = nn - A031000_ones(M);   /* k-th one inside M, 1-based */

    /* digits before M: '0' plus all digits of 1..M-1 */
    seq_t pos = 1;
    seq_t p = 1;
    int d = 1;
    while (p <= M - 1) {
        seq_t p7 = p * 7;
        seq_t top = p7 - 1;
        if (top > M - 1) top = M - 1;
        pos += (top - p + 1) * (seq_t)d;
        p = p7;
        d++;
    }

    /* digits of M, msb first */
    int digs[400];
    int len = 0;
    seq_t t = M;
    while (t > 0) {
        digs[len++] = (int)(t % 7);
        t /= 7;
    }
    long long kk = (long long)k;
    int idx = 0;
    for (int i = len - 1; i >= 0; i--) {
        if (digs[i] == 1) {
            kk--;
            if (kk == 0) break;
        }
        idx++;
    }
    return pos + (seq_t)idx;
}
