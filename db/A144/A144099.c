/*
 * A144099  a(n) = A144098(n) represented in binary.
 * https://oeis.org/A144099
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = A144098(n) written in binary and read as a decimal
 *            number; A144098(1)=1, A144098(n) = smallest multiple of
 *            A144098(n-1) whose binary form contains the binary forms of 1..n
 *            (computed by search)
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 7, u64 n <= 14, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static void A144099_seq_to_bits(seq_t value, char **out, size_t *len)
{
    seq_t temp = value;
    size_t alloc = 32;
    char *rev = (char*)malloc(alloc);
    if (!rev) exit(EXIT_FAILURE);
    *len = 0;
    if (temp == (seq_t)0) {
        rev[(*len)++] = '0';
    } else {
        while (temp != (seq_t)0) {
            if (*len == alloc) {
                alloc <<= 1;
                rev = (char*)realloc(rev, alloc);
                if (!rev) exit(EXIT_FAILURE);
            }
            rev[(*len)++] = ((temp & (seq_t)1) == (seq_t)1) ? '1' : '0';
            temp = temp >> 1;
        }
    }
    *out = (char*)malloc(*len + 1);
    if (!*out) exit(EXIT_FAILURE);
    for (size_t i = 0; i < *len; ++i) (*out)[i] = rev[*len - 1 - i];
    (*out)[*len] = '\0';
    free(rev);
}

static void A144099_pat(size_t x, char *buf)
{
    char tmp[72];
    size_t len = 0;
    while (x) {
        tmp[len++] = (x & 1) ? '1' : '0';
        x >>= 1;
    }
    for (size_t i = 0; i < len; ++i) buf[i] = tmp[len - 1 - i];
    buf[len] = '\0';
}

static seq_t A144099_find(seq_t base, size_t n)
{
    seq_t cand = base;
    if (base == (seq_t)0) return (seq_t)0;
    char **pats = (char**)malloc((n + 1) * sizeof(char *));
    if (!pats) exit(EXIT_FAILURE);
    for (size_t i = 1; i <= n; ++i) {
        pats[i] = (char*)malloc(72);
        if (!pats[i]) exit(EXIT_FAILURE);
        A144099_pat(i, pats[i]);
    }
    seq_t result = (seq_t)0;
    while (1) {
        char *bits;
        size_t bl;
        A144099_seq_to_bits(cand, &bits, &bl);
        bool ok = true;
        for (size_t i = n; i >= 1; --i) {
            if (!strstr(bits, pats[i])) { ok = false; break; }
        }
        free(bits);
        if (ok) { result = cand; break; }
        seq_t nxt = cand + base;
        if (nxt < cand) { result = (seq_t)0; break; } /* overflow */
        cand = nxt;
    }
    for (size_t i = 1; i <= n; ++i) free(pats[i]);
    free(pats);
    return result;
}

static seq_t *A144099_vals = NULL;
static size_t A144099_cap = 0;
static size_t A144099_len = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t N = (size_t)n;
    if (A144099_len == 0) {
        A144099_cap = 16;
        A144099_vals = mem_new(seq_t, A144099_cap);
        A144099_vals[1] = (seq_t)1;
        A144099_len = 1;
    }
    if (N > A144099_len) {
        if (A144099_cap <= N) {
            size_t nc = A144099_cap;
            while (nc <= N) nc <<= 1;
            A144099_vals = mem_resize(seq_t, A144099_vals, nc);
            A144099_cap = nc;
        }
        for (size_t i = A144099_len + 1; i <= N; ++i)
            A144099_vals[i] = A144099_find(A144099_vals[i - 1], i);
        A144099_len = N;
    }
    char *bits;
    size_t bl;
    A144099_seq_to_bits(A144099_vals[N], &bits, &bl);
    seq_t r = (seq_t)0;
    for (size_t i = 0; i < bl; ++i) {
        r = r * 10 + (seq_t)(bits[i] == '1' ? 1 : 0);
    }
    free(bits);
    return r;
}
