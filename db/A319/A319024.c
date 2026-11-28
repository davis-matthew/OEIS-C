/*
 * A319024  Inverse permutation to A319023.
 * https://oeis.org/A319024
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = k such that A319023(k) = n (inverse permutation of
 *            A319023); computed by BFS generation of A319023 from 1 (children
 *            A057168(k), A319021(k)) until n appears
 * Range:     u8 n <= 43, u16 n <= 90, u32 n <= 635, u64 n <= 2500,
 *            u128 n <= 2500, big any n
 * Validated: full, pass, 2500 terms through n = 2500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A057168_a(seq_t x)
{
    if (x == (seq_t)0) return (seq_t)0;
    seq_t c = (seq_t)1;
    while (((x / c) % (seq_t)2) == (seq_t)0) c = c * (seq_t)2;
    seq_t r = x + c;
    return (((r ^ x) >> 2) / c) | r;
}

static seq_t A319021_a(seq_t n)
{
    if (n == (seq_t)0) return (seq_t)0;
    seq_t tmp = n;
    unsigned char digits[4096];
    size_t len = 0;
    while (tmp > (seq_t)0) {
        digits[len++] = (unsigned char)(long long)(tmp % (seq_t)3);
        tmp /= (seq_t)3;
    }
    unsigned int sum = 0;
    for (size_t i = 0; i < len; ++i) sum += digits[i];

    unsigned char res[4100];
    unsigned int prefix = 0;
    for (size_t i = 0; i < len; ++i) {
        if (digits[i] < 2 && prefix >= 1) {
            unsigned int needed = prefix - 1;
            for (size_t j = 0; j < i; ++j) {
                unsigned int val = (needed > 2) ? 2 : needed;
                res[j] = (unsigned char)val;
                needed -= val;
            }
            for (size_t j = i; j < len; ++j)
                res[j] = (j == i) ? (unsigned char)(digits[j] + 1) : digits[j];
            seq_t result = 0;
            for (size_t j = len; j > 0; --j)
                result = result * (seq_t)3 + (seq_t)res[j - 1];
            return result;
        }
        prefix += digits[i];
    }
    size_t res_len = len + 1;
    unsigned int needed = sum - 1;
    for (size_t j = 0; j < res_len - 1; ++j) {
        unsigned int val = (needed > 2) ? 2 : needed;
        res[j] = (unsigned char)val;
        needed -= val;
    }
    res[res_len - 1] = 1;
    seq_t result = 0;
    for (size_t j = res_len; j > 0; --j)
        result = result * (seq_t)3 + (seq_t)res[j - 1];
    return result;
}

#define A319024_HB 1000003u

static seq_t *A319024_T = NULL;
static size_t *A319024_nxt = NULL;
static size_t *A319024_head = NULL;
static size_t A319024_cnt = 0, A319024_cap = 0, A319024_ptr = 0;

/* returns 1-based position of x in S, or 0 if absent */
static size_t A319024_find(seq_t x)
{
    size_t h = (size_t)(unsigned long long)(x % (seq_t)A319024_HB);
    for (size_t i = A319024_head[h]; i; i = A319024_nxt[i - 1])
        if (A319024_T[i - 1] == x) return i;
    return 0;
}

static void A319024_add(seq_t x)
{
    if (A319024_find(x)) return;
    size_t h = (size_t)(unsigned long long)(x % (seq_t)A319024_HB);
    if (A319024_cnt == A319024_cap) {
        size_t ncap = A319024_cap ? A319024_cap * 2 : 1024;
        seq_t *t2 = mem_new(seq_t, ncap);
        for (size_t i = 0; i < A319024_cnt; ++i) t2[i] = A319024_T[i];
        if (A319024_T) mem_free(A319024_T);
        A319024_T = t2;
        A319024_nxt = (size_t *)realloc(A319024_nxt, ncap * sizeof(size_t));
        A319024_cap = ncap;
    }
    A319024_T[A319024_cnt] = x;
    A319024_nxt[A319024_cnt] = A319024_head[h];
    A319024_head[h] = A319024_cnt + 1;
    A319024_cnt++;
}

seq_t a(idx_t n)
{
    if (A319024_head == NULL) {
        A319024_head = (size_t *)calloc(A319024_HB, sizeof(size_t));
        A319024_add((seq_t)1);
    }
    seq_t target = (seq_t)n;
    size_t pos = A319024_find(target);
    while (pos == 0) {
        seq_t k = A319024_T[A319024_ptr++];
        A319024_add(A057168_a(k));
        A319024_add(A319021_a(k));
        pos = A319024_find(target);
    }
    return (seq_t)pos;
}
