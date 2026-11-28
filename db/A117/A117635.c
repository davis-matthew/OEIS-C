/*
 * A117635  Royal elements sequence from A018226 plus closed next shell at
 *          168: H,B,Cl,Mn,Ag,Au,X(Unknown).
 * https://oeis.org/A117635
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, uned
 * Formula:   a(n) = |A018226(n+1) - 3|, with the 7th term of A018226 taken as
 *            168; the sequence is finite (7 terms)
 * Range:     u8 n <= 6, u16 n <= 6, u32 n <= 6, u64 n <= 6, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 6 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A018226_a(idx_t n) {
    seq_t N = (seq_t)n;
    if (n <= 3) {
        return N * (N + 1) * (N + 2) / 3;
    } else {
        return N * (N * N + 5) / 3;
    }
}

seq_t a(idx_t n) {
    if (n == 6) return (seq_t)165; /* closed shell at 168, minus 3 */
    seq_t v = A018226_a(n + 1);
    return v >= 3 ? v - 3 : 3 - v;
}
