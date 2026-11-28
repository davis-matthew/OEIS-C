/*
 * A119026  Partial sums of A118605.
 * https://oeis.org/A119026
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A118605(k), where A118605(0)=0, A118605(1)=1
 *            and, for k>1, A118605(k)=1 if k in binary occurs in the
 *            concatenation of earlier terms, else 0 (computed with a suffix
 *            automaton)
 * Range:     u8 n <= 79, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 79 (2026-11-21)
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
} A119026_sa_state_t;

static A119026_sa_state_t *A119026_sa = NULL;
static size_t A119026_sa_cap = 0;
static size_t A119026_sa_size = 0;
static int A119026_sa_last = 0;

static void A119026_sa_ensure(size_t new_cap)
{
    if (new_cap <= A119026_sa_cap) return;
    size_t cap = A119026_sa_cap ? A119026_sa_cap : 4;
    while (cap < new_cap) cap <<= 1;
    A119026_sa = (A119026_sa_state_t *)realloc(A119026_sa, cap * sizeof(A119026_sa_state_t));
    A119026_sa_cap = cap;
}

static void A119026_sa_init(void)
{
    A119026_sa_ensure(2);
    A119026_sa[0].len = 0;
    A119026_sa[0].link = -1;
    A119026_sa[0].next[0] = -1;
    A119026_sa[0].next[1] = -1;
    A119026_sa_size = 1;
    A119026_sa_last = 0;
}

static void A119026_sa_extend(int c)
{
    A119026_sa_ensure(A119026_sa_size + 2);
    A119026_sa_state_t *sa = A119026_sa;
    int cur = (int)A119026_sa_size++;
    sa[cur].len = sa[A119026_sa_last].len + 1;
    sa[cur].next[0] = sa[cur].next[1] = -1;
    int p = A119026_sa_last;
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
            int clone = (int)A119026_sa_size++;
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
    A119026_sa_last = cur;
}

static bool A119026_pat_exists(const char *pat, size_t len)
{
    int cur = 0;
    for (size_t i = 0; i < len; ++i) {
        int bit = (pat[i] == '1') ? 1 : 0;
        cur = A119026_sa[cur].next[bit];
        if (cur == -1) return false;
    }
    return true;
}

/* bits of A118605 terms (0/1) and prefix sums */
static seq_t *A119026_ps = NULL;
static size_t A119026_cap = 0;
static size_t A119026_len = 0;

static void A119026_ensure(size_t new_cap)
{
    if (new_cap <= A119026_cap) return;
    size_t cap = A119026_cap ? A119026_cap : 4;
    while (cap < new_cap) cap <<= 1;
    A119026_ps = mem_resize(seq_t, A119026_ps, cap);
    A119026_cap = cap;
}

static void A119026_bin_str(idx_t n, char *buf)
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

static void A119026_compute_upto(idx_t n)
{
    if (A119026_len == 0) {
        A119026_ensure(2);
        A119026_ps[0] = (seq_t)0;
        A119026_ps[1] = (seq_t)1;
        A119026_len = 2;
        A119026_sa_init();
        A119026_sa_extend(0);
        A119026_sa_extend(1);
    }
    if ((idx_t)A119026_len > n) return;
    A119026_ensure((size_t)n + 1);
    for (idx_t i = (idx_t)A119026_len; i <= n; ++i) {
        char pat[72];
        A119026_bin_str(i, pat);
        size_t plen = strlen(pat);
        bool exists = A119026_pat_exists(pat, plen);
        A119026_ps[i] = A119026_ps[i - 1] + (seq_t)(exists ? 1 : 0);
        A119026_sa_extend(exists ? 1 : 0);
    }
    A119026_len = (size_t)n + 1;
}

seq_t a(idx_t n)
{
    A119026_compute_upto(n);
    return A119026_ps[(size_t)n];
}
