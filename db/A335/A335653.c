/*
 * A335653  Smallest prime whose binary expansion has Hamming distance 1 from
 *          2n+1, or 0 if no such prime exists.
 * https://oeis.org/A335653
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = least prime among 2n+1 with one bit flipped: the cleared-bit
 *            values (all < 2n+1) first, else 2n+1 + 2^k over its zero bits k ascending
 * Range:     u8 n <= 41, u16 n <= 185, u32 n <= 1111, u64 n <= 1675,
 *            u128 n <= 2234, big any n
 * Validated: full, pass, 2235 terms through n = 2234 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#ifdef __cplusplus
static bool isp(const seq_t &v) { return v >= (seq_t)2 && mpz_probab_prime_p(v.mpz().get_mpz_t(), 30); }

seq_t a(idx_t n)
{
    seq_t b = (seq_t)n * (seq_t)2 + (seq_t)1, best = 0;
    for (unsigned k = 0; ((b >> k) != (seq_t)0); k++)          /* clear a set bit: values < b */
        if (((b >> k) & (seq_t)1) != (seq_t)0) {
            seq_t c = b - ((seq_t)1 << k);
            if (isp(c) && (best == (seq_t)0 || c < best)) best = c;
        }
    if (best != (seq_t)0) return best;
    for (unsigned k = 0;; k++)                                 /* set a zero bit: increasing in k */
        if (((b >> k) & (seq_t)1) == (seq_t)0 && isp(b + ((seq_t)1 << k))) return b + ((seq_t)1 << k);
}
#else
typedef unsigned __int128 u128;

static u128 m128(u128 x, u128 y, u128 m)       /* x*y mod m, any m < 2^128 */
{
    if (m >> 64 == 0) return (x % m) * (y % m) % m;
    u128 r = 0;
    x %= m; y %= m;
    while (y) {
        if (y & 1) r = (r >= m - x) ? r - (m - x) : r + x;
        x = (x >= m - x) ? x - (m - x) : x + x;
        y >>= 1;
    }
    return r;
}

/* Miller-Rabin to the first 16 prime bases: deterministic below 3.3e24, no
   counterexample known below 2^128 */
static int isprime128(u128 c)
{
    static const unsigned P[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    if (c < 2) return 0;
    for (int i = 0; i < 16; i++) {
        if (c == P[i]) return 1;
        if (c % P[i] == 0) return 0;
    }
    u128 d = c - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 16; i++) {
        u128 x = 1, b = P[i], e = d;
        while (e) { if (e & 1) x = m128(x, b, c); b = m128(b, b, c); e >>= 1; }
        if (x == 1 || x == c - 1) continue;
        int comp = 1;
        for (int r = 1; r < s && comp; r++) { x = m128(x, x, c); if (x == c - 1) comp = 0; }
        if (comp) return 0;
    }
    return 1;
}

/* fixed widths: the answer is computed in 128 bits; when it would need more
   than 127 bits it cannot fit any fixed width (returned 0 is never compared) */
seq_t a(idx_t n)
{
    u128 b = (u128)n * 2 + 1, best = 0;
    for (int k = 0; k < 128 && (b >> k); k++)
        if ((b >> k) & 1) {
            u128 c = b - ((u128)1 << k);
            if (isprime128(c) && (best == 0 || c < best)) best = c;
        }
    if (best) return (seq_t)best;
    for (int k = 0; k < 127; k++)
        if (!((b >> k) & 1) && isprime128(b + ((u128)1 << k))) return (seq_t)(b + ((u128)1 << k));
    return 0;
}
#endif
