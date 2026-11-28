/*
 * A026245  a(n) = (1/2)*(s(n) + 1), where s(n) is the n-th odd number in
 *          A002251.
 * https://oeis.org/A026245
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (s(n)+1)/2, s(n) = n-th odd term of A002251 (swap of
 *            Wythoff L(k)=floor(k*phi), U(k)=L(k)+k); found by scanning
 *            A002251 with exact integer isqrt
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <math.h>
#include <stdint.h>

static unsigned __int128 A026245_isqrt(unsigned __int128 x) {
    unsigned __int128 r = (unsigned __int128)(unsigned long long)sqrt((double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static unsigned long long A026245_L(unsigned long long k) {
    unsigned __int128 s = A026245_isqrt((unsigned __int128)5 * k * k);
    return (unsigned long long)((k + s) / 2);
}

static unsigned long long A026245_A002251(unsigned long long m) {
    if (m == 0) return 0;
    unsigned long long s = (unsigned long long)A026245_isqrt((unsigned __int128)5 * m * m);
    long long kL = (long long)((s - m) / 2);
    long long kU = (long long)((3 * m - s) / 2);
    for (int d = -3; d <= 3; d++) {
        long long k = kL + d;
        if (k >= 1) {
            unsigned long long l = A026245_L((unsigned long long)k);
            if (l == m) return l + (unsigned long long)k;
        }
    }
    for (int d = -3; d <= 3; d++) {
        long long k = kU + d;
        if (k >= 1) {
            unsigned long long l = A026245_L((unsigned long long)k);
            if (l + (unsigned long long)k == m) return l;
        }
    }
    return m;
}

seq_t a(idx_t n) {
    unsigned long long count = 0;
    for (unsigned long long m = 1;; m++) {
        unsigned long long v = A026245_A002251(m);
        if (v & 1) {
            count++;
            if (count == (unsigned long long)n) return (seq_t)((v + 1) / 2);
        }
    }
}
