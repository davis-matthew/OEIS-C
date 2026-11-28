/*
 * A031070  Position of n-th 2 in A031067.
 * https://oeis.org/A031070
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in the concatenation of
 *            base-8 representations of F(2), F(3), ... (A031067); computed by
 *            streaming big octal Fibonacci digits and memoizing positions
 * Range:     u8 n <= 32, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *A031070_p = 0, *A031070_c = 0;
static size_t A031070_pl = 0, A031070_cl = 0, A031070_cap = 0;
static idx_t *A031070_pos = 0;
static size_t A031070_cnt = 0, A031070_pcap = 0;
static idx_t A031070_total = 0;

static void A031070_init(void)
{
    A031070_cap = 64;
    A031070_p = (unsigned char *)calloc(A031070_cap, 1);
    A031070_c = (unsigned char *)calloc(A031070_cap, 1);
    A031070_p[0] = 1; A031070_pl = 1;   /* F1 */
    A031070_c[0] = 1; A031070_cl = 1;   /* F2 */
    A031070_pcap = 64;
    A031070_pos = (idx_t *)malloc(A031070_pcap * sizeof(idx_t));
}

static void A031070_step(void)
{
    size_t i;
    /* emit digits of current, MSB first */
    for (i = A031070_cl; i > 0; i--) {
        A031070_total++;
        if (A031070_c[i - 1] == 2) {
            if (A031070_cnt == A031070_pcap) {
                A031070_pcap *= 2;
                A031070_pos = (idx_t *)realloc(A031070_pos, A031070_pcap * sizeof(idx_t));
            }
            A031070_pos[A031070_cnt++] = A031070_total;
        }
    }
    /* ensure capacity */
    if (A031070_cl + 2 > A031070_cap) {
        size_t nc = A031070_cap * 2;
        A031070_p = (unsigned char *)realloc(A031070_p, nc);
        A031070_c = (unsigned char *)realloc(A031070_c, nc);
        memset(A031070_p + A031070_cap, 0, nc - A031070_cap);
        memset(A031070_c + A031070_cap, 0, nc - A031070_cap);
        A031070_cap = nc;
    }
    /* p = p + c (in place), then swap */
    {
        unsigned carry = 0;
        size_t len = A031070_cl > A031070_pl ? A031070_cl : A031070_pl;
        for (i = 0; i < len; i++) {
            unsigned s = (unsigned)A031070_p[i] + (unsigned)A031070_c[i] + carry;
            A031070_p[i] = (unsigned char)(s & 7);
            carry = s >> 3;
        }
        if (carry) { A031070_p[len] = (unsigned char)carry; len++; }
        A031070_pl = len;
    }
    {
        unsigned char *t = A031070_p; A031070_p = A031070_c; A031070_c = t;
        size_t tl = A031070_pl; A031070_pl = A031070_cl; A031070_cl = tl;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (!A031070_p) A031070_init();
    while (A031070_cnt < (size_t)n) A031070_step();
    return (seq_t)A031070_pos[n - 1];
}
