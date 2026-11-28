/*
 * A346610  First differences of A203069.
 * https://oeis.org/A346610
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A203069(n+1) - A203069(n), where A203069 is built by a
 *            greedy search (smallest unused number of opposite parity whose
 *            sum with the previous term is composite)
 * Range:     i8 n <= 9999, i16 n <= 9999, i32 n <= 9999, i64 n <= 9999,
 *            i128 n <= 9999, big any n
 * Validated: full, pass, 9999 terms through n = 9999 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A203069_s = NULL;
static size_t A203069_len = 0, A203069_cap = 0;
static unsigned char *A203069_used = NULL;
static size_t A203069_ucap = 0;

static void A203069_ensure_used(size_t idx)
{
    if (idx < A203069_ucap) return;
    size_t nc = A203069_ucap ? A203069_ucap * 2 : 64;
    while (nc <= idx) nc *= 2;
    unsigned char *p = (unsigned char *)realloc(A203069_used, nc);
    if (!p) abort();
    memset(p + A203069_ucap, 0, nc - A203069_ucap);
    A203069_used = p;
    A203069_ucap = nc;
}

static void A203069_gen(size_t n)
{
    if (n > A203069_cap) {
        size_t nc = A203069_cap ? A203069_cap * 2 : 64;
        while (nc < n) nc *= 2;
        uint64_t *p = (uint64_t *)realloc(A203069_s, nc * sizeof(uint64_t));
        if (!p) abort();
        A203069_s = p;
        A203069_cap = nc;
    }
    while (A203069_len < n) {
        if (A203069_len == 0) {
            A203069_ensure_used(1);
            A203069_used[1] = 1;
            A203069_s[0] = 1;
            A203069_len = 1;
            continue;
        }
        uint64_t prev = A203069_s[A203069_len - 1];
        uint64_t cand = (prev & 1) ? 2 : 1;
        for (;; cand += 2) {
            A203069_ensure_used((size_t)cand);
            if (!A203069_used[cand] && !is_prime_u64(prev + cand)) break;
        }
        A203069_used[cand] = 1;
        A203069_s[A203069_len++] = cand;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    A203069_gen((size_t)n + 1);
    long long x = (long long)A203069_s[(size_t)n - 1];
    long long y = (long long)A203069_s[(size_t)n];
    return (seq_t)(y - x);
}
