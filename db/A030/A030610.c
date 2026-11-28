/*
 * A030610  Position of n-th 5 in A030604.
 * https://oeis.org/A030610
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (0-based, as in A030604) of the n-th digit 5 in
 *            the base-6 digits of F(1),F(2),... concatenated; computed by
 *            direct generation with base-6 big-digit Fibonacci
 * Range:     u8 n <= 40, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static unsigned char *A030610_buf[3] = {0, 0, 0};
static size_t A030610_cap = 0;
static size_t A030610_la = 0, A030610_lb = 0;
static unsigned char *A030610_A, *A030610_B, *A030610_C;
static bool A030610_init = false;
static uint64_t *A030610_pos = 0;
static size_t A030610_cnt = 0, A030610_pcap = 0;
static uint64_t A030610_total = 0;

static void A030610_grow(size_t need)
{
    if (need <= A030610_cap) return;
    size_t nc = A030610_cap ? A030610_cap : 64;
    while (nc < need) nc *= 2;
    unsigned char *old[3] = {A030610_A, A030610_B, A030610_C};
    unsigned char *nw[3];
    for (int i = 0; i < 3; i++) {
        nw[i] = (unsigned char *)calloc(nc, 1);
        for (size_t j = 0; j < A030610_cap; j++) nw[i][j] = old[i][j];
        free(old[i]);
    }
    A030610_A = nw[0]; A030610_B = nw[1]; A030610_C = nw[2];
    A030610_cap = nc;
}

seq_t a(idx_t n)
{
    if (!A030610_init) {
        A030610_init = true;
        A030610_A = A030610_B = A030610_C = 0;
        A030610_grow(64);
        A030610_A[0] = 1; A030610_la = 1;  /* F(1) = 1 */
        A030610_B[0] = 1; A030610_lb = 1;  /* F(2) = 1 */
    }
    while (A030610_cnt < (size_t)n) {
        /* emit digits of A, most significant first */
        for (size_t i = A030610_la; i-- > 0;) {
            if (A030610_A[i] == 5) {
                if (A030610_cnt == A030610_pcap) {
                    size_t nc = A030610_pcap ? A030610_pcap * 2 : 64;
                    A030610_pos = (uint64_t *)realloc(A030610_pos, nc * sizeof(uint64_t));
                    A030610_pcap = nc;
                }
                A030610_pos[A030610_cnt++] = A030610_total;
            }
            A030610_total++;
        }
        /* C = A + B */
        A030610_grow((A030610_la > A030610_lb ? A030610_la : A030610_lb) + 2);
        size_t m = A030610_la > A030610_lb ? A030610_la : A030610_lb;
        unsigned carry = 0;
        for (size_t i = 0; i < m; i++) {
            unsigned s = carry;
            if (i < A030610_la) s += A030610_A[i];
            if (i < A030610_lb) s += A030610_B[i];
            A030610_C[i] = (unsigned char)(s % 6);
            carry = s / 6;
        }
        size_t lc = m;
        if (carry) A030610_C[lc++] = (unsigned char)carry;
        /* rotate: A <- B, B <- C */
        unsigned char *t = A030610_A;
        A030610_A = A030610_B;
        A030610_B = A030610_C;
        A030610_C = t;
        A030610_la = A030610_lb;
        A030610_lb = lc;
    }
    return (seq_t)A030610_pos[(size_t)n - 1];
}
