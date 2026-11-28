/*
 * A268824  Permutation of nonnegative integers: a(0) = 0, a(n) = 1 +
 *          A268822(A268718(n)-1).
 * https://oeis.org/A268824
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0, a(n) = 1 + A268822(A268718(n)-1), where A268718(0)=0,
 *            A268718(m) = 1 + A003188(A006068(m)-1)
 * Range:     u8 n <= 248, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A268824_b2g(seq_t b) {
    return b ^ (b >> 1);
}

static seq_t A268824_g2b(seq_t g) {
    seq_t b = g;
    for (seq_t shift = g >> 1; shift; shift >>= 1) {
        b ^= shift;
    }
    return b;
}

static seq_t A268824_A268718(seq_t m) {
    if (m == 0) return 0;
    seq_t bi = A268824_g2b(m);
    return A268824_b2g(bi - 1) + 1;
}

static seq_t A268824_A268822(seq_t n) {
    if (n == 0) return 0;
    seq_t inner = A268824_A268718(n);
    return A268824_A268718(inner - 1) + 1;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t t = A268824_A268718((seq_t)n);
    return A268824_A268822(t - 1) + 1;
}
