/*
 * A256372  Fixed points of permutations A256210 and A256371.
 * https://oeis.org/A256372
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A256210(k) = k; computed by generating
 *            A256210 (lexicographically earliest permutation starting with 2
 *            with a(a(n)+a(n+1)) odd) and scanning for fixed points
 * Range:     u8 n <= 7, u16 n <= 21, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static uint64_t *F_perm = NULL;
static bool *F_used = NULL;
static bool *F_req = NULL;
static uint64_t F_cap = 0;
static uint64_t F_len = 0;
static uint64_t F_lo = 1;
static uint64_t *F_fix = NULL;
static uint64_t F_nfix = 0;
static uint64_t F_fixcap = 0;

static void F_ensure(uint64_t need)
{
    if (need <= F_cap) return;
    uint64_t nc = F_cap ? F_cap : 1024;
    while (nc < need) nc <<= 1;
    F_perm = (uint64_t *)realloc(F_perm, (nc + 1) * sizeof(uint64_t));
    F_used = (bool *)realloc(F_used, (nc + 1) * sizeof(bool));
    F_req = (bool *)realloc(F_req, (nc + 1) * sizeof(bool));
    for (uint64_t i = F_cap ? F_cap + 1 : 0; i <= nc; ++i) {
        F_perm[i] = 0;
        F_used[i] = false;
        F_req[i] = false;
    }
    F_cap = nc;
}

static void F_init(void)
{
    if (F_perm != NULL) return;
    F_ensure(1024);
    F_perm[1] = 2;
    F_used[2] = true;
    F_len = 1;
    F_lo = 1;
}

static void F_step(void)
{
    uint64_t cur = F_len + 1;
    F_ensure(cur);
    bool needOdd = F_req[cur];
    while (F_used[F_lo]) ++F_lo;
    uint64_t cand = F_lo;
    uint64_t prev = F_perm[cur - 1];
    for (;; ++cand) {
        F_ensure(cand);
        if (F_used[cand]) continue;
        if (needOdd && ((cand & 1) == 0)) continue;
        uint64_t S = prev + cand;
        if (S <= F_len) {
            if ((F_perm[S] & 1) == 0) continue;
        } else {
            F_ensure(S);
            F_req[S] = true;
        }
        break;
    }
    F_perm[cur] = cand;
    F_used[cand] = true;
    F_len = cur;
    if (cand == cur) {
        if (F_nfix >= F_fixcap) {
            F_fixcap = F_fixcap ? F_fixcap * 2 : 64;
            F_fix = (uint64_t *)realloc(F_fix, F_fixcap * sizeof(uint64_t));
        }
        F_fix[F_nfix++] = cur;
    }
}

seq_t a(idx_t n)
{
    F_init();
    while (F_nfix < (uint64_t)n) F_step();
    return (seq_t)F_fix[n - 1];
}
