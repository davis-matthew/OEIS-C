/*
 * A179621  a(n) = A179620(n)/A130882(n) unless A130882(n) = 0 in which case
 *          a(n) = 0.
 * https://oeis.org/A179621
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A179620(n)/A130882(n), or 0 if A130882(n) = 0. With C =
 *            A002808(n), d = A073783(n), N = C - d: if N > d then A179620(n)
 *            = N and A130882(n) = least divisor of N exceeding d, else both
 *            are 0. Computed by direct search with trial division
 * Range:     u8 n <= 200, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static bool A179621_is_prime(seq_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (seq_t i = 3; i <= x / i; i += 2) {
        if (x % i == 0) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;

    seq_t cur = 4;
    idx_t count = 1;
    while (count < n) {
        ++cur;
        while (A179621_is_prime(cur)) ++cur;
        ++count;
    }

    seq_t next = cur + 1;
    while (A179621_is_prime(next)) ++next;

    seq_t d = next - cur;
    if (cur <= d) return 0;
    seq_t N = cur - d;
    if (N <= d) return 0;

    seq_t best = 0;
    for (seq_t i = 1; i <= N / i; i++) {
        if (N % i == 0) {
            seq_t j = N / i;
            if (i > d && (best == 0 || i < best)) best = i;
            if (j > d && (best == 0 || j < best)) best = j;
        }
    }
    if (best == 0) return 0;
    return N / best;
}
