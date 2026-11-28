/*
 * A107833  Indices of primes occurring in A107813.
 * https://oeis.org/A107833
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = pi(A107813(n)), where A107813(1)=41 and A107813(n) is the
 *            smallest unused prime containing a digit of A107813(n-1);
 *            computed by sieve and greedy search
 * Range:     u8 n <= 61, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

#define A107833_LIMIT 2000000u

static uint32_t *A107833_pr = NULL;
static size_t A107833_np = 0;
static unsigned char *A107833_used = NULL;
static uint32_t *A107833_res = NULL; /* pi values */
static size_t A107833_len = 0;
static size_t A107833_cap = 0;
static size_t A107833_prev = 0;      /* index of previous prime */

static unsigned A107833_mask(uint32_t x) {
    unsigned m = 0;
    do { m |= 1u << (x % 10); x /= 10; } while (x);
    return m;
}

static void A107833_init(void) {
    unsigned char *comp = (unsigned char *)calloc(A107833_LIMIT + 1, 1);
    size_t i, j;
    if (!comp) exit(1);
    for (i = 2; i * i <= A107833_LIMIT; ++i)
        if (!comp[i])
            for (j = i * i; j <= A107833_LIMIT; j += i) comp[j] = 1;
    A107833_pr = (uint32_t *)malloc(sizeof(uint32_t) * 150000);
    if (!A107833_pr) exit(1);
    for (i = 2; i <= A107833_LIMIT; ++i)
        if (!comp[i]) A107833_pr[A107833_np++] = (uint32_t)i;
    free(comp);
    A107833_used = (unsigned char *)calloc(A107833_np, 1);
    if (!A107833_used) exit(1);
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (!A107833_pr) A107833_init();
    while (A107833_len < (size_t)n) {
        size_t chosen = 0;
        if (A107833_len == 0) {
            size_t i;
            for (i = 0; i < A107833_np; ++i)
                if (A107833_pr[i] == 41) { chosen = i; break; }
        } else {
            unsigned m = A107833_mask(A107833_pr[A107833_prev]);
            size_t i;
            bool found = false;
            for (i = 0; i < A107833_np; ++i) {
                if (!A107833_used[i] && (A107833_mask(A107833_pr[i]) & m)) {
                    chosen = i; found = true; break;
                }
            }
            if (!found) return (seq_t)0;
        }
        A107833_used[chosen] = 1;
        A107833_prev = chosen;
        if (A107833_len >= A107833_cap) {
            A107833_cap = A107833_cap ? A107833_cap * 2 : 64;
            A107833_res = (uint32_t *)realloc(A107833_res, A107833_cap * sizeof(uint32_t));
            if (!A107833_res) exit(1);
        }
        A107833_res[A107833_len++] = (uint32_t)(chosen + 1);
    }
    return (seq_t)A107833_res[n - 1];
}
