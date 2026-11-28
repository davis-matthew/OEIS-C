/*
 * A119027  Value of the concatenation of the first n+1 terms of A118605, seen
 *          as a binary number.
 * https://oeis.org/A119027
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = 2*a(n-1) + A118605(n), a(0) = 0
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

typedef struct {
    int link;
    int next[2];
    int len;
} A119027_sa_state_t;

static A119027_sa_state_t *A119027_sa = NULL;
static size_t A119027_sa_cap = 0;
static size_t A119027_sa_size = 0;
static int A119027_sa_last = 0;

static void A119027_sa_ensure(size_t new_cap)
{
    if (new_cap <= A119027_sa_cap) return;
    size_t cap = A119027_sa_cap ? A119027_sa_cap : 4;
    while (cap < new_cap) cap <<= 1;
    A119027_sa = (A119027_sa_state_t *)realloc(A119027_sa, cap * sizeof(A119027_sa_state_t));
    A119027_sa_cap = cap;
}

static void A119027_sa_init(void)
{
    A119027_sa_ensure(2);
    A119027_sa[0].len = 0;
    A119027_sa[0].link = -1;
    A119027_sa[0].next[0] = -1;
    A119027_sa[0].next[1] = -1;
    A119027_sa_size = 1;
    A119027_sa_last = 0;
}

static void A119027_sa_extend(int c)
{
    A119027_sa_ensure(A119027_sa_size + 2);
    A119027_sa_state_t *sa = A119027_sa;
    int cur = (int)A119027_sa_size++;
    sa[cur].len = sa[A119027_sa_last].len + 1;
    sa[cur].next[0] = sa[cur].next[1] = -1;
    int p = A119027_sa_last;
    while (p != -1 && sa[p].next[c] == -1) {
        sa[p].next[c] = cur;
        p = sa[p].link;
    }
    if (p == -1) {
        sa[cur].link = 0;
    } else {
        int q = sa[p].next[c];
        if (sa[p].len + 1 == sa[q].len) {
            sa[cur].link = q;
        } else {
            int clone = (int)A119027_sa_size++;
            sa[clone].len = sa[p].len + 1;
            sa[clone].next[0] = sa[q].next[0];
            sa[clone].next[1] = sa[q].next[1];
            sa[clone].link = sa[q].link;
            while (p != -1 && sa[p].next[c] == q) {
                sa[p].next[c] = clone;
                p = sa[p].link;
            }
            sa[q].link = sa[cur].link = clone;
        }
    }
    A119027_sa_last = cur;
}

static bool A119027_pat_exists(const char *pat, size_t len)
{
    int cur = 0;
    for (size_t i = 0; i < len; ++i) {
        int bit = (pat[i] == '1') ? 1 : 0;
        cur = A119027_sa[cur].next[bit];
        if (cur == -1) return false;
    }
    return true;
}

static void A119027_bin_str(idx_t n, char *buf)
{
    if (n == 0) {
        buf[0] = '0';
        buf[1] = '\0';
        return;
    }
    int pos = 0;
    idx_t tmp = n;
    while (tmp) {
        buf[pos++] = (tmp & 1) ? '1' : '0';
        tmp >>= 1;
    }
    for (int i = 0; i < pos / 2; ++i) {
        char t = buf[i];
        buf[i] = buf[pos - 1 - i];
        buf[pos - 1 - i] = t;
    }
    buf[pos] = '\0';
}

static seq_t *A119027_val = NULL;
static size_t A119027_val_cap = 0;
static size_t A119027_val_len = 0;

static void A119027_val_ensure(size_t new_cap)
{
    if (new_cap <= A119027_val_cap) return;
    size_t cap = A119027_val_cap ? A119027_val_cap : 4;
    while (cap < new_cap) cap <<= 1;
    A119027_val = mem_resize(seq_t, A119027_val, cap);
    A119027_val_cap = cap;
}

seq_t a(idx_t n)
{
    if (A119027_val_len == 0) {
        A119027_val_ensure(2);
        A119027_val[0] = (seq_t)0;
        A119027_val[1] = (seq_t)1;
        A119027_val_len = 2;
        A119027_sa_init();
        A119027_sa_extend(0);
        A119027_sa_extend(1);
    }
    if ((idx_t)A119027_val_len > n) return A119027_val[(size_t)n];

    A119027_val_ensure((size_t)n + 1);
    for (idx_t i = (idx_t)A119027_val_len; i <= n; ++i) {
        char pat[72];
        A119027_bin_str(i, pat);
        bool ex = A119027_pat_exists(pat, strlen(pat));
        A119027_sa_extend(ex ? 1 : 0);
        A119027_val[(size_t)i] = A119027_val[(size_t)(i - 1)] * 2 + (seq_t)(ex ? 1 : 0);
    }
    A119027_val_len = (size_t)n + 1;
    return A119027_val[(size_t)n];
}
