/*
 * A185716  Final prime adjoined in the smallest term of A019518 divisible by
 *          97^n.
 * https://oeis.org/A185716
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   a(n) = prime(k) where k is the least index with (concatenation
 *            of the first k primes) == 0 (mod 97^n); found by a segmented
 *            prime sieve tracking the concatenation modulo 97^n
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 4, u64 n <= 4, u128 n <= 4,
 *            big any n
 * Validated: partial, pass, 4 terms through n = 4 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static inline uint64_t A185716_step(uint64_t r, uint64_t pw, uint64_t p, uint64_t M, bool small)
{
    if (small) return (r * pw + p) % M;
    return (uint64_t)((((unsigned __int128)r * pw) + p) % M);
}

seq_t a(idx_t n)
{
    static uint64_t memo[16];
    if (n == 0 || n > 9) return 0;
    if (memo[n]) return (seq_t)memo[n];

    uint64_t M = 1;
    for (idx_t i = 0; i < n; i++) M *= 97;
    bool small = (M < ((uint64_t)1 << 32));

    /* base primes up to 2^20 */
    const uint32_t BL = 1u << 20;
    unsigned char *bs = (unsigned char *)calloc(BL + 1, 1);
    uint32_t *bp = (uint32_t *)malloc(sizeof(uint32_t) * 90000);
    size_t nb = 0;
    for (uint32_t i = 2; i <= BL; i++) {
        if (!bs[i]) {
            if (nb < 90000) bp[nb++] = i;
            for (uint64_t j = (uint64_t)i * i; j <= BL; j += i) bs[j] = 1;
        }
    }
    free(bs);

    const uint64_t S = (uint64_t)1 << 18;
    unsigned char *seg = (unsigned char *)malloc(S);

    uint64_t r = 2 % M;
    uint64_t thr = 10, pw = 10 % M;  /* 10^d mod M for current digit count */
    uint64_t result = 0;

    for (uint64_t lo = 0; !result; lo += 2 * S) {
        uint64_t hi = lo + 2 * S;
        memset(seg, 0, S);
        if (lo == 0) seg[0] = 1;  /* the number 1 */
        for (size_t k = 1; k < nb; k++) {
            uint64_t q = bp[k];
            if (q * q >= hi) break;
            uint64_t s = q * q;
            if (s < lo + 1) {
                s = ((lo + 1 + q - 1) / q) * q;
                if ((s & 1) == 0) s += q;
            }
            for (uint64_t i = (s - lo - 1) / 2; i < S; i += q) seg[i] = 1;
        }
        for (uint64_t i = 0; i < S; i++) {
            if (seg[i]) continue;
            uint64_t p = lo + 2 * i + 1;
            while (p >= thr) {
                thr *= 10;
                pw = (pw * 10) % M;
            }
            r = A185716_step(r, pw, p, M, small);
            if (r == 0) { result = p; break; }
        }
    }
    free(seg);
    free(bp);
    memo[n] = result;
    return (seq_t)result;
}
