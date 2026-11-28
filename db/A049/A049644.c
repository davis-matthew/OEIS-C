/*
 * A049644  T(n,n), array T given by A049639.
 * https://oeis.org/A049644
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*Sum_{k=1..floor(n/2)} phi(k) + 1 for n >= 2, a(0) =
 *            a(1) = 0
 * Range:     u8 n <= 39, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: full, pass, 76 terms through n = 75 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *Phi_tab = NULL;   /* prefix sums of totient */
static uint64_t Phi_max = 0;

static void A049644_build(uint64_t m) {
    uint64_t lim = m < 1024 ? 1024 : m * 2;
    uint32_t *phi = (uint32_t *)malloc((lim + 1) * sizeof(uint32_t));
    uint64_t *tab = (uint64_t *)malloc((lim + 1) * sizeof(uint64_t));
    if (!phi || !tab) { free(phi); free(tab); return; }
    for (uint64_t i = 0; i <= lim; ++i) phi[i] = (uint32_t)i;
    for (uint64_t p = 2; p <= lim; ++p) {
        if (phi[p] == p) {
            for (uint64_t k = p; k <= lim; k += p)
                phi[k] -= phi[k] / (uint32_t)p;
        }
    }
    tab[0] = 0;
    for (uint64_t i = 1; i <= lim; ++i) tab[i] = tab[i - 1] + phi[i];
    free(phi);
    free(Phi_tab);
    Phi_tab = tab;
    Phi_max = lim;
}

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)(n >> 1);
    if (m == 0) return (seq_t)0;
    if (Phi_tab == NULL || m > Phi_max) A049644_build(m);
    return (seq_t)2 * (seq_t)Phi_tab[m] + 1;
}
