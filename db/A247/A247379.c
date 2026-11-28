/*
 * A247379  a(n) = gcd(EKG(n),n) with EKG = A064413.
 * https://oeis.org/A247379
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(A064413(n), n), where A064413 is the EKG sequence
 *            (a(1)=1, a(2)=2, then the smallest unused number sharing a
 *            factor with the previous term); computed by a sieve-based
 *            simulation
 * Range:     u8 n <= 6649, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint32_t *ekg_terms = NULL;
static uint64_t ekg_len = 0;

static void ekg_build(uint64_t cnt)
{
    uint64_t L = 4 * cnt + 100;
    uint32_t *spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    uint32_t *ptr = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    unsigned char *used = (unsigned char *)calloc(L + 1, 1);
    uint32_t *E = (uint32_t *)malloc((cnt + 1) * sizeof(uint32_t));
    if (!spf || !ptr || !used || !E) exit(1);

    for (uint64_t i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            for (uint64_t j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    E[0] = 0;
    E[1] = 1; used[1] = 1;
    if (cnt >= 2) { E[2] = 2; used[2] = 1; }
    for (uint64_t k = 3; k <= cnt; k++) {
        uint32_t prev = E[k - 1];
        uint32_t x = prev;
        uint64_t best = 0;
        while (x > 1) {
            uint32_t p = spf[x];
            while (x % p == 0) x /= p;
            uint64_t c = ptr[p] ? ptr[p] : p;
            while (c <= L && used[c]) c += p;
            ptr[p] = (uint32_t)c;
            if (best == 0 || c < best) best = c;
        }
        used[best] = 1;
        E[k] = (uint32_t)best;
    }
    free(spf); free(ptr); free(used);
    free(ekg_terms);
    ekg_terms = E;
    ekg_len = cnt;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n > ekg_len) {
        uint64_t cnt = 2 * (uint64_t)n;
        if (cnt < 2048) cnt = 2048;
        ekg_build(cnt);
    }
    uint64_t x = ekg_terms[n], y = (uint64_t)n;
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return (seq_t)x;
}
