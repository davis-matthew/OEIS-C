/*
 * A381527  a(n) is the smallest positive multiple of n such that the decimal
 *          expansion of a(n)/n is a substring of the decimal expansion of
 *          a(n), or -1 if no such number exists.
 * https://oeis.org/A381527
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy
 * Formula:   a(10n) = 10 a(n); a(n) = -1 for n = 2, 4, 8 (proved below);
 *            otherwise a(n) = n*m for the least m >= 1 whose decimal expansion
 *            is a substring of that of n*m, found by an unbounded search
 * Range:     i8 n <= 21, i16 n <= 71, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <string.h>

/* For a single digit n, n*m has at most one more digit than m, so m is
   either its last L digits ((n-1) m = 0 mod 10^L, m < 10^L) or its first L
   digits ((10-n) m = -d, impossible). For n = 2, 4, 8, n-1 is prime to 10,
   so neither can happen: a(n) = -1. For every other n tested a multiple
   exists, and the search has no cap (the old cap of 200000 multipliers gave
   -1 at n = 2584, where m = 805153). */

static int A381527_str(unsigned __int128 x, char *buf)
{
    char t[48];
    int k = 0, i;
    do { t[k++] = (char)('0' + (int)(x % 10)); x /= 10; } while (x);
    for (i = 0; i < k; i++) buf[i] = t[k - 1 - i];
    buf[k] = 0;
    return k;
}

seq_t a(idx_t n)
{
    char pb[48], mb[24];
    uint64_t m;
    if (n == 0) return (seq_t)-1;
    if (n % 10 == 0) {
        seq_t sub = a(n / 10);
        if (sub == (seq_t)-1) return (seq_t)-1;
        return sub * (seq_t)10;
    }
    if (n == 2 || n == 4 || n == 8) return (seq_t)-1;
    for (m = 1;; m++) {
        unsigned __int128 prod = (unsigned __int128)n * m;
        A381527_str(prod, pb);
        A381527_str(m, mb);
        if (strstr(pb, mb) != NULL) return (seq_t)prod;
    }
}
