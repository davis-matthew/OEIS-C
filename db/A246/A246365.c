/*
 * A246365  Permutation of natural numbers: a(n) = A135141(A005940(n)).
 * https://oeis.org/A246365
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A135141(A005940(n)); A005940(n) = product of prime(k)^(#
 *            of 1's in binary of n-1 followed by k-1 zeros); A135141(1)=1,
 *            A135141(p_k)=2*A135141(k), A135141(c_k)=2*A135141(k)+1, walked as a chain
 *            m -> pi(m) or m - pi(m) - 1.  pi comes from an odd-only bit sieve that is
 *            extended segment by segment, with prefix counts every 1024 numbers
 * Range:     u8 n <= 28, u16 n <= 100, u32 n <= 252, u64 n <= 1456,
 *            u128 n <= 8176, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint64_t *A246365_w = NULL;     /* bit i of the sieve: 2i+1 is prime */
static uint32_t *A246365_c = NULL;     /* c[b] = primes 2i+1 with i < 512 b (8 words), plus 2 */
static uint64_t A246365_lim = 0;       /* sieved through lim (a multiple of 1024, minus 1) */

static void A246365_extend(uint64_t need)
{
    if (need <= A246365_lim) return;
    uint64_t L = A246365_lim ? A246365_lim + 1 : 1024;
    while (L - 1 < need) L += L / 4 > 1024 ? (L / 4) & ~(uint64_t)1023 : 1024;
    uint64_t oldw = A246365_lim ? (A246365_lim + 1) / 128 : 0, nw = L / 128;
    A246365_w = (uint64_t *)realloc(A246365_w, sizeof(uint64_t) * (size_t)nw);
    A246365_c = (uint32_t *)realloc(A246365_c, sizeof(uint32_t) * (size_t)(nw / 8 + 1));
    if (!A246365_w || !A246365_c) abort();
    memset(A246365_w + oldw, 0xff, sizeof(uint64_t) * (size_t)(nw - oldw));
    if (oldw == 0) A246365_w[0] &= ~(uint64_t)1;          /* 1 is not prime */
    /* base primes up to sqrt(L) */
    uint64_t r = 1;
    while ((r + 1) * (r + 1) <= L) r++;
    unsigned char *s = (unsigned char *)calloc((size_t)r + 1, 1);
    if (!s) abort();
    for (uint64_t p = 3; p * p <= r; p += 2)
        if (!s[p]) for (uint64_t j = p * p; j <= r; j += 2 * p) s[j] = 1;
    const uint64_t SEG = (uint64_t)1 << 21;                /* bits per segment */
    for (uint64_t lo = oldw * 64; lo < nw * 64; lo += SEG) {
        uint64_t hi = lo + SEG < nw * 64 ? lo + SEG : nw * 64;   /* bit range [lo, hi) */
        for (uint64_t p = 3; p <= r; p += 2) {
            if (s[p]) continue;
            uint64_t a = 2 * lo + 1, st = p * p;          /* first odd multiple >= max(p^2, a) */
            if (st < a) { st = (a + p - 1) / p * p; if (!(st & 1)) st += p; }
            for (uint64_t x = (st - 1) / 2; x < hi; x += p) A246365_w[x >> 6] &= ~((uint64_t)1 << (x & 63));
        }
    }
    free(s);
    if (oldw == 0) A246365_c[0] = 1;                      /* the prime 2 */
    for (uint64_t b = oldw / 8; b < nw / 8; b++) {
        uint32_t t = A246365_c[b];
        for (int k = 0; k < 8; k++) t += (uint32_t)__builtin_popcountll(A246365_w[8 * b + k]);
        A246365_c[b + 1] = t;
    }
    A246365_lim = L - 1;
}

static int A246365_isp(uint64_t m)
{
    if (m < 2) return 0;
    if (m == 2) return 1;
    if (!(m & 1)) return 0;
    uint64_t i = (m - 1) / 2;
    return (int)((A246365_w[i >> 6] >> (i & 63)) & 1);
}

static uint64_t A246365_pi(uint64_t m)
{
    if (m < 2) return 0;
    uint64_t i = (m - 1) / 2, wi = i >> 6, b = wi / 8;      /* count bits 0..i */
    uint64_t t = A246365_c[b];
    for (uint64_t k = 8 * b; k < wi; k++) t += (uint64_t)__builtin_popcountll(A246365_w[k]);
    uint64_t last = A246365_w[wi], mask = (i & 63) == 63 ? ~(uint64_t)0 : (((uint64_t)1 << ((i & 63) + 1)) - 1);
    return t + (uint64_t)__builtin_popcountll(last & mask);
}

static uint64_t A246365_doudna(idx_t n)
{
    uint64_t primes[70];
    int pc = 0;
    for (uint64_t c = 2; pc < 70; ++c) {
        int ok = 1;
        for (int j = 0; j < pc && primes[j] * primes[j] <= c; ++j)
            if (c % primes[j] == 0) { ok = 0; break; }
        if (ok) primes[pc++] = c;
    }
    idx_t m = n - 1;
    uint64_t result = 1;
    int i = 1;
    while (m > 0) {
        if (m & 1) { result *= primes[i - 1]; m = (m - 1) / 2; }
        else { m /= 2; i++; }
    }
    return result;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    uint64_t m = A246365_doudna(n);
    A246365_extend(m);
    static unsigned char bits[1 << 16];
    int cnt = 0;
    while (m > 1) {
        if (A246365_isp(m)) { bits[cnt++] = 0; m = A246365_pi(m); }
        else { bits[cnt++] = 1; m = m - A246365_pi(m) - 1; }
    }
    seq_t r = 1;
    for (int k = cnt - 1; k >= 0; --k) r = r * 2 + (seq_t)bits[k];
    return r;
}
