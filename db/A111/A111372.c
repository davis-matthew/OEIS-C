/*
 * A111372  Consider the sequence defined in A083952 as a string of the digits
 *          1 and 2. Then a(n) is the beginning position of the first
 *          occurrence of just n consecutive 1's at every other position.
 * https://oeis.org/A111372
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least p >= 0 such that, in the 1/2 string s = A083952
 *            (s(0)=1; S_k = Sum_{i=1..k-1} b(i)*b(k-i), s(k) = 1 if S_k odd
 *            else 2, b(k) = (s(k)-S_k)/2, b(0)=1), s(p), s(p+2), ..., s(p+2n)
 *            are all 1 and s(p-2) (if p>=2) and s(p+2n+2) are 2; found by
 *            search
 * Range:     u8 n <= 3, u16 n <= 9, u32 n <= 9, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint8_t *A111372_s = NULL;
static int64_t *A111372_b = NULL;
static size_t A111372_cap = 0;
static size_t A111372_len = 0;

static void A111372_ensure(size_t need) {
    if (need > A111372_cap) {
        size_t nc = A111372_cap ? A111372_cap : 1024;
        while (nc < need) nc <<= 1;
        A111372_s = (uint8_t *)realloc(A111372_s, nc * sizeof(uint8_t));
        A111372_b = (int64_t *)realloc(A111372_b, nc * sizeof(int64_t));
        A111372_cap = nc;
    }
    if (A111372_len == 0) {
        A111372_s[0] = 1;
        A111372_b[0] = 1;
        A111372_len = 1;
    }
    for (size_t i = A111372_len; i < need; ++i) {
        __int128 S = 0;
        for (size_t k = 1; k < i; ++k)
            S += (__int128)A111372_b[k] * (__int128)A111372_b[i - k];
        int ai = (S & 1) ? 1 : 2;
        A111372_s[i] = (uint8_t)ai;
        A111372_b[i] = (int64_t)(((__int128)ai - S) >> 1);
    }
    if (need > A111372_len) A111372_len = need;
}

seq_t a(idx_t n) {
    size_t run = (size_t)n + 1;
    for (size_t p = 0;; ++p) {
        A111372_ensure(p + 2 * run + 1);
        if (p >= 2 && A111372_s[p - 2] != 2) continue;
        if (A111372_s[p] != 1) continue;
        size_t k;
        for (k = 0; k < run; ++k) {
            if (A111372_s[p + 2 * k] != 1) break;
        }
        if (k < run) continue;
        if (A111372_s[p + 2 * run] != 2) continue;
        return (seq_t)p;
    }
}
