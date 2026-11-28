/*
 * A118508  Triangle read by rows: R(n,k) = A002808(n) mod A002808(k), 0<k<=n.
 * https://oeis.org/A118508
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = A002808(r) mod A002808(k), where n = r*(r-1)/2 + k,
 *            1<=k<=r; A002808 = n-th composite (computed by trial division)
 * Range:     u8 n <= 83, u16 n <= 83, u32 n <= 83, u64 n <= 83, u128 n <= 83,
 *            big any n
 * Validated: partial, pass, 83 terms through n = 83 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static bool A002808_isprime(seq_t num) {
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;
    if (num == 3) return true;
    if (num % 3 == 0) return false;
    for (seq_t i = 5; i <= num / i; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0)
            return false;
    }
    return true;
}

static seq_t A002808_a(idx_t n) {
    idx_t count = 0;
    seq_t candidate = 4;
    while (true) {
        if (!A002808_isprime(candidate)) {
            count++;
            if (count == n) return candidate;
        }
        candidate++;
    }
}

seq_t a(idx_t n) {
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) r++;
    idx_t k = n - r * (r - 1) / 2;
    seq_t cr = A002808_a(r);
    seq_t ck = A002808_a(k);
    return cr % ck;
}
