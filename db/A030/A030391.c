/*
 * A030391  a(n)=least k such that base 4 representation of n begins at s(k),
 *          where s=A030386.
 * https://oeis.org/A030391
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-4 digits of n (most
 *            significant first) match s(k), s(k+1), ... where s = A030386;
 *            computed by search over the generated digit stream
 * Range:     u8 n <= 63, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *A030391_buf = 0;
static size_t A030391_len = 0, A030391_cap = 0;
static uint64_t A030391_num = 0;

static void A030391_extend(size_t need)
{
    while (A030391_len < need) {
        uint64_t t = A030391_num++;
        unsigned char d[40];
        int c = 0;
        if (t == 0) d[c++] = 0;
        while (t > 0) { d[c++] = (unsigned char)(t & 3); t >>= 2; }
        if (A030391_len + (size_t)c > A030391_cap) {
            size_t nc = A030391_cap ? A030391_cap * 2 : 4096;
            unsigned char *nb = (unsigned char *)realloc(A030391_buf, nc);
            if (!nb) return;
            A030391_buf = nb;
            A030391_cap = nc;
        }
        for (int i = 0; i < c; i++) A030391_buf[A030391_len++] = d[i];
    }
}

seq_t a(idx_t n)
{
    unsigned char dg[40];
    int L = 0;
    idx_t t = n;
    unsigned char tmp[40];
    if (t == 0) tmp[L++] = 0;
    while (t > 0) { tmp[L++] = (unsigned char)(t & 3); t >>= 2; }
    for (int i = 0; i < L; i++) dg[i] = tmp[L - 1 - i];

    for (size_t k = 0;; k++) {
        A030391_extend(k + (size_t)L);
        if (A030391_len < k + (size_t)L) return 0;
        if (memcmp(A030391_buf + k, dg, (size_t)L) == 0)
            return (seq_t)k;
    }
}
