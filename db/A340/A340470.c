/*
 * A340470  Two adjacent integers sum up to a term of A036301.
 * https://oeis.org/A340470
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   greedy search: a(1)=0, a(n+1) = least unused k >= 0 such that
 *            a(n)+k is in A036301
 * Range:     u8 n <= 50, u16 n <= 10002, u32 n <= 10002, u64 n <= 10002,
 *            u128 n <= 10002, big any n
 * Validated: full, pass, 10002 terms through n = 10002 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static bool A340470_balanced(seq_t x)
{
    seq_t even = 0, odd = 0;
    while (x) {
        seq_t d = x % 10;
        if ((d & 1u) == 0)
            even += d;
        else
            odd += d;
        x /= 10;
    }
    return even == odd;
}

static seq_t *A340470_S = NULL;
static size_t A340470_slen = 0, A340470_scap = 0;

static void A340470_push(seq_t v)
{
    if (A340470_slen == A340470_scap) {
        size_t nc = A340470_scap ? A340470_scap * 2 : 1024;
        if (A340470_S == NULL)
            A340470_S = mem_new(seq_t, nc);
        else
            A340470_S = mem_resize(seq_t, A340470_S, nc);
        A340470_scap = nc;
    }
    A340470_S[A340470_slen++] = v;
}

static void A340470_extend(void)
{
    seq_t v = A340470_S[A340470_slen - 1];
    do { ++v; } while (!A340470_balanced(v));
    A340470_push(v);
}

seq_t a(idx_t n)
{
    static seq_t *T = NULL;
    static size_t tlen = 0, tcap = 0;
    static unsigned char *used = NULL;
    static size_t ucap = 0;

    if (n == 0) return (seq_t)0;

    if (T == NULL) {
        tcap = 1024;
        T = mem_new(seq_t, tcap);
        T[0] = 0;
        tlen = 1;
        ucap = 1024;
        used = (unsigned char *)calloc(ucap, 1);
        used[0] = 1;
        A340470_push((seq_t)0);
    }

    while ((idx_t)tlen < n) {
        seq_t prev = T[tlen - 1];
        while (A340470_S[A340470_slen - 1] < prev)
            A340470_extend();
        /* binary search first s >= prev */
        size_t lo = 0, hi = A340470_slen - 1;
        while (lo < hi) {
            size_t mid = lo + (hi - lo) / 2;
            if (A340470_S[mid] < prev) lo = mid + 1;
            else hi = mid;
        }
        size_t i = lo;
        size_t yi;
        seq_t y;
        for (;; i++) {
            if (i >= A340470_slen) A340470_extend();
            y = A340470_S[i] - prev;
            yi = (size_t)(long long)y;
            if (yi < ucap && used[yi]) continue;
            break;
        }
        if (yi >= ucap) {
            size_t nc = ucap;
            while (nc <= yi) nc *= 2;
            used = (unsigned char *)realloc(used, nc);
            for (size_t k = ucap; k < nc; k++) used[k] = 0;
            ucap = nc;
        }
        used[yi] = 1;
        if (tlen == tcap) {
            tcap *= 2;
            T = mem_resize(seq_t, T, tcap);
        }
        T[tlen++] = y;
    }
    return T[n - 1];
}
