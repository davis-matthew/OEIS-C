/*
 * A031074  Position of n-th 6 in A031067.
 * https://oeis.org/A031074
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 6 in the concatenation of the
 *            base-8 representations of F(2), F(3), F(4), ... (A031067);
 *            computed by streaming base-8 digits of Fibonacci numbers using
 *            digit-array addition
 * Range:     u8 n <= 23, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static unsigned char *A031074_p = 0, *A031074_c = 0, *A031074_t = 0;
static size_t A031074_pl = 0, A031074_cl = 0, A031074_cap = 0;
static idx_t A031074_total = 0;
static idx_t *A031074_pos = 0;
static size_t A031074_cnt = 0, A031074_pcap = 0;
static int A031074_init = 0;

static void A031074_push(idx_t position)
{
    if (A031074_cnt == A031074_pcap) {
        size_t nc = A031074_pcap ? A031074_pcap * 2 : 1024;
        A031074_pos = (idx_t *)realloc(A031074_pos, nc * sizeof(idx_t));
        A031074_pcap = nc;
    }
    A031074_pos[A031074_cnt++] = position;
}

static void A031074_step(void)
{
    /* emit digits of current Fibonacci number, MSB first */
    for (size_t i = A031074_cl; i-- > 0;) {
        A031074_total++;
        if (A031074_c[i] == 6) A031074_push(A031074_total);
    }
    /* next = prev + cur */
    if (A031074_cl + 2 > A031074_cap) {
        size_t nc = A031074_cap * 2;
        A031074_p = (unsigned char *)realloc(A031074_p, nc);
        A031074_c = (unsigned char *)realloc(A031074_c, nc);
        A031074_t = (unsigned char *)realloc(A031074_t, nc);
        A031074_cap = nc;
    }
    unsigned carry = 0;
    size_t i;
    for (i = 0; i < A031074_cl; i++) {
        unsigned s = A031074_c[i] + (i < A031074_pl ? A031074_p[i] : 0) + carry;
        A031074_t[i] = (unsigned char)(s & 7);
        carry = s >> 3;
    }
    size_t nl = A031074_cl;
    if (carry) A031074_t[nl++] = (unsigned char)carry;
    unsigned char *tmp = A031074_p;
    A031074_p = A031074_c;
    A031074_pl = A031074_cl;
    A031074_c = A031074_t;
    A031074_cl = nl;
    A031074_t = tmp;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (!A031074_init) {
        A031074_cap = 64;
        A031074_p = (unsigned char *)calloc(A031074_cap, 1);
        A031074_c = (unsigned char *)calloc(A031074_cap, 1);
        A031074_t = (unsigned char *)calloc(A031074_cap, 1);
        A031074_p[0] = 1; A031074_pl = 1;   /* F1 */
        A031074_c[0] = 1; A031074_cl = 1;   /* F2 */
        A031074_init = 1;
    }
    while (A031074_cnt < n) A031074_step();
    return (seq_t)A031074_pos[n - 1];
}
