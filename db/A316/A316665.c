/*
 * A316665  a(n) is the least k > 0 such that k*n does not belong to A002202.
 * https://oeis.org/A316665
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k > 0 such that k*n is not in A002202 (not a
 *            totient value); computed by a sieve of phi(m), m <= 7L, marking
 *            values <= L, doubling L until a non-totient multiple of n is
 *            found
 * Range:     u8 n <= 119, u16 n <= 4031, u32 n <= 4031, u64 n <= 4031,
 *            u128 n <= 4031, big n <= 4031
 * Validated: full, timeout, 4031 terms through n = 4031 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static unsigned char *a316665_tot = NULL;
static uint64_t a316665_L = 0;

static void a316665_build(uint64_t L) {
    uint64_t M = 7 * L, i, j;
    uint32_t *ph = (uint32_t *)malloc((size_t)(M + 1) * sizeof(uint32_t));
    unsigned char *tot = (unsigned char *)calloc((size_t)(L + 1), 1);
    if (!ph || !tot) { free(ph); free(tot); return; }
    for (i = 0; i <= M; i++) ph[i] = (uint32_t)i;
    for (i = 2; i <= M; i++) {
        if (ph[i] == (uint32_t)i) {
            for (j = i; j <= M; j += i) ph[j] -= ph[j] / (uint32_t)i;
        }
    }
    for (i = 1; i <= M; i++) if (ph[i] <= L) tot[ph[i]] = 1;
    free(ph);
    free(a316665_tot);
    a316665_tot = tot;
    a316665_L = L;
}

seq_t a(idx_t n) {
    uint64_t k;
    for (;;) {
        if (a316665_tot == NULL || a316665_L < (uint64_t)n) {
            uint64_t want = 64 * (uint64_t)n;
            if (want < 4096) want = 4096;
            if (want < 2 * a316665_L) want = 2 * a316665_L;
            a316665_build(want);
            if (a316665_tot == NULL) return 0;
        }
        for (k = 1; k * (uint64_t)n <= a316665_L; k++) {
            if (!a316665_tot[k * (uint64_t)n]) return (seq_t)k;
        }
        a316665_build(2 * a316665_L);
        if (a316665_tot == NULL) return 0;
    }
}
