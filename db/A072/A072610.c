/*
 * A072610  Values of transition of A072608(n) from alternating behavior
 *          (0,1,0,1,..) into steadily-1 (1,1,1,..) behavior or changing back.
 *          Expressing in terms of A072609(n): at n values it switches from
 *          steadily 0 into steadily 1 successive values or back.
 * https://oeis.org/A072610
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th value m such that A072609(m) != A072609(m+1), where
 *            A072609(m) = A072608(m)*A072608(m+1), A072608(m) = (prime(m) mod
 *            m) mod 2. Computed by a search: a segmented sieve walks the
 *            primes in order and records each m at which A072609 changes
 * Range:     u8 n <= 9, u16 n <= 19, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define TR_SEG ((uint64_t)1 << 18)

static uint64_t *tr_base = NULL;
static size_t tr_bn = 0, tr_bcap = 0;

static void tr_ensure_base(uint64_t limit)
{
    if (tr_bn == 0) {
        tr_bcap = 64;
        tr_base = (uint64_t *)malloc(tr_bcap * sizeof(uint64_t));
        if (!tr_base) abort();
        tr_base[tr_bn++] = 3;
    }
    while (tr_base[tr_bn - 1] < limit) {
        uint64_t c = tr_base[tr_bn - 1] + 2;
        for (;; c += 2) {
            bool ok = true;
            for (size_t i = 0; i < tr_bn; i++) {
                uint64_t q = tr_base[i];
                if (q * q > c) break;
                if (c % q == 0) { ok = false; break; }
            }
            if (ok) break;
        }
        if (tr_bn == tr_bcap) {
            tr_bcap *= 2;
            tr_base = (uint64_t *)realloc(tr_base, tr_bcap * sizeof(uint64_t));
            if (!tr_base) abort();
        }
        tr_base[tr_bn++] = c;
    }
}

static unsigned char *tr_flags = NULL;
static uint64_t tr_low = 3;      /* first odd number of current segment */
static uint64_t tr_pos = 0;      /* next index in segment */
static bool tr_have = false;
static bool tr_two_done = false;

static void tr_sieve_segment(void)
{
    if (!tr_flags) {
        tr_flags = (unsigned char *)malloc((size_t)TR_SEG);
        if (!tr_flags) abort();
    }
    if (tr_have) tr_low += 2 * TR_SEG;
    tr_have = true;
    uint64_t high = tr_low + 2 * TR_SEG;
    uint64_t sq = 1;
    while (sq * sq < high) sq++;
    tr_ensure_base(sq + 1);
    for (uint64_t i = 0; i < TR_SEG; i++) tr_flags[i] = 1;
    for (size_t b = 0; b < tr_bn; b++) {
        uint64_t p = tr_base[b];
        if (p * p >= high) break;
        uint64_t m = ((tr_low + p - 1) / p) * p;
        if ((m & 1) == 0) m += p;
        if (m < p * p) m = p * p;
        for (uint64_t j = m; j < high; j += 2 * p)
            tr_flags[(j - tr_low) / 2] = 0;
    }
    tr_pos = 0;
}

static uint64_t tr_next_prime(void)
{
    if (!tr_two_done) { tr_two_done = true; return 2; }
    for (;;) {
        if (!tr_have || tr_pos >= TR_SEG) tr_sieve_segment();
        while (tr_pos < TR_SEG) {
            uint64_t i = tr_pos++;
            if (tr_flags[i]) return tr_low + 2 * i;
        }
    }
}

static uint64_t *tr_terms = NULL;
static size_t tr_tn = 0, tr_tcap = 0;
static bool tr_init = false;
static uint64_t tr_k;           /* index of prime whose parity is P0 */
static unsigned tr_P0, tr_P1;

static unsigned tr_par(uint64_t idx)
{
    uint64_t p = tr_next_prime();
    return (unsigned)((p % idx) & 1);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (!tr_init) {
        tr_init = true;
        tr_tcap = 64;
        tr_terms = (uint64_t *)malloc(tr_tcap * sizeof(uint64_t));
        if (!tr_terms) abort();
        tr_k = 1;
        tr_P0 = tr_par(1);
        tr_P1 = tr_par(2);
    }
    while (tr_tn < (size_t)n) {
        unsigned P2 = tr_par(tr_k + 2);
        unsigned c0 = tr_P0 * tr_P1;
        unsigned c1 = tr_P1 * P2;
        if (c0 != c1) {
            if (tr_tn == tr_tcap) {
                tr_tcap *= 2;
                tr_terms = (uint64_t *)realloc(tr_terms, tr_tcap * sizeof(uint64_t));
                if (!tr_terms) abort();
            }
            tr_terms[tr_tn++] = tr_k;
        }
        tr_P0 = tr_P1;
        tr_P1 = P2;
        tr_k++;
    }
    return (seq_t)tr_terms[(size_t)n - 1];
}
