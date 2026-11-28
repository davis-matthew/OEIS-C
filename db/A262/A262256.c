/*
 * A262256  List of arithmetic triples a<b<c (three numbers in arithmetic
 *          progression) such that a and b are contained in A005836.
 * https://oeis.org/A262256
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf, base
 * Formula:   triples (a,b,2b-a) listed by increasing b, then increasing a,
 *            with a<b both in A005836 (no digit 2 in base 3); b = A005836(k)
 *            contributes k-1 triples; a(3t+1..3t+3) is triple t
 * Range:     u8 n <= 1490, u16 n <= 6048, u32 n <= 6048, u64 n <= 6048,
 *            u128 n <= 6048, big any n
 * Validated: full, pass, 6048 terms through n = 6048 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A005836_a(idx_t n) {
    n = n - 1;
    seq_t result = 0;
    seq_t power_of_3 = 1;
    while (n > 0) {
        if (n & 1) {
            result += power_of_3;
        }
        n >>= 1;
        power_of_3 *= 3;
    }
    return result;
}

seq_t a(idx_t n) {
    idx_t t = (n - 1) / 3;
    idx_t r = (n - 1) % 3;
    idx_t k = 2;
    while (t >= k * (k - 1) / 2) k++;
    idx_t off = t - (k - 1) * (k - 2) / 2;
    seq_t A = A005836_a(off + 1);
    seq_t B = A005836_a(k);
    if (r == 0) return A;
    if (r == 1) return B;
    return B + B - A;
}
