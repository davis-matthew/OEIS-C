/*
 * A119024  Numbers m such that A118605(m) = 0.
 * https://oeis.org/A119024
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 0 with A118605(m) = 0 (m=0 and m=1 are included
 *            as the listed terms show); computed by incremental simulation of
 *            A118605 using a suffix automaton
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    int link;
    int next[2];
    int len;
} A119024_state;

static A119024_state *A119024_sa = NULL;
static size_t A119024_sa_cap = 0;
static size_t A119024_sa_size = 0;
static int A119024_last = 0;

static idx_t *A119024_zeros = NULL;
static size_t A119024_zcap = 0;
static size_t A119024_zcnt = 0;
static idx_t A119024_next_m = 0;
static bool A119024_ready = false;

static void A119024_ensure(size_t need)
{
    if (need <= A119024_sa_cap) return;
    size_t cap = A119024_sa_cap ? A119024_sa_cap : 8;
    while (cap < need) cap <<= 1;
    A119024_sa = (A119024_state *)realloc(A119024_sa, cap * sizeof(A119024_state));
    A119024_sa_cap = cap;
}

static void A119024_extend(int c)
{
    A119024_ensure(A119024_sa_size + 2);
    int cur = (int)A119024_sa_size++;
    A119024_sa[cur].len = A119024_sa[A119024_last].len + 1;
    A119024_sa[cur].next[0] = A119024_sa[cur].next[1] = -1;
    int p = A119024_last;
    while (p != -1 && A119024_sa[p].next[c] == -1) {
        A119024_sa[p].next[c] = cur;
        p = A119024_sa[p].link;
    }
    if (p == -1) {
        A119024_sa[cur].link = 0;
    } else {
        int q = A119024_sa[p].next[c];
        if (A119024_sa[p].len + 1 == A119024_sa[q].len) {
            A119024_sa[cur].link = q;
        } else {
            int clone = (int)A119024_sa_size++;
            A119024_sa[clone].len = A119024_sa[p].len + 1;
            A119024_sa[clone].next[0] = A119024_sa[q].next[0];
            A119024_sa[clone].next[1] = A119024_sa[q].next[1];
            A119024_sa[clone].link = A119024_sa[q].link;
            while (p != -1 && A119024_sa[p].next[c] == q) {
                A119024_sa[p].next[c] = clone;
                p = A119024_sa[p].link;
            }
            A119024_sa[q].link = A119024_sa[cur].link = clone;
        }
    }
    A119024_last = cur;
}

static void A119024_push(idx_t m)
{
    if (A119024_zcnt >= A119024_zcap) {
        size_t cap = A119024_zcap ? A119024_zcap * 2 : 64;
        A119024_zeros = (idx_t *)realloc(A119024_zeros, cap * sizeof(idx_t));
        A119024_zcap = cap;
    }
    A119024_zeros[A119024_zcnt++] = m;
}

static bool A119024_exists(idx_t m)
{
    char buf[70];
    int pos = 0;
    while (m) { buf[pos++] = (char)('0' + (int)(m & 1)); m >>= 1; }
    int cur = 0;
    for (int i = pos - 1; i >= 0; --i) {
        cur = A119024_sa[cur].next[buf[i] - '0'];
        if (cur == -1) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    if (!A119024_ready) {
        A119024_ready = true;
        A119024_ensure(4);
        A119024_sa[0].len = 0;
        A119024_sa[0].link = -1;
        A119024_sa[0].next[0] = A119024_sa[0].next[1] = -1;
        A119024_sa_size = 1;
        A119024_last = 0;
        A119024_extend(0);   /* A118605(0) = 0 */
        A119024_extend(1);   /* A118605(1) = 1 */
        A119024_push(0);
        A119024_push(1);     /* listed as a term */
        A119024_next_m = 2;
    }
    while (A119024_zcnt < (size_t)n) {
        idx_t m = A119024_next_m++;
        bool ex = A119024_exists(m);
        if (!ex) A119024_push(m);
        A119024_extend(ex ? 1 : 0);
    }
    return (seq_t)A119024_zeros[n - 1];
}
