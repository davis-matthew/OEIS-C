/*
 * A276185  Numbers n such that A276183(n) = 2.
 * https://oeis.org/A276185
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, fini, full
 * Formula:   a(n) = n-th m (m >= 1) with A276183(m) = 2, where A276183(m) =
 *            (1 + A001617(m))/2 - r*A000003(m)/12 for m > 4 (r=4 if m==3 mod
 *            8, r=6 if m==7 mod 8, else r=3), and 0 for m <= 4. Computed by a
 *            search over m <= 400; the sequence is finite with 24 terms
 * Range:     u8 n <= 24, u16 n <= 24, u32 n <= 24, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   gcd_u64, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd_u64.h"
#include "../utils/totient_u64.h"

static uint64_t A276185_genus0(uint64_t n) {
    uint64_t m = n;
    uint64_t psi = n;
    long long nu2 = (n % 4 == 0) ? 0 : 1;
    long long nu3 = (n % 9 == 0) ? 0 : 1;
    uint64_t p;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            while (m % p == 0) m /= p;
            psi = psi / p * (p + 1);
            if (p != 2) nu2 *= (p % 4 == 1) ? 2 : 0;
            if (p != 3) nu3 *= (p % 3 == 1) ? 2 : 0;
        }
    }
    if (m > 1) {
        p = m;
        psi = psi / p * (p + 1);
        if (p != 2) nu2 *= (p % 4 == 1) ? 2 : 0;
        if (p != 3) nu3 *= (p % 3 == 1) ? 2 : 0;
    }
    uint64_t cusps = 0, d;
    for (d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            uint64_t e = n / d;
            uint64_t ph = totient_u64(gcd_u64(d, e));
            cusps += ph;
            if (d != e) cusps += ph;
        }
    }
    uint64_t num = 12 + psi - 3 * (uint64_t)nu2 - 4 * (uint64_t)nu3 - 6 * cusps;
    return num / 12;
}

static uint64_t A276185_classes(uint64_t n) {
    unsigned long long N4 = 4ULL * (unsigned long long)n;
    uint64_t count = 0;
    unsigned long long A;
    for (A = 1; 3ULL * A * A <= N4; A++) {
        long long B;
        for (B = -(long long)A; B <= (long long)A; B++) {
            unsigned long long absB, num, C;
            if (B & 1) continue;
            absB = (unsigned long long)(B < 0 ? -B : B);
            num = absB * absB + N4;
            if (num % (4ULL * A) != 0) continue;
            C = num / (4ULL * A);
            if (C < A) continue;
            if (B < 0 && (absB == A || A == C)) continue;
            if (gcd_u64(gcd_u64(A, absB), C) != 1) continue;
            count++;
        }
    }
    return count;
}

static uint64_t A276185_genus(uint64_t n) {
    if (n <= 4) return 0;
    unsigned r = 3;
    unsigned m8 = (unsigned)(n % 8);
    if (m8 == 3) r = 4;
    else if (m8 == 7) r = 6;
    uint64_t g = A276185_genus0(n);
    uint64_t h = A276185_classes(n);
    uint64_t pos = 6 * (1 + g);
    uint64_t neg = (uint64_t)r * h;
    if (pos < neg) return 0;
    return (pos - neg) / 12;
}

seq_t a(idx_t n)
{
    static uint16_t terms[64];
    static int cnt = 0;
    static int done = 0;
    if (!done) {
        uint64_t m;
        for (m = 1; m <= 400 && cnt < 64; m++) {
            if (A276185_genus(m) == 2) terms[cnt++] = (uint16_t)m;
        }
        done = 1;
    }
    if (n < 1 || n > (idx_t)cnt) return 0;
    return (seq_t)terms[n - 1];
}
