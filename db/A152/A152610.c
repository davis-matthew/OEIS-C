/*
 * A152610  Primes appearing in A152607.
 * https://oeis.org/A152610
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = 10*d(n) + d(n+1), where d(k) is the k-th digit of the
 *            concatenation of the terms of A152607 (d(1)=1); computed by
 *            generating A152607 (a(1)=1, then the smallest larger integer
 *            whose digit pairs are all prime) and reading consecutive digit
 *            pairs
 * Range:     u8 n <= 10, u16 n <= 81, u32 n <= 153, u64 n <= 153,
 *            u128 n <= 153, big any n
 * Validated: full, pass, 153 terms through n = 153 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static bool A152610_adj[10][10];
static bool A152610_adj_inited = false;

static bool A152610_small_prime(int v)
{
    if (v < 2) return false;
    for (int i = 2; i * i <= v; ++i)
        if (v % i == 0) return false;
    return true;
}

static void A152610_init(void)
{
    if (A152610_adj_inited) return;
    for (int x = 0; x <= 9; ++x)
        for (int y = 0; y <= 9; ++y)
            A152610_adj[x][y] = A152610_small_prime(x * 10 + y);
    A152610_adj_inited = true;
}

static bool A152610_valid(seq_t cand, int last_digit)
{
    int digits[256];
    int len = 0;
    seq_t tmp = cand;
    while (tmp > 0) {
        digits[len++] = (int)(tmp % 10);
        tmp /= 10;
    }
    if (len == 0) return false;
    if (!A152610_adj[last_digit][digits[len - 1]]) return false;
    for (int i = len - 1; i > 0; --i)
        if (!A152610_adj[digits[i]][digits[i - 1]]) return false;
    return true;
}

seq_t a(idx_t n)
{
    static unsigned char *dig = NULL;
    static size_t dlen = 0, dcap = 0;
    static seq_t last = 0;

    A152610_init();
    if (n < 1) return 0;

    if (dcap == 0) {
        dcap = 1024;
        dig = (unsigned char *)malloc(dcap);
        if (!dig) return 0;
        dig[0] = 1;
        dlen = 1;
        last = (seq_t)1;
    }

    while ((idx_t)dlen < n + 1) {
        seq_t cand = last + (seq_t)1;
        int ld = dig[dlen - 1];
        while (!A152610_valid(cand, ld))
            cand += (seq_t)1;
        last = cand;

        unsigned char buf[256];
        int len = 0;
        seq_t tmp = cand;
        while (tmp > 0) {
            buf[len++] = (unsigned char)(tmp % 10);
            tmp /= 10;
        }
        if (dlen + (size_t)len > dcap) {
            while (dlen + (size_t)len > dcap) dcap <<= 1;
            dig = (unsigned char *)realloc(dig, dcap);
            if (!dig) return 0;
        }
        for (int i = len - 1; i >= 0; --i)
            dig[dlen++] = buf[i];
    }

    return (seq_t)(10 * (int)dig[n - 1] + (int)dig[n]);
}
