/*
 * A083964  Smallest palindromic multiple of 2*n-1 beginning with the digit
 *          string of 2*n-1; or 0 if no such number exists.
 * https://oeis.org/A083964
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = smallest palindromic multiple of k = 2n-1 whose decimal
 *            expansion starts with that of k, or 0 if none: palindromes
 *            starting with k searched by length (k and its reversal may
 *            overlap), up to length 2c + 12, c = digits of k
 * Range:     u8 n <= 6, u16 n <= 6, u32 n <= 40, u64 n <= 4090,
 *            u128 n <= 4090, big any n
 * Validated: full, pass, 4090 terms through n = 4090 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* k = 2n-1 with c digits. A palindrome of length L >= c that starts with k
   is fixed by its first h = ceil(L/2) digits: for L >= 2c these are k and
   h-c free digits; for c <= L < 2c they are a prefix of k and the rest is
   forced (the two copies of k overlap or touch, e.g. 10899801 for k = 1089;
   the old code always put a non-empty middle between k and its reversal and
   missed these). Lengths go up, and within a length the free digits count
   up, so the first multiple of k found is the least. Any such palindrome
   ends in reverse(k), so it needs reverse(k) = 0 mod gcd(k, 10^c), or there
   is none (0). The search covers lengths up to 2c + 12. */
#define A083964_MAXFREE 6

static int A083964_try(const char *pal, int L, uint64_t k, const char *ks, int c)
{
    uint64_t r = 0;
    int i;
    if (strncmp(pal, ks, (size_t)c) != 0) return 0;
    for (i = 0; i < L; i++) r = (r * 10 + (uint64_t)(pal[i] - '0')) % k;
    return r == 0;
}

static seq_t A083964_value(const char *s)
{
    seq_t v = 0;
    while (*s) { v = v * 10 + (seq_t)(*s - '0'); s++; }
    return v;
}

seq_t a(idx_t n)
{
    char ks[24], rs[24], pal[64];
    uint64_t k, rev = 0, t, p10 = 1, g, x, y;
    int c, L, h, i;
    if (n < 1) return (seq_t)0;
    k = 2 * (uint64_t)n - 1;
    c = snprintf(ks, sizeof ks, "%llu", (unsigned long long)k);
    for (i = 0; i < c; i++) rs[i] = ks[c - 1 - i];
    rs[c] = 0;
    for (t = k; t; t /= 10) rev = rev * 10 + t % 10;
    for (i = 0; i < c; i++) p10 *= 10;
    for (g = p10, x = k; x; ) { y = g % x; g = x; x = y; }   /* g = gcd(10^c, k) */
    if (rev % g != 0) return (seq_t)0;

    for (L = c; L <= 2 * c + 2 * A083964_MAXFREE; L++) {
        h = (L + 1) / 2;
        if (h <= c) {
            memcpy(pal, ks, (size_t)h);
            for (i = h; i < L; i++) pal[i] = pal[L - 1 - i];
            pal[L] = 0;
            if (A083964_try(pal, L, k, ks, c)) return A083964_value(pal);
        } else {
            int f = h - c;
            uint64_t lim = 1, z;
            for (i = 0; i < f; i++) lim *= 10;
            memcpy(pal, ks, (size_t)c);
            for (z = 0; z < lim; z++) {
                uint64_t w = z;
                for (i = h - 1; i >= c; i--) { pal[i] = (char)('0' + w % 10); w /= 10; }
                for (i = h; i < L; i++) pal[i] = pal[L - 1 - i];
                pal[L] = 0;
                if (A083964_try(pal, L, k, ks, c)) return A083964_value(pal);
            }
        }
    }
    (void)rs;
    return (seq_t)0;
}
