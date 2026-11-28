/*
 * A348241  A307720(2*n+1).
 * https://oeis.org/A348241
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A307720(2*n+1); A307720 is built greedily:
 *            lexicographically earliest positive integers such that exactly k
 *            adjacent pairs have product k
 * Range:     u8 n <= 6685, u16 n <= 14222, u32 n <= 14222, u64 n <= 14222,
 *            u128 n <= 14222, big any n
 * Validated: full, pass, 14223 terms through n = 14222 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A307720_seq = NULL;
static size_t A307720_len = 0;
static size_t A307720_cap = 0;
static unsigned long long *A307720_cnt = NULL;
static size_t A307720_cnt_cap = 0;

static void A307720_extend(size_t target)
{
    if (A307720_len == 0) {
        A307720_cap = 64;
        A307720_seq = mem_new(seq_t, A307720_cap);
        A307720_seq[0] = (seq_t)1;
        A307720_len = 1;
        A307720_cnt_cap = 1024;
        A307720_cnt = (unsigned long long *)calloc(A307720_cnt_cap, sizeof(unsigned long long));
    }
    while (A307720_len < target) {
        seq_t prev = A307720_seq[A307720_len - 1];
        seq_t x = (seq_t)1;
        for (;;) {
            seq_t prod = prev * x;
            size_t pi = (size_t)(unsigned long long)prod;
            if (pi >= A307720_cnt_cap) {
                size_t nc = A307720_cnt_cap;
                while (nc <= pi) nc <<= 1;
                A307720_cnt = (unsigned long long *)realloc(A307720_cnt, nc * sizeof(unsigned long long));
                memset(A307720_cnt + A307720_cnt_cap, 0, (nc - A307720_cnt_cap) * sizeof(unsigned long long));
                A307720_cnt_cap = nc;
            }
            if ((seq_t)A307720_cnt[pi] < prod) {
                A307720_cnt[pi]++;
                if (A307720_len >= A307720_cap) {
                    A307720_seq = mem_resize(seq_t, A307720_seq, A307720_cap * 2);
                    A307720_cap *= 2;
                }
                A307720_seq[A307720_len++] = x;
                break;
            }
            x++;
        }
    }
}

seq_t a(idx_t n)
{
    size_t k = (size_t)(2 * n + 1);
    A307720_extend(k);
    return A307720_seq[k - 1];
}
