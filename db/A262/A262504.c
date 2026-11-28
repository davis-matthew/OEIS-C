/*
 * A262504  First differences of A262502.
 * https://oeis.org/A262504
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A262502(n+1) - A262502(n); A262502 computed by a sieve
 *            (least k with A261104(k) = n)
 * Range:     u8 n <= 1024, u16 n <= 1024, u32 n <= 1024, u64 n <= 1024,
 *            u128 n <= 1024, big any n
 * Validated: full, pass, 1025 terms through n = 1024 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static idx_t *A262502_rec_pos = NULL;
static idx_t A262502_rec_cnt = 0;
static idx_t A262502_cur_lim = 0;

static void A262502_rec_build(idx_t L)
{
    uint32_t *tau = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint32_t *val = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    idx_t *rp = (idx_t *)calloc((size_t)L + 2, sizeof(idx_t));
    if (!tau || !val || !rp) abort();
    for (idx_t i = 1; i <= L; ++i)
        for (idx_t j = i; j <= L; j += i)
            ++tau[j];
    idx_t cnt = 1;
    rp[0] = 0;
    uint32_t dmax = 0;
    for (idx_t k = 1; k <= L; ++k) {
        if (tau[k] > dmax) dmax = tau[k];
        val[k] = 1u + val[k - dmax];
        while ((idx_t)val[k] >= cnt) {
            rp[cnt] = k;
            ++cnt;
        }
    }
    free(A262502_rec_pos);
    A262502_rec_pos = rp;
    A262502_rec_cnt = cnt;
    A262502_cur_lim = L;
    free(tau);
    free(val);
}

static idx_t A262502_idx(idx_t n)
{
    while (n >= A262502_rec_cnt) {
        idx_t L = A262502_cur_lim ? A262502_cur_lim * 2 : 4096;
        A262502_rec_build(L);
    }
    return A262502_rec_pos[n];
}

seq_t a(idx_t n)
{
    idx_t hi = A262502_idx(n + 1);
    idx_t lo = A262502_idx(n);
    return (seq_t)(hi - lo);
}
