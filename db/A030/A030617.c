/*
 * A030617  a(n)=(# 1's)-(# 0's) in first n terms of A030604.
 * https://oeis.org/A030617
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (#1's) - (#0's) among the first n base-6 digits of the
 *            concatenation of Fibonacci numbers F(2), F(3), ... = 1, 2, 3, 5,
 *            8, ... (this is A030604 without its leading 0 and 1)
 * Range:     u8 n <= 79, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

static long long *A030617_pref = NULL;
static size_t A030617_plen = 0, A030617_pcap = 0;
static unsigned char *A030617_x = NULL, *A030617_y = NULL, *A030617_t = NULL;
static size_t A030617_xl = 0, A030617_yl = 0, A030617_cap = 0;
static bool A030617_init = false;

static void A030617_grow(size_t need)
{
    if (need <= A030617_cap) return;
    size_t nc = A030617_cap ? A030617_cap : 16;
    while (nc < need) nc *= 2;
    A030617_x = (unsigned char *)realloc(A030617_x, nc);
    A030617_y = (unsigned char *)realloc(A030617_y, nc);
    A030617_t = (unsigned char *)realloc(A030617_t, nc);
    A030617_cap = nc;
}

seq_t a(idx_t n)
{
    if (!A030617_init) {
        A030617_init = true;
        A030617_grow(16);
        A030617_x[0] = 1; A030617_xl = 1;   /* F(2) = 1 */
        A030617_y[0] = 2; A030617_yl = 1;   /* F(3) = 2 */
    }
    size_t target = (size_t)n;
    while (A030617_plen < target) {
        /* emit digits of x, most significant first */
        for (size_t i = A030617_xl; i-- > 0; ) {
            if (A030617_plen >= A030617_pcap) {
                A030617_pcap = A030617_pcap ? A030617_pcap * 2 : 64;
                A030617_pref = (long long *)realloc(A030617_pref,
                                    A030617_pcap * sizeof(long long));
            }
            int d = A030617_x[i];
            long long delta = (d == 1) ? 1 : (d == 0 ? -1 : 0);
            long long prev = A030617_plen ? A030617_pref[A030617_plen - 1] : 0;
            A030617_pref[A030617_plen++] = prev + delta;
        }
        /* t = x + y in base 6 (y >= x in length) */
        A030617_grow(A030617_yl + 2);
        unsigned carry = 0;
        size_t i;
        for (i = 0; i < A030617_yl; i++) {
            unsigned s = A030617_y[i] + (i < A030617_xl ? A030617_x[i] : 0) + carry;
            A030617_t[i] = (unsigned char)(s % 6);
            carry = s / 6;
        }
        size_t tl = A030617_yl;
        if (carry) { A030617_t[tl++] = (unsigned char)carry; }
        /* rotate: x <- y, y <- t, t <- old x */
        unsigned char *old = A030617_x;
        A030617_x = A030617_y; A030617_xl = A030617_yl;
        A030617_y = A030617_t; A030617_yl = tl;
        A030617_t = old;
    }
    long long v = A030617_pref[target - 1];
    return (seq_t)v;
}
