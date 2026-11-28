/*
 * A022305  Exactly half the first a(n) terms of A022303 are 1's.
 * https://oeis.org/A022305
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m>=1 such that exactly m/2 of the first m terms of
 *            A022303 are 1's (computed by generating A022303 and scanning
 *            prefix counts)
 * Range:     u8 n <= 58, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A022305_s = NULL;
static uint64_t A022305_len = 0, A022305_cap = 0;
static uint64_t A022305_run_idx = 0, A022305_run_rem = 0;
static unsigned char A022305_run_val = 0;

static uint64_t *A022305_res = NULL;
static uint64_t A022305_rcnt = 0, A022305_rcap = 0;
static uint64_t A022305_pos = 0, A022305_ones = 0;

static void A022305_init(void)
{
    if (A022305_s != NULL)
        return;
    A022305_cap = 1024;
    A022305_s = (unsigned char *)malloc(A022305_cap);
    A022305_s[0] = 1;
    A022305_s[1] = 2;
    A022305_s[2] = 1;
    A022305_len = 3;
    A022305_run_idx = 4;
    A022305_run_val = 2;
    A022305_run_rem = A022305_s[1];
    A022305_rcap = 256;
    A022305_res = (uint64_t *)malloc(A022305_rcap * sizeof(uint64_t));
}

static void A022305_gen_one(void)
{
    if (A022305_len == A022305_cap) {
        A022305_cap *= 2;
        A022305_s = (unsigned char *)realloc(A022305_s, A022305_cap);
    }
    A022305_s[A022305_len++] = A022305_run_val;
    if (--A022305_run_rem == 0) {
        ++A022305_run_idx;
        A022305_run_val = (A022305_run_idx & 1) ? 1 : 2;
        A022305_run_rem = A022305_s[A022305_run_idx - 3];
    }
}

seq_t a(idx_t n)
{
    A022305_init();
    while (A022305_rcnt <= (uint64_t)n) {
        while (A022305_len <= A022305_pos)
            A022305_gen_one();
        if (A022305_s[A022305_pos] == 1)
            A022305_ones++;
        A022305_pos++;
        if (2 * A022305_ones == A022305_pos) {
            if (A022305_rcnt == A022305_rcap) {
                A022305_rcap *= 2;
                A022305_res = (uint64_t *)realloc(A022305_res, A022305_rcap * sizeof(uint64_t));
            }
            A022305_res[A022305_rcnt++] = A022305_pos;
        }
    }
    return (seq_t)A022305_res[n];
}
