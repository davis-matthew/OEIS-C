/*
 * A259311  First differences of A098058.
 * https://oeis.org/A259311
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A098058(n+1) - A098058(n), where A098058 lists the last
 *            prime of each run of consecutive primes with the same residue
 *            mod 4, starting with 2 (computed by prime generation and run
 *            detection)
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A259311_pr = NULL;
static size_t A259311_pr_cnt = 0, A259311_pr_cap = 0;
static uint64_t *A259311_tm = NULL;
static size_t A259311_tm_cnt = 0, A259311_tm_cap = 0;
static uint64_t A259311_cand = 3;

static void A259311_push(uint64_t **arr, size_t *cnt, size_t *cap, uint64_t v)
{
    if (*cnt == *cap) {
        size_t nc = *cap ? *cap * 2 : 64;
        uint64_t *t = (uint64_t *)realloc(*arr, nc * sizeof(uint64_t));
        if (!t) exit(1);
        *arr = t;
        *cap = nc;
    }
    (*arr)[(*cnt)++] = v;
}

static bool A259311_isprime(uint64_t c)
{
    for (size_t i = 1; i < A259311_pr_cnt; ++i) {
        uint64_t p = A259311_pr[i];
        if (p * p > c) break;
        if (c % p == 0) return false;
    }
    return true;
}

static void A259311_ensure(size_t need)
{
    if (A259311_pr_cnt == 0) {
        A259311_push(&A259311_pr, &A259311_pr_cnt, &A259311_pr_cap, 2);
        A259311_push(&A259311_tm, &A259311_tm_cnt, &A259311_tm_cap, 2);
    }
    while (A259311_tm_cnt < need) {
        uint64_t c = A259311_cand;
        A259311_cand += 2;
        if (A259311_isprime(c)) {
            uint64_t prev = A259311_pr[A259311_pr_cnt - 1];
            if (prev != 2 && (prev & 3) != (c & 3))
                A259311_push(&A259311_tm, &A259311_tm_cnt, &A259311_tm_cap, prev);
            A259311_push(&A259311_pr, &A259311_pr_cnt, &A259311_pr_cap, c);
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    A259311_ensure((size_t)n + 1);
    return (seq_t)(A259311_tm[n] - A259311_tm[n - 1]);
}
