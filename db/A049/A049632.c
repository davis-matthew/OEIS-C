/*
 * A049632  a(n) = T(n,n), array T as in A049627.
 * https://oeis.org/A049632
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = 2*(1 + Sum_{i=1..n} phi(i)) for n >= 1 (a(n) =
 *            2*A005728(n))
 * Range:     u8 n <= 19, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A005728_phi(idx_t n) {
    if (n == 1) return 1;

    seq_t result = (seq_t)n;
    idx_t temp = n;

    for (idx_t p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            while (temp % p == 0) {
                temp /= p;
            }
            result = result / (seq_t)p * ((seq_t)p - 1);
        }
    }

    if (temp > 1) {
        result = result / (seq_t)temp * ((seq_t)temp - 1);
    }

    return result;
}

static seq_t A005728_a(idx_t n) {
    seq_t sum = 1;
    for (idx_t i = 1; i <= n; i++) {
        sum += A005728_phi(i);
    }
    return sum;
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    return (seq_t)2 * A005728_a(n);
}
