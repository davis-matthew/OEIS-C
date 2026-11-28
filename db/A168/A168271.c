/*
 * A168271  a(n) = prime(nonprime(n)) - nonprime(prime(n)).
 * https://oeis.org/A168271
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007821(n) - A144570(n) = prime(nonprime(n)) -
 *            nonprime(prime(n)); computed by direct search
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A168271_isp(uint64_t n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (uint64_t i = 3; i * i <= n; i += 2)
        if (n % i == 0) return false;
    return true;
}

/* k-th nonprime in 1,4,6,8,9,... (1 counted once) */
static uint64_t A168271_nonprime(uint64_t k) {
    uint64_t c = 0;
    for (uint64_t i = 1;; i++) {
        if (!A168271_isp(i)) {
            c++;
            if (c == k) return i;
        }
    }
}

static uint64_t A168271_prime(uint64_t k) {
    uint64_t c = 0;
    for (uint64_t p = 2;; p++) {
        if (A168271_isp(p)) {
            c++;
            if (c == k) return p;
        }
    }
}

seq_t a(idx_t n) {
    uint64_t k = A168271_nonprime((uint64_t)n);
    seq_t x = (seq_t)A168271_prime(k);
    uint64_t p = A168271_prime((uint64_t)n);
    /* A144570: nonprime list with 1 occurring twice */
    seq_t y = (p <= 2) ? (seq_t)1 : (seq_t)A168271_nonprime(p - 1);
    return x - y;
}
