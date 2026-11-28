/*
 * A250403  Indices of ones in A247149.
 * https://oeis.org/A250403
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index i (0-based) of the n-th digit equal to 1 in
 *            A247149; found by scanning A247149's digit stream
 * Range:     u8 n <= 51, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static bool A247149_init = false;
static unsigned char *A247149_dig = NULL;
static uint64_t A247149_dlen = 0, A247149_dcap = 0;
static bool *A247149_used = NULL;
static uint64_t A247149_ucap = 0;
static uint64_t A247149_steps = 0;
static uint64_t A247149_next_any = 0;
static uint64_t A247149_next_dig[10];

static bool A247149_has(uint64_t v, unsigned d)
{
    if (v == 0) return d == 0;
    while (v > 0) {
        if (v % 10 == d) return true;
        v /= 10;
    }
    return false;
}

static void A247149_ensure_used(uint64_t upto)
{
    if (A247149_ucap > upto) return;
    uint64_t nc = A247149_ucap == 0 ? 1024 : A247149_ucap;
    while (nc <= upto) nc <<= 1;
    bool *p = (bool *)realloc(A247149_used, nc * sizeof(bool));
    if (!p) exit(1);
    memset(p + A247149_ucap, 0, (nc - A247149_ucap) * sizeof(bool));
    A247149_used = p;
    A247149_ucap = nc;
}

static void A247149_push(unsigned char d)
{
    if (A247149_dlen == A247149_dcap) {
        uint64_t nc = A247149_dcap == 0 ? 1024 : A247149_dcap * 2;
        unsigned char *p = (unsigned char *)realloc(A247149_dig, nc);
        if (!p) exit(1);
        A247149_dig = p;
        A247149_dcap = nc;
    }
    A247149_dig[A247149_dlen++] = d;
}

static void A247149_step(void)
{
    uint64_t chosen;
    if (A247149_steps >= A247149_dlen) {
        uint64_t c = A247149_next_any;
        for (;;) {
            A247149_ensure_used(c);
            if (!A247149_used[c]) break;
            ++c;
        }
        chosen = c;
        A247149_next_any = c + 1;
    } else {
        unsigned r = A247149_dig[A247149_steps];
        uint64_t c = A247149_next_dig[r];
        for (;;) {
            A247149_ensure_used(c);
            if (!A247149_used[c] && A247149_has(c, r)) break;
            ++c;
        }
        chosen = c;
        A247149_next_dig[r] = c + 1;
    }
    A247149_ensure_used(chosen);
    A247149_used[chosen] = true;
    A247149_steps++;

    unsigned char buf[24];
    int p = 0;
    uint64_t t = chosen;
    if (t == 0) buf[p++] = 0;
    while (t > 0) {
        buf[p++] = (unsigned char)(t % 10);
        t /= 10;
    }
    for (int i = p - 1; i >= 0; --i) A247149_push(buf[i]);
}

static unsigned char A247149_digit(uint64_t n)
{
    if (!A247149_init) {
        for (int i = 0; i < 10; ++i) A247149_next_dig[i] = 0;
        A247149_init = true;
    }
    while (A247149_dlen <= n) A247149_step();
    return A247149_dig[n];
}

static uint64_t *A250403_pos = NULL;
static uint64_t A250403_cnt = 0, A250403_cap = 0, A250403_scan = 0;

seq_t a(idx_t n)
{
    while (A250403_cnt < (uint64_t)n) {
        if (A247149_digit(A250403_scan) == 1) {
            if (A250403_cnt == A250403_cap) {
                uint64_t nc = A250403_cap == 0 ? 1024 : A250403_cap * 2;
                uint64_t *p = (uint64_t *)realloc(A250403_pos, nc * sizeof(uint64_t));
                if (!p) exit(1);
                A250403_pos = p;
                A250403_cap = nc;
            }
            A250403_pos[A250403_cnt++] = A250403_scan;
        }
        A250403_scan++;
    }
    return (seq_t)A250403_pos[n - 1];
}
