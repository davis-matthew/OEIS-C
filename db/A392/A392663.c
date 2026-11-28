/*
 * A392663  Indices of the upper Wythoff partition sequence of the triangular
 *          numbers; see A392660.
 * https://oeis.org/A392663
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003056(A392661(n)), i.e. the index j with U(n) = T(j),
 *            where U(n) comes from a greedy construction over triangular
 *            numbers T(k)=k(k+1)/2: L(n) = smallest unused T, U(n) = smallest
 *            T >= L(n) + T(n). Computed by simulation
 * Range:     u8 n <= 62, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A392663_uidx = NULL;
static uint64_t A392663_cnt = 0;
static unsigned char *A392663_used = NULL;
static size_t A392663_cap = 0;
static uint64_t A392663_lp = 1;
static uint64_t A392663_up = 0;
static size_t A392663_ucap = 0;

static unsigned __int128 A392663_T(uint64_t k)
{
    return ((unsigned __int128)k * (unsigned __int128)(k + 1)) / 2;
}

static void A392663_ensure(size_t need)
{
    if (need < A392663_cap) return;
    size_t nc = A392663_cap ? A392663_cap : 1024;
    while (nc <= need) nc *= 2;
    A392663_used = (unsigned char *)realloc(A392663_used, nc);
    memset(A392663_used + A392663_cap, 0, nc - A392663_cap);
    A392663_cap = nc;
}

static void A392663_extend(uint64_t n)
{
    if (n + 1 > A392663_ucap) {
        size_t nc = A392663_ucap ? A392663_ucap : 256;
        while (nc < n + 1) nc *= 2;
        A392663_uidx = (uint64_t *)realloc(A392663_uidx, nc * sizeof(uint64_t));
        A392663_ucap = nc;
    }
    while (A392663_cnt < n) {
        uint64_t k = A392663_cnt + 1;
        A392663_ensure((size_t)A392663_lp + 1);
        while (A392663_used[A392663_lp]) {
            A392663_lp++;
            A392663_ensure((size_t)A392663_lp + 1);
        }
        uint64_t L = A392663_lp;
        A392663_used[L] = 1;
        unsigned __int128 target = A392663_T(L) + A392663_T(k);
        uint64_t j = A392663_up + 1;
        if (j < L + 1) j = L + 1;
        while (A392663_T(j) < target) j++;
        A392663_ensure((size_t)j + 1);
        A392663_used[j] = 1;
        A392663_up = j;
        A392663_uidx[k] = j;
        A392663_cnt = k;
    }
}

seq_t a(idx_t n)
{
    A392663_extend((uint64_t)n);
    return (seq_t)A392663_uidx[n];
}
