/*
 * A285331  Inverse for A285332: a(1) = 0, a(2) = 1, a(A019565(n)) = 2*a(n),
 *          a(A065642(n)) = 1 + 2*a(n).
 * https://oeis.org/A285331
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard, more
 * Formula:   a(1)=0, a(2)=1; for n>2, if n is squarefree, a(n) = 2*a(m) where
 *            n = A019565(m); otherwise a(n) = 1 + 2*a(m) where n = A065642(m)
 *            (m = largest m<n with the same radical). Computed iteratively by
 *            descending to 1 or 2
 * Range:     u8 n <= 2, u16 n <= 2, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

/* number of primes <= p (pi(p)); 0 on failure */
static uint64_t a285331_pi(uint64_t p)
{
    unsigned char *c = (unsigned char *)calloc((size_t)p + 1, 1);
    if (!c) return 0;
    uint64_t cnt = 0;
    for (uint64_t i = 2; i <= p; i++) {
        if (!c[i]) {
            cnt++;
            for (uint64_t j = i * i; j <= p; j += i) c[j] = 1;
        }
    }
    free(c);
    return cnt;
}

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)0;
    if (n == 2) return (seq_t)1;
    const uint64_t LIM = (uint64_t)1 << 27;
    seq_t x = (seq_t)n;
    size_t cap = 64, cnt = 0;
    unsigned char *bits = (unsigned char *)malloc(cap);
    while (x > 2) {
        uint64_t ps[256];
        int np = 0;
        bool sqf = true;
        seq_t t = x;
        for (uint64_t d = 2; d <= LIM && (seq_t)d * (seq_t)d <= t; d++) {
            if (t % (seq_t)d == 0) {
                int e = 0;
                while (t % (seq_t)d == 0) { t /= (seq_t)d; e++; }
                if (e > 1) sqf = false;
                if (np >= 256) { free(bits); return (seq_t)0; }
                ps[np++] = d;
            }
        }
        if (t > 1) {
            if (t > (seq_t)LIM) { free(bits); return (seq_t)0; }
            if (np >= 256) { free(bits); return (seq_t)0; }
            ps[np++] = (uint64_t)t;
        }
        if (cnt == cap) {
            cap *= 2;
            bits = (unsigned char *)realloc(bits, cap);
        }
        if (sqf) {
            seq_t m = 0;
            for (int i = 0; i < np; i++) {
                uint64_t k = a285331_pi(ps[i]);
                if (k == 0) { free(bits); return (seq_t)0; }
                seq_t pw = 1;
                for (uint64_t j = 1; j < k; j++) pw *= 2;
                m += pw;
            }
            bits[cnt++] = 0;
            x = m;
        } else {
            seq_t r = 1;
            for (int i = 0; i < np; i++) r *= (seq_t)ps[i];
            seq_t c = x - r;
            for (;; c -= r) {
                seq_t u = c;
                for (int i = 0; i < np; i++)
                    while (u % (seq_t)ps[i] == 0) u /= (seq_t)ps[i];
                if (u == 1) break;
            }
            bits[cnt++] = 1;
            x = c;
        }
    }
    seq_t v = (x == 2) ? (seq_t)1 : (seq_t)0;
    while (cnt > 0) {
        cnt--;
        v = v * 2 + (seq_t)bits[cnt];
    }
    free(bits);
    return v;
}
