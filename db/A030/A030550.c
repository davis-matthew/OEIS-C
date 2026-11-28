/*
 * A030550  Position of n-th 1 in A030548.
 * https://oeis.org/A030550
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 1 in the concatenation of
 *            base-6 representations of 1,2,3,... (A030548); computed by
 *            counting 1-digits per block of equal-length numbers, then binary
 *            search
 * Range:     u8 n <= 12, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* number of digit 1s in base-6 expansions of all integers 0..x-1 */
static seq_t A030550_ones_below(seq_t x)
{
    seq_t total = 0;
    seq_t pw = 1;
    while (pw <= x) {
        seq_t blk = pw * 6;
        seq_t full = x / blk;
        seq_t r = x % blk;
        total += full * pw;
        if (r > pw) {
            seq_t t = r - pw;
            if (t > pw) t = pw;
            total += t;
        }
        pw *= 6;
    }
    return total;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t k = (seq_t)n;
    seq_t pos = 0;
    seq_t start = 1;
    idx_t L = 1;
    while (1) {
        seq_t end = start * 6;
        seq_t fs = A030550_ones_below(start);
        seq_t ones = A030550_ones_below(end) - fs;
        if (k <= ones) {
            seq_t lo = start, hi = end - 1;
            while (lo < hi) {
                seq_t mid = lo + (hi - lo) / 2;
                if (A030550_ones_below(mid + 1) - fs >= k) hi = mid;
                else lo = mid + 1;
            }
            seq_t m = lo;
            seq_t r = k - (A030550_ones_below(m) - fs);
            seq_t pw = start;
            for (idx_t i = 0; i < L; ++i) {
                seq_t d = (m / pw) % 6;
                if (d == 1) {
                    --r;
                    if (r == 0) {
                        return pos + (m - start) * (seq_t)L + (seq_t)i + 1;
                    }
                }
                pw /= 6;
            }
            return 0;
        }
        k -= ones;
        pos += (end - start) * (seq_t)L;
        start = end;
        ++L;
    }
}
