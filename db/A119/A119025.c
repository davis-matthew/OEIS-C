/*
 * A119025  Numbers m such that A118605(m) = 1.
 * https://oeis.org/A119025
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 2 such that A118605(m) = 1, where A118605(0)=0,
 *            A118605(1)=1 and A118605(m)=1 iff binary(m) is a substring of
 *            the concatenation of all earlier terms; computed by direct
 *            simulation
 * Range:     u8 n <= 59, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

static char *A119025_str = NULL;
static size_t A119025_len = 0, A119025_cap = 0;
static idx_t *A119025_terms = NULL;
static size_t A119025_nt = 0, A119025_tcap = 0;
static idx_t A119025_m = 2;

static void A119025_push_char(char c)
{
    if (A119025_len + 1 >= A119025_cap) {
        size_t cap = A119025_cap ? A119025_cap * 2 : 256;
        A119025_str = (char *)realloc(A119025_str, cap);
        A119025_cap = cap;
    }
    A119025_str[A119025_len++] = c;
}

static void A119025_push_term(idx_t m)
{
    if (A119025_nt >= A119025_tcap) {
        size_t cap = A119025_tcap ? A119025_tcap * 2 : 64;
        A119025_terms = (idx_t *)realloc(A119025_terms, cap * sizeof(idx_t));
        A119025_tcap = cap;
    }
    A119025_terms[A119025_nt++] = m;
}

seq_t a(idx_t n)
{
    if (A119025_len == 0) {
        A119025_push_char('0');
        A119025_push_char('1');
        A119025_m = 2;
    }
    while (A119025_nt < (size_t)n) {
        char pat[70];
        int pl = 0;
        idx_t t = A119025_m;
        while (t) {
            pat[pl++] = (t & 1) ? '1' : '0';
            t >>= 1;
        }
        for (int i = 0; i < pl / 2; ++i) {
            char c = pat[i];
            pat[i] = pat[pl - 1 - i];
            pat[pl - 1 - i] = c;
        }
        bool found = false;
        if ((size_t)pl <= A119025_len) {
            size_t lim = A119025_len - (size_t)pl;
            for (size_t s = 0; s <= lim && !found; ++s) {
                if (A119025_str[s] == pat[0] &&
                    memcmp(A119025_str + s, pat, (size_t)pl) == 0)
                    found = true;
            }
        }
        A119025_push_char(found ? '1' : '0');
        if (found) A119025_push_term(A119025_m);
        A119025_m++;
    }
    return (seq_t)A119025_terms[(size_t)n - 1];
}
