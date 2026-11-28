/*
 * A165450  Sequence gives prime numbers which occur in A033308 ahead of their
 *          natural place.
 * https://oeis.org/A165450
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, base, nonn
 * Formula:   a(n) = n-th prime p whose digits first occur in the
 *            concatenation 2357111317... (A033308) at a position earlier than
 *            p's own place; computed by direct search
 * Range:     u8 n <= 8, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static char *A165450_s = NULL;
static size_t A165450_len = 0, A165450_cap = 0;
static uint64_t A165450_p = 1;
static uint64_t *A165450_terms = NULL;
static size_t A165450_cnt = 0, A165450_tcap = 0;

static bool A165450_isprime(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    while (A165450_cnt < (size_t)n)
    {
        uint64_t p = A165450_p + 1;
        while (!A165450_isprime(p)) p++;
        A165450_p = p;

        char d[24];
        size_t dl = 0;
        uint64_t t = p;
        while (t > 0) { d[dl++] = (char)('0' + (int)(t % 10)); t /= 10; }
        for (size_t i = 0; i < dl / 2; i++)
        {
            char c = d[i]; d[i] = d[dl - 1 - i]; d[dl - 1 - i] = c;
        }

        size_t start = A165450_len;
        if (A165450_len + dl > A165450_cap)
        {
            size_t nc = A165450_cap ? A165450_cap * 2 : 4096;
            while (nc < A165450_len + dl) nc *= 2;
            A165450_s = (char *)realloc(A165450_s, nc);
            A165450_cap = nc;
        }
        memcpy(A165450_s + A165450_len, d, dl);
        A165450_len += dl;

        bool found = false;
        for (size_t i = 0; i < start && i + dl <= A165450_len; i++)
        {
            if (A165450_s[i] == d[0] && memcmp(A165450_s + i, d, dl) == 0)
            {
                found = true;
                break;
            }
        }
        if (found)
        {
            if (A165450_cnt == A165450_tcap)
            {
                A165450_tcap = A165450_tcap ? A165450_tcap * 2 : 64;
                A165450_terms = (uint64_t *)realloc(A165450_terms, A165450_tcap * sizeof(uint64_t));
            }
            A165450_terms[A165450_cnt++] = p;
        }
    }
    return (seq_t)A165450_terms[n - 1];
}
