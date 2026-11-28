/*
 * A349498  a(n) is the least number k such that A349497(k) = n, or -1 if no
 *          such k exists.
 * https://oeis.org/A349498
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k with A349497(k) = n (search with a growing
 *            smallest-prime-factor sieve), or -1 if none is found
 * Range:     u8 n <= 5, u16 n <= 17, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 40 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static uint32_t *A349498_spf = 0;
static uint64_t A349498_L = 0;
static uint64_t A349498_scanned = 0;
#define A349498_T 256
static uint64_t A349498_first[A349498_T];
static const uint64_t A349498_CAP = (uint64_t)1 << 25;

static uint64_t A349498_eval(uint64_t k)
{
    uint64_t t = k, tau = 1, sig = 1;
    while (t > 1) {
        uint64_t p = A349498_spf[t];
        uint64_t e = 0, s = 1, pw = 1;
        while (t % p == 0) {
            t /= p;
            pw *= p;
            s += pw;
            e++;
        }
        tau *= (e + 1);
        sig *= s;
    }
    uint64_t num = k * tau, den = sig, mn = 0;
    bool first = true;
    while (den != 0) {
        uint64_t q = num / den;
        if (first || q < mn) { mn = q; first = false; }
        uint64_t r = num % den;
        num = den;
        den = r;
    }
    return mn;
}

static bool A349498_grow(void)
{
    uint64_t nl = A349498_L ? A349498_L * 2 : 1024;
    if (nl > A349498_CAP) return false;
    if (A349498_spf) free(A349498_spf);
    A349498_spf = (uint32_t *)calloc((size_t)nl + 1, sizeof(uint32_t));
    if (!A349498_spf) { A349498_L = 0; return false; }
    for (uint64_t i = 2; i <= nl; i++) {
        if (A349498_spf[i] == 0) {
            A349498_spf[i] = (uint32_t)i;
            for (uint64_t j = i * i; j <= nl; j += i)
                if (A349498_spf[j] == 0) A349498_spf[j] = (uint32_t)i;
        }
    }
    A349498_L = nl;
    return true;
}

seq_t a(idx_t n)
{
    if (n < A349498_T && A349498_first[n]) return (seq_t)A349498_first[n];
    if (n >= A349498_T) {
        /* rescan already-covered range */
        for (uint64_t k = 1; k <= A349498_scanned; k++)
            if (A349498_eval(k) == (uint64_t)n) return (seq_t)k;
    }
    for (;;) {
        if (A349498_scanned >= A349498_L) {
            if (!A349498_grow()) return (seq_t)0 - 1;
        }
        while (A349498_scanned < A349498_L) {
            uint64_t k = ++A349498_scanned;
            uint64_t v = A349498_eval(k);
            if (v < A349498_T && A349498_first[v] == 0) A349498_first[v] = k;
            if (v == (uint64_t)n) return (seq_t)k;
        }
    }
}
