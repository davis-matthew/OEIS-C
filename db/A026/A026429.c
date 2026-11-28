/*
 * A026429  Position of n-th odd prime in A026417.
 * https://oeis.org/A026429
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th odd prime in A026417, computed by
 *            generating A026417 term by term (least integer > a(k-1) that is
 *            not a product a(i)*a(j), i<j, of earlier terms; a(1)=1, a(2)=3)
 *            and recording the indices of terms that are odd primes
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static uint64_t *A026429_seq = NULL;     /* A026417 terms (small values) */
static idx_t A026429_len = 0, A026429_cap = 0;
static idx_t *A026429_pos = NULL;        /* 1-based positions of odd primes */
static idx_t A026429_plen = 0, A026429_pcap = 0;

static void A026429_push_term(uint64_t v)
{
    if (A026429_len == A026429_cap) {
        idx_t nc = A026429_cap ? A026429_cap * 2 : 64;
        A026429_seq = (uint64_t *)realloc(A026429_seq, (size_t)nc * sizeof(uint64_t));
        A026429_cap = nc;
    }
    A026429_seq[A026429_len++] = v;
    if (v > 2 && is_prime((idx_t)v)) {
        if (A026429_plen == A026429_pcap) {
            idx_t nc = A026429_pcap ? A026429_pcap * 2 : 64;
            A026429_pos = (idx_t *)realloc(A026429_pos, (size_t)nc * sizeof(idx_t));
            A026429_pcap = nc;
        }
        A026429_pos[A026429_plen++] = A026429_len;
    }
}

static void A026429_next(void)
{
    idx_t k = A026429_len;
    uint64_t cand = A026429_seq[k - 1] + 1;
    for (;;) {
        bool is_product = false;
        for (idx_t i = 0; i < k && !is_product; ++i) {
            uint64_t ai = A026429_seq[i];
            if (ai * ai > cand) break;          /* need a(i) < a(j) */
            if (cand % ai == 0) {
                uint64_t y = cand / ai;
                idx_t lo = i + 1, hi = k;
                while (lo < hi) {
                    idx_t mid = (lo + hi) >> 1;
                    if (A026429_seq[mid] < y) lo = mid + 1;
                    else hi = mid;
                }
                if (lo < k && A026429_seq[lo] == y)
                    is_product = true;
            }
        }
        if (!is_product) break;
        ++cand;
    }
    A026429_push_term(cand);
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (A026429_len == 0) {
        A026429_push_term(1);
        A026429_push_term(3);
    }
    while (A026429_plen < n)
        A026429_next();
    return (seq_t)A026429_pos[n - 1];
}
