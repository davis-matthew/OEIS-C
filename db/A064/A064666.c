/*
 * A064666  Regard A064413 as giving a permutation of the positive integers;
 *          sequence gives first infinite cycle, reading backwards beginning
 *          at its smallest term, 7.
 * https://oeis.org/A064666
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 7; a(n+1) = k where A064413(k) = a(n) (inverse of the EKG
 *            permutation); computed by generating the EKG sequence lazily and
 *            tracking positions of values
 * Range:     u8 n <= 77, u16 n <= 300, u32 n <= 525, u64 n <= 525,
 *            u128 n <= 525, big any n
 * Validated: full, pass, 525 terms through n = 525 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

static uint64_t *ekg_pos = NULL;   /* value -> index (0 if unused) */
static uint64_t *ekg_ptr = NULL;   /* prime -> current candidate multiple */
static uint64_t ekg_cap = 0;
static uint64_t ekg_last = 0;      /* last term value */
static uint64_t ekg_len = 0;       /* number of terms generated */

static uint64_t *chain_v = NULL;
static uint64_t chain_len = 0;
static uint64_t chain_cap = 0;

static void ekg_ensure(uint64_t v)
{
    if (v < ekg_cap) return;
    uint64_t nc = ekg_cap ? ekg_cap : 1024;
    while (nc <= v) nc *= 2;
    uint64_t *np = (uint64_t *)realloc(ekg_pos, nc * sizeof(uint64_t));
    uint64_t *nq = (uint64_t *)realloc(ekg_ptr, nc * sizeof(uint64_t));
    if (!np || !nq) exit(1);
    memset(np + ekg_cap, 0, (nc - ekg_cap) * sizeof(uint64_t));
    memset(nq + ekg_cap, 0, (nc - ekg_cap) * sizeof(uint64_t));
    ekg_pos = np;
    ekg_ptr = nq;
    ekg_cap = nc;
}

static void ekg_next(void)
{
    if (ekg_len == 0) {
        ekg_ensure(4);
        ekg_pos[1] = 1;
        ekg_pos[2] = 2;
        ekg_last = 2;
        ekg_len = 2;
        return;
    }
    uint64_t x = ekg_last;
    uint64_t best = 0;
    uint64_t p;
    for (p = 2; x > 1; ) {
        if (p * p > x) p = x;
        if (x % p == 0) {
            while (x % p == 0) x /= p;
            ekg_ensure(p);
            uint64_t m = ekg_ptr[p] ? ekg_ptr[p] : p;
            for (;;) {
                ekg_ensure(m);
                if (!ekg_pos[m]) break;
                m += p;
            }
            ekg_ptr[p] = m;
            if (best == 0 || m < best) best = m;
        }
        if (p == 2) p = 3; else p += 2;
    }
    ekg_len++;
    ekg_ensure(best);
    ekg_pos[best] = ekg_len;
    ekg_last = best;
}

static uint64_t ekg_find(uint64_t v)
{
    for (;;) {
        if (v < ekg_cap && ekg_pos[v]) return ekg_pos[v];
        ekg_next();
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (chain_len == 0) {
        chain_cap = 64;
        chain_v = (uint64_t *)malloc(chain_cap * sizeof(uint64_t));
        if (!chain_v) exit(1);
        chain_v[0] = 7;
        chain_len = 1;
    }
    while (chain_len < (uint64_t)n) {
        if (chain_len == chain_cap) {
            chain_cap *= 2;
            chain_v = (uint64_t *)realloc(chain_v, chain_cap * sizeof(uint64_t));
            if (!chain_v) exit(1);
        }
        chain_v[chain_len] = ekg_find(chain_v[chain_len - 1]);
        chain_len++;
    }
    return (seq_t)chain_v[n - 1];
}
