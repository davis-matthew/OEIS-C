/*
 * A024696  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n+1-k), where k = [
 *          (n+1)/2 ], s = A014306, t = (primes).
 * https://oeis.org/A024696
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*prime(n+1-i), k=floor((n+1)/2),
 *            s=A014306 (0 if i is tetrahedral m(m+1)(m+2)/6, else 1)
 * Range:     u8 n <= 16, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A014306_s(uint64_t n) {
    uint64_t m = 0;
    for (;;) {
        uint64_t t = m * (m + 1) * (m + 2) / 6;
        if (t == n) return 0;
        if (t > n) return 1;
        m++;
    }
}

seq_t a(idx_t n) {
    size_t cnt = (size_t)n;
    uint64_t *p = (uint64_t *)malloc((cnt + 1) * sizeof(uint64_t));
    size_t c = 0;
    uint64_t x = 2;
    while (c < cnt) {
        int ok = 1;
        for (size_t j = 0; j < c && p[j] * p[j] <= x; j++) {
            if (x % p[j] == 0) { ok = 0; break; }
        }
        if (ok) p[c++] = x;
        x++;
    }
    seq_t sum = 0;
    idx_t k = (n + 1) / 2;
    for (idx_t i = 1; i <= k; i++) {
        if (A014306_s((uint64_t)i)) {
            sum += (seq_t)p[n - i];
        }
    }
    free(p);
    return sum;
}
