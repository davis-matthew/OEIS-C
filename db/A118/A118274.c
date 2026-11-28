/*
 * A118274  Concatenate the terms of sequence A118275 written in binary. Each
 *          binary digit of the concatenated string is a separate term of
 *          sequence A118274.
 * https://oeis.org/A118274
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, base
 * Formula:   a(n) = n-th binary digit (0-indexed) of the concatenation of the
 *            binary expansions of A118275(0), A118275(1), ...; A118275(0)=1
 *            and A118275(k) is the number of (overlapping) occurrences of
 *            binary(A118275(k-1)) in the concatenated binary string of
 *            A118275(0..k-1). Computed by direct simulation
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>

static char *g_bits = NULL;
static size_t g_len = 0, g_cap = 0;
static unsigned long long g_last = 0;
static size_t g_terms = 0;

static void g_append_value(unsigned long long v)
{
    char tmp[72];
    size_t k = 0;
    if (v == 0) {
        tmp[k++] = '0';
    } else {
        while (v) { tmp[k++] = (v & 1) ? '1' : '0'; v >>= 1; }
    }
    if (g_len + k > g_cap) {
        size_t nc = g_cap ? g_cap : 1024;
        while (nc < g_len + k) nc <<= 1;
        g_bits = (char *)realloc(g_bits, nc);
        g_cap = nc;
    }
    for (size_t i = 0; i < k; ++i)
        g_bits[g_len + i] = tmp[k - 1 - i];
    g_len += k;
}

static unsigned long long g_count(unsigned long long v)
{
    char pat[72];
    size_t pl = 0;
    if (v == 0) {
        pat[pl++] = '0';
    } else {
        char t[72];
        size_t k = 0;
        while (v) { t[k++] = (v & 1) ? '1' : '0'; v >>= 1; }
        for (size_t i = 0; i < k; ++i) pat[i] = t[k - 1 - i];
        pl = k;
    }
    unsigned long long c = 0;
    if (g_len < pl) return 0;
    for (size_t i = 0; i + pl <= g_len; ++i) {
        size_t j = 0;
        while (j < pl && g_bits[i + j] == pat[j]) ++j;
        if (j == pl) ++c;
    }
    return c;
}

seq_t a(idx_t n)
{
    size_t idx = (size_t)n;
    while (g_len <= idx) {
        if (g_terms == 0) {
            g_last = 1;
        } else {
            g_last = g_count(g_last);
        }
        g_append_value(g_last);
        ++g_terms;
    }
    return (seq_t)(g_bits[idx] == '1' ? 1 : 0);
}
