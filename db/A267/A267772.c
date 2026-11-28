/*
 * A267772  Indices n of "late birds" (a(n) < a(k) for all k > n) in A267760
 *          (last digit of a(n) + first digit of a(n+1) occurs as substring in
 *          a(n+1)).
 * https://oeis.org/A267772
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search -- generate A267760 (a(0)=0, a(n+1) = smallest unused k
 *            whose decimal string contains (first digit of k + last digit of
 *            a(n)) as a substring); a(n) is a late bird iff the least unused
 *            value exceeds a(n); output those n
 * Range:     u8 n <= 25, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

static bool *A267772_used = NULL;
static size_t A267772_cap = 0;
static uint64_t *A267772_found = NULL;
static size_t A267772_fcnt = 0, A267772_fcap = 0;
static bool A267772_init = false;
static uint64_t A267772_prev = 0, A267772_idx = 0, A267772_mex = 1;

static void A267772_ensure(uint64_t v)
{
    if (v >= A267772_cap) {
        size_t nc = A267772_cap ? A267772_cap * 2 : 64;
        while (nc <= v) nc <<= 1;
        bool *t = (bool *)realloc(A267772_used, nc);
        if (!t) exit(1);
        memset(t + A267772_cap, 0, nc - A267772_cap);
        A267772_used = t;
        A267772_cap = nc;
    }
}

static void A267772_push(uint64_t v)
{
    if (A267772_fcnt >= A267772_fcap) {
        size_t nc = A267772_fcap ? A267772_fcap * 2 : 64;
        uint64_t *t = (uint64_t *)realloc(A267772_found, nc * sizeof(uint64_t));
        if (!t) exit(1);
        A267772_found = t;
        A267772_fcap = nc;
    }
    A267772_found[A267772_fcnt++] = v;
}

static bool A267772_contains(uint64_t cand, int sum)
{
    if (sum < 10) {
        if (cand == (uint64_t)sum) return true;
        for (uint64_t t = cand; t; t /= 10)
            if ((int)(t % 10) == sum) return true;
        return false;
    } else {
        int d1 = sum / 10, d2 = sum % 10, prev = -1;
        for (uint64_t t = cand; t; t /= 10) {
            int d = (int)(t % 10);
            if (prev != -1 && d == d1 && prev == d2) return true;
            prev = d;
        }
        return false;
    }
}

static int A267772_msd(uint64_t x)
{
    while (x >= 10) x /= 10;
    return (int)x;
}

seq_t a(idx_t n)
{
    if (!A267772_init) {
        A267772_init = true;
        A267772_ensure(16);
        A267772_used[0] = true;
        A267772_prev = 0;
        A267772_idx = 0;
        A267772_mex = 1;
        A267772_push(0);
    }
    while (A267772_fcnt < (size_t)n) {
        int last = (int)(A267772_prev % 10);
        uint64_t cand = A267772_mex;
        for (;; ++cand) {
            A267772_ensure(cand);
            if (A267772_used[cand]) continue;
            if (A267772_contains(cand, A267772_msd(cand) + last)) break;
        }
        A267772_used[cand] = true;
        A267772_prev = cand;
        A267772_idx++;
        for (;;) {
            A267772_ensure(A267772_mex);
            if (!A267772_used[A267772_mex]) break;
            A267772_mex++;
        }
        if (A267772_mex > cand) A267772_push(A267772_idx);
    }
    return (seq_t)A267772_found[(size_t)n - 1];
}
