/*
 * A023630  a(n) = s(2n) - s(2n-1), where s( ) is sequence A023629.
 * https://oeis.org/A023630
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(2n) - s(2n-1), where s = A023629: s(1)=1, s(n) =
 *            c(floor(n/2)) + n, c = complement of s
 * Range:     u8 n <= 99, u16 n <= 99, u32 n <= 99, u64 n <= 99, u128 n <= 99,
 *            big any n
 * Validated: partial, pass, 99 terms through n = 99 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static void A023629_ensure_used_cap(idx_t new_cap);
static void A023629_ensure_comp_len(idx_t k);
static void A023629_ensure_a_len(idx_t n);

static seq_t *A023629_a_seq = NULL;
static idx_t A023629_a_cap = 0, A023629_a_len = 0;

static seq_t *A023629_comp_seq = NULL;
static idx_t A023629_comp_cap = 0, A023629_comp_len = 0;

static uint8_t *A023629_used_flag = NULL;
static idx_t A023629_used_cap = 0;

static idx_t A023629_next_candidate = 1;

static void A023629_ensure_used_cap(idx_t new_cap)
{
    if (new_cap <= A023629_used_cap)
        return;
    size_t new_sz = (size_t)new_cap;
    uint8_t *tmp = (uint8_t *)realloc(A023629_used_flag, new_sz);
    if (!tmp)
        exit(1);
    if (new_sz > (size_t)A023629_used_cap)
        memset(tmp + A023629_used_cap, 0, new_sz - (size_t)A023629_used_cap);
    A023629_used_flag = tmp;
    A023629_used_cap = new_cap;
}

static void A023629_ensure_comp_len(idx_t k)
{
    while (A023629_comp_len < k) {
        while (true) {
            if (A023629_next_candidate >= A023629_used_cap)
                A023629_ensure_used_cap(A023629_next_candidate + 1);
            if (!A023629_used_flag[(idx_t)A023629_next_candidate]) {
                A023629_comp_len++;
                if (A023629_comp_len > A023629_comp_cap) {
                    idx_t new_cap = A023629_comp_cap ? A023629_comp_cap * 2 : 2;
                    if (new_cap < A023629_comp_len)
                        new_cap = A023629_comp_len;
                    seq_t *new_arr = mem_resize(seq_t, A023629_comp_seq, (new_cap + 1));
                    if (!new_arr)
                        exit(1);
                    A023629_comp_seq = new_arr;
                    A023629_comp_cap = new_cap;
                }
                A023629_comp_seq[A023629_comp_len] = (seq_t)A023629_next_candidate;
                A023629_next_candidate++;
                break;
            }
            A023629_next_candidate++;
        }
    }
}

static void A023629_ensure_a_len(idx_t n)
{
    while (A023629_a_len < n) {
        A023629_a_len++;
        idx_t i = A023629_a_len;
        seq_t val;
        if (i == 1) {
            val = (seq_t)1;
        } else {
            idx_t k = i / 2;
            A023629_ensure_comp_len(k);
            val = A023629_comp_seq[k] + (seq_t)i;
        }

        if ((idx_t)val >= A023629_used_cap)
            A023629_ensure_used_cap((idx_t)val + 1);
        A023629_used_flag[(idx_t)val] = 1;

        if (i > A023629_a_cap) {
            idx_t new_cap = A023629_a_cap ? A023629_a_cap * 2 : 2;
            if (new_cap < i)
                new_cap = i;
            seq_t *new_a = mem_resize(seq_t, A023629_a_seq, (new_cap + 1));
            if (!new_a)
                exit(1);
            A023629_a_seq = new_a;
            A023629_a_cap = new_cap;
        }
        A023629_a_seq[i] = val;
    }
}

static seq_t A023629_a(idx_t n)
{
    A023629_ensure_a_len(n);
    return A023629_a_seq[n];
}

seq_t a(idx_t n)
{
    seq_t hi = A023629_a(2 * n);
    seq_t lo = A023629_a(2 * n - 1);
    return hi - lo;
}
