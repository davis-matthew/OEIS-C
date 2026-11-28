/*
 * A030607  Position of n-th 2 in A030604.
 * https://oeis.org/A030607
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in the base-6 digits of
 *            1,2,3,5,8,13,... (Fibonacci numbers) concatenated (A030604);
 *            computed by generating the digit stream with base-6 big addition
 * Range:     u8 n <= 51, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static unsigned char *A030607_fa = NULL, *A030607_fb = NULL, *A030607_fc = NULL;
static size_t A030607_la = 0, A030607_lb = 0, A030607_cap = 0;
static unsigned long long *A030607_ps = NULL;
static size_t A030607_cnt = 0, A030607_pcap = 0;
static unsigned long long A030607_pos = 0;
static bool A030607_init = false;

static void A030607_push(unsigned long long p)
{
    if (A030607_cnt >= A030607_pcap) {
        size_t nc = A030607_pcap ? A030607_pcap * 2 : 256;
        A030607_ps = (unsigned long long *)realloc(A030607_ps, nc * sizeof(unsigned long long));
        A030607_pcap = nc;
    }
    A030607_ps[A030607_cnt++] = p;
}

static void A030607_step(void)
{
    size_t i;
    /* emit digits of current Fibonacci number, most significant first */
    for (i = A030607_la; i > 0; --i) {
        A030607_pos++;
        if (A030607_fa[i - 1] == 2) A030607_push(A030607_pos);
    }
    /* make room */
    if (A030607_lb + 2 > A030607_cap) {
        size_t nc = A030607_cap * 2;
        A030607_fa = (unsigned char *)realloc(A030607_fa, nc);
        A030607_fb = (unsigned char *)realloc(A030607_fb, nc);
        A030607_fc = (unsigned char *)realloc(A030607_fc, nc);
        A030607_cap = nc;
    }
    unsigned carry = 0;
    for (i = 0; i < A030607_lb; ++i) {
        unsigned s = (i < A030607_la ? A030607_fa[i] : 0u) + A030607_fb[i] + carry;
        A030607_fc[i] = (unsigned char)(s % 6);
        carry = s / 6;
    }
    size_t lc = A030607_lb;
    if (carry) A030607_fc[lc++] = (unsigned char)carry;
    unsigned char *old = A030607_fa;
    A030607_fa = A030607_fb; A030607_la = A030607_lb;
    A030607_fb = A030607_fc; A030607_lb = lc;
    A030607_fc = old;
}

seq_t a(idx_t n)
{
    if (!A030607_init) {
        A030607_cap = 64;
        A030607_fa = (unsigned char *)calloc(A030607_cap, 1);
        A030607_fb = (unsigned char *)calloc(A030607_cap, 1);
        A030607_fc = (unsigned char *)calloc(A030607_cap, 1);
        A030607_fa[0] = 1; A030607_la = 1;
        A030607_fb[0] = 2; A030607_lb = 1;
        A030607_init = true;
    }
    while ((unsigned long long)A030607_cnt < (unsigned long long)n)
        A030607_step();
    return (seq_t)A030607_ps[(size_t)(n - 1)];
}
