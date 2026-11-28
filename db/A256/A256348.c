/*
 * A256348  Moduli n for which A248218(n) = 8.
 * https://oeis.org/A256348
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve search; a(n) = n-th m with A248218(m) = 8. The period of x
 *            -> x^2+1 (mod m) from x = 0 is the lcm of the periods modulo the
 *            prime-power factors of m. So m is a term iff every prime-power
 *            period divides 8 and their lcm (here the max) is exactly 8. Each
 *            prime-power period is computed once
 * Range:     u8 n <= 1, u16 n <= 594, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint32_t *A256348_terms = 0;
static size_t A256348_cnt = 0;
static uint32_t A256348_lim = 0;

/* Brent cycle length of x -> x^2+1 mod q starting at 0 (q < 2^32) */
static uint64_t A256348_period(uint64_t q)
{
    uint64_t tort = 0;
    uint64_t hare = 1 % q;
    uint64_t power = 1, lam = 1;
    while (tort != hare) {
        if (power == lam) {
            tort = hare;
            power *= 2;
            lam = 0;
        }
        hare = (hare * hare + 1) % q;
        lam++;
    }
    return lam;
}

static void A256348_build(uint32_t L)
{
    uint32_t *spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    unsigned char *code = (unsigned char *)calloc((size_t)L + 1, 1);
    uint32_t *terms = (uint32_t *)malloc(1024 * sizeof(uint32_t));
    size_t cap = 1024, cnt = 0;
    uint32_t i, m;
    if (!spf || !code || !terms) {
        free(spf); free(code); free(terms);
        return;
    }
    for (i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            uint64_t j;
            for (j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = i;
        }
    }
    for (m = 2; m <= L; m++) {
        uint32_t x = m;
        int ok = 1;
        unsigned mx = 1;
        while (x > 1) {
            uint32_t p = spf[x];
            uint32_t q = 1;
            unsigned c;
            while (x % p == 0) { x /= p; q *= p; }
            if (code[q] == 0) {
                if (q != p && code[p] == 255) {
                    code[q] = 255;
                } else {
                    uint64_t per = A256348_period(q);
                    code[q] = (per == 1 || per == 2 || per == 4 || per == 8)
                              ? (unsigned char)per : (unsigned char)255;
                }
            }
            c = code[q];
            if (c == 255) { ok = 0; break; }
            if (c > mx) mx = c;
        }
        if (ok && mx == 8) {
            if (cnt == cap) {
                size_t nc = cap * 2;
                uint32_t *np = (uint32_t *)realloc(terms, nc * sizeof(uint32_t));
                if (!np) break;
                terms = np;
                cap = nc;
            }
            terms[cnt++] = m;
        }
    }
    free(spf);
    free(code);
    free(A256348_terms);
    A256348_terms = terms;
    A256348_cnt = cnt;
    A256348_lim = L;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A256348_cnt < (size_t)n) {
        uint32_t L = A256348_lim ? A256348_lim * 2 : (1u << 17);
        A256348_build(L);
        if (A256348_lim != L) return 0;
    }
    return (seq_t)A256348_terms[(size_t)n - 1];
}
