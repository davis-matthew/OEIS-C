/*
 * A030609  Position of n-th 4 in A030604.
 * https://oeis.org/A030609
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 0-based position of the n-th digit 4 in the base-6 digits
 *            of F(1),F(2),F(3),... juxtaposed (A030604); computed by
 *            generating the digits (big-number Fibonacci in base 6)
 * Range:     u8 n <= 45, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint64_t *A030609_pos = NULL;
static size_t A030609_cnt = 0, A030609_pcap = 0;
static unsigned char *A030609_x = NULL, *A030609_y = NULL;
static size_t A030609_lx = 0, A030609_ly = 0, A030609_dcap = 0;
static uint64_t A030609_cur = 0;

static void A030609_step(void)
{
    if (!A030609_x) {
        A030609_dcap = 64;
        A030609_x = (unsigned char *)calloc(A030609_dcap, 1);
        A030609_y = (unsigned char *)calloc(A030609_dcap, 1);
        A030609_x[0] = 1; A030609_lx = 1;
        A030609_y[0] = 1; A030609_ly = 1;
        A030609_cur = 0;
    }
    /* emit digits of x */
    for (size_t i = A030609_lx; i-- > 0;) {
        if (A030609_x[i] == 4) {
            if (A030609_cnt == A030609_pcap) {
                A030609_pcap = A030609_pcap ? A030609_pcap * 2 : 256;
                A030609_pos = (uint64_t *)realloc(A030609_pos, A030609_pcap * sizeof(uint64_t));
            }
            A030609_pos[A030609_cnt++] = A030609_cur;
        }
        A030609_cur++;
    }
    /* x += y (ly >= lx), then swap */
    if (A030609_ly + 2 > A030609_dcap) {
        size_t nc = A030609_dcap * 2;
        while (nc < A030609_ly + 2) nc *= 2;
        unsigned char *nx = (unsigned char *)calloc(nc, 1);
        unsigned char *ny = (unsigned char *)calloc(nc, 1);
        memcpy(nx, A030609_x, A030609_lx);
        memcpy(ny, A030609_y, A030609_ly);
        free(A030609_x); free(A030609_y);
        A030609_x = nx; A030609_y = ny; A030609_dcap = nc;
    }
    unsigned carry = 0;
    size_t i;
    for (i = 0; i < A030609_ly; i++) {
        unsigned s = (i < A030609_lx ? A030609_x[i] : 0) + A030609_y[i] + carry;
        A030609_x[i] = (unsigned char)(s % 6);
        carry = s / 6;
    }
    size_t nl = A030609_ly;
    if (carry) { A030609_x[nl++] = (unsigned char)carry; }
    unsigned char *t = A030609_x; A030609_x = A030609_y; A030609_y = t;
    A030609_lx = A030609_ly;
    A030609_ly = nl;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while ((uint64_t)A030609_cnt < (uint64_t)n) A030609_step();
    return (seq_t)A030609_pos[(size_t)(n - 1)];
}
