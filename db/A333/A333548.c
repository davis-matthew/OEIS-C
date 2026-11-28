/*
 * A333548  Numbers k such that A005132(k-1) = k.
 * https://oeis.org/A333548
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search -- generate Recaman's sequence A005132 (a(0)=0;
 *            a(k)=a(k-1)-k if nonnegative and not already present, else
 *            a(k-1)+k) and collect the k with A005132(k-1) = k
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 8, u64 n <= 8, u128 n <= 8,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A333548_bits = NULL;
static uint64_t A333548_words = 0;      /* bitset size in 64-bit words */
static uint64_t A333548_cur = 0;        /* A005132(i-1) */
static uint64_t A333548_i = 1;          /* next index k to examine */
static bool A333548_init = false;
static uint64_t *A333548_terms = NULL;
static uint64_t A333548_nterms = 0, A333548_tcap = 0;

static void A333548_grow(uint64_t v) {
    uint64_t need = (v >> 6) + 1;
    uint64_t nw = A333548_words ? A333548_words : 1024;
    while (nw < need) nw *= 2;
    uint64_t *nb = (uint64_t *)realloc(A333548_bits, (size_t)nw * sizeof(uint64_t));
    memset(nb + A333548_words, 0, (size_t)(nw - A333548_words) * sizeof(uint64_t));
    A333548_bits = nb;
    A333548_words = nw;
}

seq_t a(idx_t n) {
    if (!A333548_init) {
        A333548_init = true;
        A333548_grow((uint64_t)1 << 24);
        A333548_bits[0] |= 1ULL;        /* A005132(0) = 0 */
        A333548_cur = 0;
        A333548_i = 1;
    }
    uint64_t cur = A333548_cur;
    uint64_t i = A333548_i;
    while (A333548_nterms < (uint64_t)n) {
        if (cur == i) {
            if (A333548_nterms >= A333548_tcap) {
                uint64_t nc = A333548_tcap ? A333548_tcap * 2 : 64;
                A333548_terms = (uint64_t *)realloc(A333548_terms, (size_t)nc * sizeof(uint64_t));
                A333548_tcap = nc;
            }
            A333548_terms[A333548_nterms++] = i;
        }
        uint64_t next;
        if (cur >= i) {
            uint64_t cand = cur - i;
            if ((A333548_bits[cand >> 6] >> (cand & 63)) & 1ULL) next = cur + i;
            else next = cand;
        } else {
            next = cur + i;
        }
        if ((next >> 6) >= A333548_words) A333548_grow(next);
        A333548_bits[next >> 6] |= 1ULL << (next & 63);
        cur = next;
        i++;
    }
    A333548_cur = cur;
    A333548_i = i;
    return (seq_t)A333548_terms[n - 1];
}
