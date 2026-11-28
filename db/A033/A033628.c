/*
 * A033628  Numbers that are in both the 1-additive and 0-additive sequences
 *          (A002858 and A033627).
 * https://oeis.org/A033628
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th Ulam number (A002858) that is 1, 2 or == 1 (mod 3),
 *            i.e. a term of A033627; computed by a sieve search
 * Range:     u8 n <= 15, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static uint64_t *A033628_terms = NULL;
static idx_t A033628_count = 0;
static idx_t A033628_cap = 0;
static unsigned char *A033628_freq = NULL;
static uint64_t A033628_fcap = 0;

static uint64_t *A033628_res = NULL;
static idx_t A033628_rcount = 0;
static idx_t A033628_rcap = 0;
static idx_t A033628_scanned = 0;

static void A033628_ensure_freq(uint64_t idx) {
    if (idx >= A033628_fcap) {
        uint64_t nc = A033628_fcap ? A033628_fcap : 1024;
        while (nc <= idx) nc *= 2;
        A033628_freq = (unsigned char *)realloc(A033628_freq, (size_t)nc);
        memset(A033628_freq + A033628_fcap, 0, (size_t)(nc - A033628_fcap));
        A033628_fcap = nc;
    }
}

static void A033628_push(uint64_t v) {
    idx_t j;
    if (A033628_count >= A033628_cap) {
        idx_t nc = A033628_cap ? A033628_cap * 2 : 256;
        A033628_terms = (uint64_t *)realloc(A033628_terms, (size_t)nc * sizeof(uint64_t));
        A033628_cap = nc;
    }
    A033628_ensure_freq(2 * v + 1);
    for (j = 0; j < A033628_count; j++) {
        uint64_t s = A033628_terms[j] + v;
        if (A033628_freq[s] < 2) A033628_freq[s]++;
    }
    A033628_terms[A033628_count++] = v;
}

static void A033628_next_ulam(void) {
    if (A033628_count == 0) {
        A033628_push(1);
        A033628_push(2);
        return;
    }
    uint64_t c = A033628_terms[A033628_count - 1] + 1;
    while (A033628_freq[c] != 1) c++;
    A033628_push(c);
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    while (A033628_rcount < n) {
        if (A033628_scanned >= A033628_count) A033628_next_ulam();
        uint64_t u = A033628_terms[A033628_scanned++];
        if (u == 1 || u == 2 || u % 3 == 1) {
            if (A033628_rcount >= A033628_rcap) {
                idx_t nc = A033628_rcap ? A033628_rcap * 2 : 64;
                A033628_res = (uint64_t *)realloc(A033628_res, (size_t)nc * sizeof(uint64_t));
                A033628_rcap = nc;
            }
            A033628_res[A033628_rcount++] = u;
        }
    }
    return (seq_t)A033628_res[n - 1];
}
