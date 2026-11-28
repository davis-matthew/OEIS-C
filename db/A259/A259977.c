/*
 * A259977  Number of proper divisors of A005381(n).
 * https://oeis.org/A259977
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = tau(A005381(n)) - 2, where A005381(n) is the n-th k with
 *            k and k-1 both composite (found by search); tau = number of
 *            divisors
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   is_prime_u64, num_divisors
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"
#include "../utils/num_divisors.h"

seq_t a(idx_t n) {
    uint64_t count = 0;
    uint64_t k = 8;
    uint64_t target = (uint64_t)n;
    while (count < target) {
        k++;
        if (!is_prime_u64(k) && !is_prime_u64(k - 1)) {
            count++;
        }
    }
    uint64_t d = num_divisors(k);
    return (seq_t)(d - 2);
}
