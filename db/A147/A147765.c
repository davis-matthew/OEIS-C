/*
 * A147765  a(n) = A147666(n+3) if A147666(n+3) is not a multiple of 5 or 7,
 *          otherwise a(n) = 0.
 * https://oeis.org/A147765
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, less, easy
 * Formula:   a(n) = A147666(n+3) if A147666(n+3) mod 5 != 0 and mod 7 != 0,
 *            else 0; where A147666(m) = 0 if m%3==0, 6*floor(m/3)+1 if
 *            m%3==1, 6*floor(m/3)+5 if m%3==2
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A147666_a(idx_t n) {
    seq_t k = (seq_t)(n / 3);
    idx_t r = n % 3;
    if (r == 0) {
        return 0;
    } else if (r == 1) {
        return k * 6 + 1;
    } else {
        return k * 6 + 5;
    }
}

seq_t a(idx_t n) {
    seq_t v = A147666_a(n + 3);
    if (v % 5 == 0 || v % 7 == 0) {
        return 0;
    }
    return v;
}
