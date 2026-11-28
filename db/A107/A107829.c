/*
 * A107829  Indices of primes occurring in A107809.
 * https://oeis.org/A107829
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = pi(A107809(n)); computed by search: p(1)=prime(9),
 *            p(n)=smallest unused prime sharing a digit with p(n-1);
 *            a(n)=index of p(n)
 * Range:     u8 n <= 61, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A107829_pr = NULL;
static uint16_t *A107829_mk = NULL;
static bool *A107829_used = NULL;
static size_t A107829_cnt = 0;
static uint64_t A107829_lim = 0;

static uint64_t *A107829_res = NULL;
static size_t A107829_rlen = 0, A107829_rcap = 0;
static uint16_t A107829_lastmask = 0;

static uint16_t A107829_dmask(uint64_t v) {
    uint16_t m = 0;
    if (v == 0) return 1;
    while (v) { m |= (uint16_t)(1u << (v % 10)); v /= 10; }
    return m;
}

static void A107829_grow(void) {
    uint64_t lim = A107829_lim ? A107829_lim * 2 : 1024;
    char *s = (char *)calloc((size_t)lim + 1, 1);
    size_t c = 0, i, j;
    for (i = 2; i <= lim; i++) {
        if (!s[i]) {
            c++;
            for (j = i * i; j <= lim; j += i) s[j] = 1;
        }
    }
    uint64_t *pr = (uint64_t *)malloc(c * sizeof(uint64_t));
    uint16_t *mk = (uint16_t *)malloc(c * sizeof(uint16_t));
    bool *used = (bool *)calloc(c, sizeof(bool));
    size_t k = 0;
    for (i = 2; i <= lim; i++) {
        if (!s[i]) { pr[k] = i; mk[k] = A107829_dmask(i); k++; }
    }
    for (i = 0; i < A107829_cnt; i++) used[i] = A107829_used[i];
    free(s);
    free(A107829_pr); free(A107829_mk); free(A107829_used);
    A107829_pr = pr; A107829_mk = mk; A107829_used = used;
    A107829_cnt = c; A107829_lim = lim;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (!A107829_pr) A107829_grow();
    while (A107829_rlen < (size_t)n) {
        size_t idx = 0;
        if (A107829_rlen == 0) {
            idx = 8;
        } else {
            bool found = false;
            while (!found) {
                for (size_t i = 0; i < A107829_cnt; i++) {
                    if (!A107829_used[i] && (A107829_mk[i] & A107829_lastmask)) {
                        idx = i; found = true; break;
                    }
                }
                if (!found) A107829_grow();
            }
        }
        A107829_used[idx] = true;
        A107829_lastmask = A107829_mk[idx];
        if (A107829_rlen == A107829_rcap) {
            A107829_rcap = A107829_rcap ? A107829_rcap * 2 : 64;
            A107829_res = (uint64_t *)realloc(A107829_res, A107829_rcap * sizeof(uint64_t));
        }
        A107829_res[A107829_rlen++] = (uint64_t)idx + 1;
    }
    return (seq_t)A107829_res[(size_t)n - 1];
}
