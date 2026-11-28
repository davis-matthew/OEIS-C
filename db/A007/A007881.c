/*
 * A007881  Erroneous version of A001357 printed by mistake on back cover of
 *          Encyclopedia of Integer Sequences.
 * https://oeis.org/A007881
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A001357(n) for n <= 3; a(4) = 18 (misprint of 17); a(n) =
 *            A001357(n+1) for n >= 5 (the term 35 was omitted)
 * Range:     i8 n <= 5, i16 n <= 5, i32 n <= 5, i64 n <= 5, i128 n <= 5,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 5 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A001357_a(idx_t n) {
    seq_t power = (seq_t)1;
    for (idx_t i = 0; i < n; i++) {
        power *= (seq_t)2;
    }

    seq_t result = 0;
    seq_t multiplier = 1;
    while (power > 0) {
        seq_t digit = power % 9;
        result = result + digit * multiplier;
        multiplier *= 10;
        power /= 9;
    }

    return result;
}

seq_t a(idx_t n) {
    if (n <= 3) return A001357_a(n);
    if (n == 4) return (seq_t)18;
    return A001357_a(n + 1);
}
