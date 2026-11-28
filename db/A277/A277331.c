/*
 * A277331  a(n) = A253563(A003714(n)).
 * https://oeis.org/A277331
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A253563(A003714(n)); A253563(0)=1, A253563(1)=2,
 *            A253563(2m)=A253560(A253563(m)),
 *            A253563(2m+1)=A253550(A253563(m))
 * Range:     u8 n <= 25, u16 n <= 135, u32 n <= 2185, u64 n <= 10946,
 *            u128 n <= 10946, big any n
 * Validated: full, pass, 10947 terms through n = 10946 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A277331_nextprime(uint64_t p) {
    uint64_t c = p + 1;
    for (;; c++) {
        int ok = 1;
        uint64_t d;
        if (c < 2) continue;
        for (d = 2; d * d <= c; d++) {
            if (c % d == 0) { ok = 0; break; }
        }
        if (ok) return c;
    }
}

static unsigned __int128 A277331_fibb(idx_t n) {
    uint64_t f[92];
    int k, i;
    uint64_t rem = (uint64_t)n;
    unsigned __int128 result = 0;
    f[0] = 1;
    f[1] = 2;
    k = 2;
    while (k < 92 && f[k - 1] <= rem) {
        f[k] = f[k - 1] + f[k - 2];
        k++;
    }
    for (i = k - 1; i >= 0; i--) {
        result = result * 2;
        if (f[i] <= rem) {
            rem -= f[i];
            result = result + 1;
        }
    }
    return result;
}

seq_t a(idx_t n) {
    unsigned __int128 m = A277331_fibb(n);
    int top, i;
    seq_t x;
    uint64_t p;
    if (m == 0) return (seq_t)1;
    top = 127;
    while (!((m >> top) & 1)) top--;
    x = (seq_t)2;
    p = 2;
    for (i = top - 1; i >= 0; i--) {
        if ((m >> i) & 1) {
            uint64_t q = A277331_nextprime(p);
            x = x / (seq_t)p * (seq_t)q;
            p = q;
        } else {
            x = x * (seq_t)p;
        }
    }
    return x;
}
