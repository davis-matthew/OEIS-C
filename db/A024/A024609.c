/*
 * A024609  Positions of odd numbers in A003136.
 * https://oeis.org/A024609
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (offset 0 term = 1) of the n-th odd Loeschian
 *            number in A003136; found by a search with a trial-division
 *            Loeschian test
 * Range:     u8 n <= 58, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static int A003136_is_loeschian(seq_t m) {
    if (m == 0) return 1;
    seq_t n = m;
    for (seq_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            if (p % 3 == 2) {
                seq_t e = 0;
                while (n % p == 0) {
                    e++;
                    n /= p;
                }
                if (e % 2 != 0) return 0;
            } else {
                while (n % p == 0) n /= p;
            }
        }
    }
    if (n > 1 && n % 3 == 2) return 0;
    return 1;
}

seq_t a(idx_t n) {
    idx_t odd_count = 0;
    seq_t pos = 0;
    seq_t val = 0;
    while (1) {
        if (A003136_is_loeschian(val)) {
            pos++;
            if (val % 2 == 1) {
                odd_count++;
                if (odd_count == n) return pos;
            }
        }
        val++;
    }
}
