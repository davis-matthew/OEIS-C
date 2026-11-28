/*
 * A278635  Least x such that ax-1 and bx-1 are simultaneously prime and n
 *          (sequence index) is the position of rational a/b (lowest form) in
 *          the triangular array A226314(n)/A054531(n).
 * https://oeis.org/A278635
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least x such that A226314(n)*x-1 and A054531(n)*x-1 are
 *            both prime (search); a(1)=1 as listed
 * Range:     u8 n <= 79, u16 n <= 89, u32 n <= 89, u64 n <= 89, u128 n <= 89,
 *            big any n
 * Validated: partial, pass, 89 terms through n = 89 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A278635_isprime(seq_t m) {
    if (m < 2) return false;
    if (m < 4) return true;
    if (m % 2 == 0) return false;
    for (seq_t d = 3; d * d <= m; d += 2)
        if (m % d == 0) return false;
    return true;
}

static idx_t A278635_gcd(idx_t a, idx_t b) {
    while (b) { idx_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)1;
    idx_t lo = 1, hi = n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if ((unsigned __int128)mid * (mid + 1) / 2 >= n) hi = mid;
        else lo = mid + 1;
    }
    idx_t i = lo;
    idx_t j = n - (idx_t)((unsigned __int128)(i - 1) * i / 2);
    idx_t g = A278635_gcd(i, j);
    seq_t A = (seq_t)(i - (i - j) / g);
    seq_t B = (seq_t)(i / g);
    for (seq_t x = 1;; x++) {
        if (A278635_isprime(A * x - 1) && A278635_isprime(B * x - 1))
            return x;
    }
}
