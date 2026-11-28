/*
 * A305434  Restricted growth sequence transform of A285713, formed from the
 *          prime signature of A245612(n).
 * https://oeis.org/A305434
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = RGS transform of the prime signature of A245612(n):
 *            first-seen signature gets 1, the next new one 2, and so on.
 *            A245612(n) = (A003961(A163511(n))+1)/2, and a(0) = 1
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint64_t A305434_prime_tab[70];
static bool A305434_primes_ready = false;

static void A305434_init_primes(void)
{
    if (A305434_primes_ready) return;
    int cnt = 0;
    uint64_t c = 1;
    while (cnt < 68) {
        ++c;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) A305434_prime_tab[++cnt] = c;
    }
    A305434_primes_ready = true;
}

/* A245612(m), computed in native 64-bit arithmetic */
static uint64_t A305434_A245612(uint64_t n)
{
    if (n == 0) return 1;
    int r = 0;
    uint64_t prev = 0, bitpos = 1, tmp = n;
    uint64_t prod = 1;
    while (tmp) {
        if (tmp & 1) {
            ++r;
            uint64_t e = bitpos - prev - 1;
            uint64_t base = A305434_prime_tab[r + 1];
            for (uint64_t k = 0; k < e; ++k) prod *= base;
            prev = bitpos;
        }
        ++bitpos;
        tmp >>= 1;
    }
    prod *= A305434_prime_tab[r + 1];
    return (prod + 1) / 2;
}

/* sorted (descending) exponent vector of x, zero-terminated, length <= 16 */
static void A305434_signature(uint64_t x, unsigned char sig[17])
{
    int len = 0;
    unsigned char ex[17];
    for (uint64_t p = 2; p * p <= x; p += (p == 2 ? 1 : 2)) {
        if (x % p == 0) {
            unsigned char e = 0;
            while (x % p == 0) { x /= p; ++e; }
            if (len < 16) ex[len++] = e;
        }
    }
    if (x > 1 && len < 16) ex[len++] = 1;
    for (int i = 1; i < len; ++i) {
        unsigned char v = ex[i];
        int j = i - 1;
        while (j >= 0 && ex[j] < v) { ex[j + 1] = ex[j]; --j; }
        ex[j + 1] = v;
    }
    for (int i = 0; i < len; ++i) sig[i] = ex[i];
    for (int i = len; i < 17; ++i) sig[i] = 0;
}

#define A305434_MAXSIG 16384
static unsigned char A305434_sigs[A305434_MAXSIG][17];
static uint32_t A305434_nsig = 0;
static uint32_t *A305434_cache = 0;
static uint64_t A305434_cnt = 0;
static uint64_t A305434_cap = 0;

seq_t a(idx_t n)
{
    A305434_init_primes();
    if ((uint64_t)n >= A305434_cap) {
        uint64_t ncap = (uint64_t)n + 1024;
        A305434_cache = (uint32_t *)realloc(A305434_cache, ncap * sizeof(uint32_t));
        A305434_cap = ncap;
    }
    while (A305434_cnt <= (uint64_t)n) {
        unsigned char sig[17];
        uint64_t v = A305434_A245612(A305434_cnt);
        A305434_signature(v, sig);
        uint32_t found = 0;
        for (uint32_t i = 0; i < A305434_nsig; ++i) {
            if (memcmp(A305434_sigs[i], sig, 17) == 0) { found = i + 1; break; }
        }
        if (!found) {
            if (A305434_nsig < A305434_MAXSIG) {
                memcpy(A305434_sigs[A305434_nsig], sig, 17);
                ++A305434_nsig;
            }
            found = A305434_nsig;
        }
        A305434_cache[A305434_cnt] = found;
        ++A305434_cnt;
    }
    return (seq_t)A305434_cache[n];
}
