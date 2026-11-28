/*
 * A084410  First column of triangle A084408.
 * https://oeis.org/A084410
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(1)=1; for prime n, a(n) = prime(A034387(n)-n+1); for composite
 *            n, a(n) = A002808(n*(n+1)/2 - A034387(n) - n), where A034387(n)
 *            = sum of primes <= n
 * Range:     u8 n <= 18, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static bool A084410_isp(seq_t num) {
    if (num <= 1) return false;
    if (num == 2 || num == 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (seq_t i = 5; i <= num / i; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

static seq_t A084410_nth_prime(seq_t k) {
    seq_t count = 0;
    seq_t c = 1;
    while (count < k) {
        c++;
        if (A084410_isp(c)) count++;
    }
    return c;
}

static seq_t A084410_nth_composite(seq_t k) {
    seq_t count = 0;
    seq_t c = 3;
    while (count < k) {
        c++;
        if (!A084410_isp(c)) count++;
    }
    return c;
}

seq_t a(idx_t n) {
    seq_t N = (seq_t)n;
    if (N == 1) return 1;
    seq_t s = 0;
    for (seq_t i = 2; i <= N; i++) {
        if (A084410_isp(i)) s += i;
    }
    if (A084410_isp(N)) {
        return A084410_nth_prime(s - N + 1);
    }
    seq_t m = N * (N + 1) / 2 - s - N;
    return A084410_nth_composite(m);
}
