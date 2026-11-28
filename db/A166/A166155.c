/*
 * A166155  Numbers n such that number of divisors of n + number of perfect
 *          partitions of (n-1) is prime.
 * https://oeis.org/A166155
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   search: a(n) = n-th k >= 1 such that A000005(k) + A002033(k-1)
 *            is prime, where A002033(k-1) = H(k) = number of ordered
 *            factorizations of k, H(1) = 1, H(k) = Sum_{d|k, d<k} H(d)
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *hf_tab = NULL;   /* hf_tab[m] = ordered factorizations of m, valid for m <= hf_done */
static uint64_t hf_cap = 0;
static uint64_t hf_done = 0;
static uint64_t *terms = NULL;
static uint64_t terms_cnt = 0;
static uint64_t terms_cap = 0;
static uint64_t next_cand = 1;

static void A166155_hf_extend(uint64_t m)
{
    if (m >= hf_cap) {
        uint64_t nc = hf_cap ? hf_cap * 2 : 1024;
        uint64_t *nt;
        uint64_t i;
        while (nc <= m) nc *= 2;
        nt = (uint64_t *)malloc((size_t)nc * sizeof(uint64_t));
        for (i = 0; i < nc; i++) nt[i] = 0;
        if (hf_tab) {
            for (i = 0; i <= hf_done; i++) nt[i] = hf_tab[i];
            free(hf_tab);
        }
        hf_tab = nt;
        hf_cap = nc;
    }
    while (hf_done < m) {
        uint64_t k = hf_done + 1;
        uint64_t s = 0;
        if (k == 1) {
            s = 1;
        } else {
            uint64_t i;
            for (i = 1; i * i <= k; i++) {
                if (k % i == 0) {
                    uint64_t j = k / i;
                    if (i < k) s += hf_tab[i];
                    if (j != i && j < k) s += hf_tab[j];
                }
            }
        }
        hf_tab[k] = s;
        hf_done = k;
    }
}

static uint64_t A166155_div_count(uint64_t m)
{
    uint64_t r = 1;
    uint64_t p;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            r *= (e + 1);
        }
    }
    if (m > 1) r *= 2;
    return r;
}

static bool A166155_isprime(uint64_t v)
{
    uint64_t d;
    if (v < 2) return false;
    if (v < 4) return true;
    if (v % 2 == 0 || v % 3 == 0) return false;
    for (d = 5; d <= v / d; d += 6) {
        if (v % d == 0 || v % (d + 2) == 0) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    while (terms_cnt < (uint64_t)n) {
        uint64_t k = next_cand++;
        uint64_t v;
        A166155_hf_extend(k);
        v = hf_tab[k] + A166155_div_count(k);
        if (A166155_isprime(v)) {
            if (terms_cnt == terms_cap) {
                uint64_t nc = terms_cap ? terms_cap * 2 : 256;
                uint64_t *nt = (uint64_t *)malloc((size_t)nc * sizeof(uint64_t));
                uint64_t i;
                for (i = 0; i < terms_cnt; i++) nt[i] = terms[i];
                if (terms) free(terms);
                terms = nt;
                terms_cap = nc;
            }
            terms[terms_cnt++] = k;
        }
    }
    return (seq_t)terms[n - 1];
}
