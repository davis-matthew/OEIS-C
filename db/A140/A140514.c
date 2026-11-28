/*
 * A140514  a(n) = A000931(n+4) - A010060(n).
 * https://oeis.org/A140514
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000931(n+4) - A010060(n), where A000931(n) =
 *            A000931(n-2) + A000931(n-3) with A000931(0) = 1, A000931(1) =
 *            A000931(2) = 0, and A010060(n) = (binary digit sum of n) mod 2
 * Range:     u8 n <= 21, u16 n <= 41, u32 n <= 81, u64 n <= 159,
 *            u128 n <= 317, big any n
 * Validated: full, pass, 5001 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A000931_a(idx_t n) {
    if (n == 0) return 1;
    if (n == 1 || n == 2) return 0;
    seq_t prev3 = 1;
    seq_t prev2 = 0;
    seq_t prev1 = 0;
    seq_t curr = 0;
    for (idx_t i = 3; i <= n; i++) {
        curr = prev2 + prev3;
        prev3 = prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return curr;
}

static seq_t A010060_a(idx_t n) {
    seq_t res = 0;
    idx_t x = n;
    while (x) {
        res ^= 1;
        x &= x - 1;
    }
    return res;
}

seq_t a(idx_t n) {
    return A000931_a(n + 4) - A010060_a(n);
}
