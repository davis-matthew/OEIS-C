/*
 * A372925  Decimal expansion of Sum_{k >= 1} A210436(k)^2/2^k.
 * https://oeis.org/A372925
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = n-th digit of S = Sum_{k>=1} A210436(k)^2/2^k, where
 *            A210436(k) = floor(k*log10(6)) + 1; computed by Horner T_k =
 *            (A210436(k)^2 + T_{k+1})/2 in base-1e9 fixed point
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t A372925_digs(uint64_t k)
{
    static const uint64_t NUM = 778151250383643632ULL;
    static const uint64_t DEN = 1000000000000000000ULL;
    unsigned __int128 prod = (unsigned __int128)k * NUM;
    return (uint64_t)(prod / DEN) + 1;
}

static uint32_t *A372925_limbs = 0;
static uint64_t A372925_ip = 0;
static uint64_t A372925_cap = 0; /* number of fractional digits valid */

static void A372925_compute(uint64_t digits)
{
    uint64_t L = digits / 9 + 4;
    uint64_t K = (digits + 40) * 34 / 10 + 64;
    uint32_t *t = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    uint64_t ip = 0, k, i;
    for (k = K; k >= 1; k--) {
        uint64_t d = A372925_digs(k);
        uint64_t rem;
        ip += d * d;
        rem = ip & 1;
        ip >>= 1;
        for (i = 0; i < L; i++) {
            uint64_t cur = rem * 1000000000ULL + t[i];
            t[i] = (uint32_t)(cur >> 1);
            rem = cur & 1;
        }
    }
    free(A372925_limbs);
    A372925_limbs = t;
    A372925_ip = ip;
    A372925_cap = (L - 3) * 9;
}

seq_t a(idx_t n)
{
    uint64_t f, limb, pos, v, j;
    if (n == 1) {
        if (A372925_cap < 64) A372925_compute(256);
        return (seq_t)A372925_ip;
    }
    f = (uint64_t)n - 1; /* fractional digit index, 1-based */
    if (A372925_cap < f) {
        uint64_t want = A372925_cap * 2;
        if (want < 256) want = 256;
        if (want < f) want = f;
        A372925_compute(want);
    }
    limb = (f - 1) / 9;
    pos = (f - 1) % 9;
    v = A372925_limbs[limb];
    for (j = 0; j < 8 - pos; j++) v /= 10;
    return (seq_t)(v % 10);
}
