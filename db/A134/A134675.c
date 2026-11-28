/*
 * A134675  Row sums of triangle A134674.
 * https://oeis.org/A134675
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007434(n) + A001065(n), i.e. J_2(n) + sigma(n) - n
 * Range:     u8 n <= 16, u16 n <= 256, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A007434_a(idx_t n) {
    if (n == 1) return 1;
    seq_t result = 1;
    idx_t temp = n;
    for (idx_t p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            idx_t e = 0;
            while (temp % p == 0) {
                e++;
                temp /= p;
            }
            seq_t p_seq = (seq_t)p;
            seq_t p_squared = p_seq * p_seq;
            seq_t p_power = 1;
            for (idx_t i = 0; i < 2 * e - 2; i++) {
                p_power *= p_seq;
            }
            result *= p_power * (p_squared - 1);
        }
    }
    if (temp > 1) {
        seq_t p_seq = (seq_t)temp;
        result *= (p_seq * p_seq - 1);
    }
    return result;
}

static seq_t A001065_a(idx_t n) {
    seq_t sum = 0;
    for (idx_t i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            if (i < n) {
                sum += (seq_t)i;
            }
            idx_t complement = n / i;
            if (complement < n && complement != i) {
                sum += (seq_t)complement;
            }
        }
    }
    return sum;
}

seq_t a(idx_t n) {
    return A007434_a(n) + A001065_a(n);
}
