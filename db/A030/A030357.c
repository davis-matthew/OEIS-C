/*
 * A030357  a(n)=least such that base 3 representation of n begins at s(k),
 *          where s=A030353.
 * https://oeis.org/A030357
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-3 digits of n occur in s
 *            starting at s(k), s = A030353 (digits of 1,3,5,7,... in base 3
 *            concatenated); computed by a KMP search over the digit stream
 * Range:     u8 n <= 53, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned char p[64];
    int fail[64];
    int L = 0;
    {
        unsigned char tmp[64];
        uint64_t v = (uint64_t)n;
        int t = 0;
        while (v > 0) { tmp[t++] = (unsigned char)(v % 3); v /= 3; }
        for (int i = 0; i < t; i++) p[i] = tmp[t - 1 - i];
        L = t;
    }
    if (L == 0) return 0;

    fail[0] = 0;
    for (int i = 1, k = 0; i < L; i++) {
        while (k > 0 && p[i] != p[k]) k = fail[k - 1];
        if (p[i] == p[k]) k++;
        fail[i] = k;
    }

    unsigned long long pos = 0;
    int k = 0;
    for (uint64_t m = 1; ; m += 2) {
        unsigned char d[64];
        int t = 0;
        uint64_t v = m;
        while (v > 0) { d[t++] = (unsigned char)(v % 3); v /= 3; }
        for (int i = t - 1; i >= 0; i--) {
            unsigned char c = d[i];
            pos++;
            while (k > 0 && (k == L || c != p[k])) k = fail[k - 1];
            if (c == p[k]) k++;
            if (k == L) {
                return (seq_t)(pos - (unsigned long long)L + 1);
            }
        }
    }
}
