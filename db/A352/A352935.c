/*
 * A352935  a(n) = A121216(n) - n.
 * https://oeis.org/A352935
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A121216(n) - n, where A121216: a(1)=1, a(2)=2; a(n) =
 *            smallest unused positive integer coprime to a(n-2) (computed by
 *            search)
 * Range:     i8 n <= 124, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static size_t A121216_len = 0;
static seq_t *A121216_seq = NULL;
static size_t A121216_cap = 0;
static bool *A121216_used = NULL;
static size_t A121216_used_cap = 0;
static size_t A121216_low = 1; /* smallest unused number */

static void A121216_ensure(size_t m)
{
    if (m <= A121216_used_cap)
        return;
    size_t nc = A121216_used_cap ? A121216_used_cap * 2 : 4;
    while (nc < m) nc <<= 1;
    bool *t = (bool*)realloc(A121216_used, (nc + 1) * sizeof(bool));
    for (size_t i = A121216_used_cap + 1; i <= nc; ++i) t[i] = false;
    A121216_used = t;
    A121216_used_cap = nc;
}

static seq_t A121216_a(idx_t n)
{
    if (A121216_len == 0) {
        A121216_cap = 4;
        A121216_seq = mem_new(seq_t, A121216_cap);
        A121216_seq[0] = (seq_t)1;
        A121216_seq[1] = (seq_t)2;
        A121216_len = 2;
        A121216_used_cap = 4;
        A121216_used = (bool*)calloc(A121216_used_cap + 1, sizeof(bool));
        A121216_used[1] = true;
        A121216_used[2] = true;
        A121216_low = 3;
    }
    while (A121216_len < (size_t)n) {
        seq_t pp = A121216_seq[A121216_len - 2];
        size_t cand = A121216_low;
        for (;;) {
            A121216_ensure(cand);
            if (!A121216_used[cand] && gcd((seq_t)cand, pp) == (seq_t)1)
                break;
            ++cand;
        }
        if (A121216_len == A121216_cap) {
            A121216_cap *= 2;
            A121216_seq = mem_resize(seq_t, A121216_seq, A121216_cap);
        }
        A121216_seq[A121216_len++] = (seq_t)cand;
        A121216_used[cand] = true;
        for (;;) {
            A121216_ensure(A121216_low);
            if (!A121216_used[A121216_low]) break;
            ++A121216_low;
        }
    }
    return A121216_seq[(size_t)(n - 1)];
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    return A121216_a(n) - (seq_t)n;
}
