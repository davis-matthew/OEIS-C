/*
 * A038699  Riesel problem: Smallest prime of form n*2^m-1, m >= 0, or 0 if no
 *          such prime exists.
 * https://oeis.org/A038699
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, nice
 * Formula:   a(n) = n*2^m - 1 for the least m >= 0 making it prime
 * Range:     u8 n <= 22, u16 n <= 58, u32 n <= 147, u64 n <= 147,
 *            u128 n <= 147, big any n
 * Validated: full, pass, 650 terms through n = 650 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
/* big build: GMP's BPSW-based probable-prime test on n*2^m - 1, m = 0, 1, ... */
seq_t a(idx_t n)
{
    for (idx_t m = 0;; m++) {
        seq_t c = ((seq_t)n << m) - (seq_t)1;
        if (c >= (seq_t)2 && mpz_probab_prime_p(c.mpz().get_mpz_t(), 30)) return c;
    }
}
#else
typedef unsigned __int128 u128;

static u128 r_mulmod(u128 x, u128 y, u128 m)
{
    if (m >> 64 == 0) return (x % m) * (y % m) % m;
    u128 r = 0;
    x %= m;
    while (y) {                       /* double-and-add, no overflow: m < 2^128 */
        if (y & 1) r = (r >= m - x) ? r - (m - x) : r + x;
        x = (x >= m - x) ? x - (m - x) : x + x;
        y >>= 1;
    }
    return r;
}

/* Miller-Rabin to the first 16 prime bases (deterministic below 3.3e24, and
   no counterexample is known below 2^128). */
static bool r_isprime(u128 c)
{
    static const unsigned P[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    if (c < 2) return false;
    for (int i = 0; i < 16; i++) {
        if (c == P[i]) return true;
        if (c % P[i] == 0) return false;
    }
    u128 d = c - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 16; i++) {
        u128 x = 1, b = P[i], e = d;
        while (e) { if (e & 1) x = r_mulmod(x, b, c); b = r_mulmod(b, b, c); e >>= 1; }
        if (x == 1 || x == c - 1) continue;
        bool comp = true;
        for (int r = 1; r < s && comp; r++) { x = r_mulmod(x, x, c); if (x == c - 1) comp = false; }
        if (comp) return false;
    }
    return true;
}

/* fixed width: search while n*2^m - 1 fits seq_t; past that the true value
   does not fit this width (returned 0 is never compared) */
seq_t a(idx_t n)
{
    u128 lim = (u128)(seq_t)~(seq_t)0;   /* max of the (unsigned) width */
    for (int m = 0; m < 128; m++) {
        if ((u128)n > ((lim >> m) )) break;
        u128 c = ((u128)n << m) - 1;
        if (c > lim) break;
        if (r_isprime(c)) return (seq_t)c;
    }
    return 0;
}
#endif
