/*
 * A022466  Number of 1's in n-th term of A007651.
 * https://oeis.org/A022466
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of 1's in A007651(n), computed via look-and-say
 *            evolution with memoized splitting into independently evolving
 *            chunks (Conway-style elements). Method B term n is the reverse
 *            of method A term n (run lengths <= 3), so 1-counts agree; a
 *            boundary L|R is split when last digit of L (invari...
 * Range:     u8 n <= 21, u16 n <= 42, u32 n <= 84, u64 n <= 168,
 *            u128 n <= 335, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

typedef struct {
    unsigned char *s;
    size_t len;
    int *pieces;
    int npieces;          /* -1: not computed */
    seq_t *val;
    unsigned char *done;
    size_t mcap;
} A022466_chunk;

static A022466_chunk *A022466_ch = NULL;
static int A022466_nch = 0, A022466_chcap = 0;
static int *A022466_ht = NULL;
static size_t A022466_htcap = 0;

static uint64_t A022466_hash(const unsigned char *s, size_t len) {
    uint64_t h = 1469598103934665603ULL;
    for (size_t i = 0; i < len; i++) { h ^= s[i]; h *= 1099511628211ULL; }
    h ^= (uint64_t)len * 0x9E3779B97F4A7C15ULL;
    return h;
}

static void A022466_rehash(size_t ncap) {
    int *nh = (int *)malloc(ncap * sizeof(int));
    for (size_t i = 0; i < ncap; i++) nh[i] = -1;
    for (int id = 0; id < A022466_nch; id++) {
        size_t p = (size_t)(A022466_hash(A022466_ch[id].s, A022466_ch[id].len) & (ncap - 1));
        while (nh[p] >= 0) p = (p + 1) & (ncap - 1);
        nh[p] = id;
    }
    free(A022466_ht);
    A022466_ht = nh;
    A022466_htcap = ncap;
}

static int A022466_intern(const unsigned char *s, size_t len) {
    if (A022466_htcap == 0) A022466_rehash(1024);
    size_t p = (size_t)(A022466_hash(s, len) & (A022466_htcap - 1));
    while (A022466_ht[p] >= 0) {
        A022466_chunk *c = &A022466_ch[A022466_ht[p]];
        if (c->len == len && memcmp(c->s, s, len) == 0) return A022466_ht[p];
        p = (p + 1) & (A022466_htcap - 1);
    }
    if (A022466_nch >= A022466_chcap) {
        A022466_chcap = A022466_chcap * 2 + 64;
        A022466_ch = (A022466_chunk *)realloc(A022466_ch, (size_t)A022466_chcap * sizeof(A022466_chunk));
    }
    int id = A022466_nch++;
    A022466_chunk *c = &A022466_ch[id];
    c->s = (unsigned char *)malloc(len + 1);
    memcpy(c->s, s, len);
    c->len = len;
    c->pieces = NULL;
    c->npieces = -1;
    c->val = NULL;
    c->done = NULL;
    c->mcap = 0;
    A022466_ht[p] = id;
    if ((size_t)A022466_nch * 2 > A022466_htcap) A022466_rehash(A022466_htcap * 2);
    return id;
}

/* look-and-say (count then digit); out must hold 2*len + some slack */
static size_t A022466_las(const unsigned char *in, size_t len, unsigned char *out) {
    size_t o = 0, j = 0;
    while (j < len) {
        unsigned char d = in[j];
        size_t run = 1;
        while (j + run < len && in[j + run] == d) run++;
        unsigned char tmp[24];
        int tl = 0;
        size_t c = run;
        while (c > 0) { tmp[tl++] = (unsigned char)(c % 10); c /= 10; }
        for (int k = tl - 1; k >= 0; k--) out[o++] = tmp[k];
        out[o++] = d;
        j += run;
    }
    return o;
}

#define A022466_CAP 24
#define A022466_LIMIT 4000
#define A022466_SHT 8192

static unsigned char A022466_st[A022466_LIMIT][A022466_CAP + 1];
static int A022466_sht[A022466_SHT];

/* Is it safe to split L|R forever, where d = last digit of L? */
static int A022466_safe(unsigned char d, const unsigned char *R, size_t rlen) {
    unsigned char q[A022466_CAP], tmp[4 * A022466_CAP + 16];
    size_t qlen = rlen < A022466_CAP ? rlen : A022466_CAP;
    int complete = rlen <= A022466_CAP;
    memcpy(q, R, qlen);
    for (int i = 0; i < A022466_SHT; i++) A022466_sht[i] = -1;
    for (int step = 0; step < A022466_LIMIT; step++) {
        if (qlen == 0) return 0;
        if (q[0] == d) return 0;
        unsigned char *st = A022466_st[step];
        memset(st, 0, A022466_CAP + 1);
        st[0] = (unsigned char)(qlen + (complete ? 100 : 0));
        memcpy(st + 1, q, qlen);
        uint64_t h = A022466_hash(st, A022466_CAP + 1);
        size_t p = (size_t)(h & (A022466_SHT - 1));
        while (A022466_sht[p] >= 0) {
            if (memcmp(A022466_st[A022466_sht[p]], st, A022466_CAP + 1) == 0) return 1;
            p = (p + 1) & (A022466_SHT - 1);
        }
        A022466_sht[p] = step;
        if (!complete) {
            size_t i = qlen;
            while (i > 0 && q[i - 1] == q[qlen - 1]) i--;
            qlen = i;
            if (qlen == 0) return 0;
        }
        size_t tl = A022466_las(q, qlen, tmp);
        if (tl > A022466_CAP) { tl = A022466_CAP; complete = 0; }
        memcpy(q, tmp, tl);
        qlen = tl;
    }
    return 0;
}

static void A022466_compute_pieces(int c) {
    size_t len = A022466_ch[c].len;
    unsigned char *src = (unsigned char *)malloc(len + 1);
    memcpy(src, A022466_ch[c].s, len);
    unsigned char *t = (unsigned char *)malloc(2 * len + 64);
    size_t tl = A022466_las(src, len, t);
    free(src);
    int *pcs = (int *)malloc((tl + 1) * sizeof(int));
    int np = 0;
    size_t start = 0;
    for (size_t pos = 1; pos < tl; pos++) {
        if (t[pos] != t[pos - 1] && A022466_safe(t[pos - 1], t + pos, tl - pos)) {
            pcs[np++] = A022466_intern(t + start, pos - start);
            start = pos;
        }
    }
    pcs[np++] = A022466_intern(t + start, tl - start);
    free(t);
    A022466_ch[c].pieces = pcs;
    A022466_ch[c].npieces = np;
}

static void A022466_ensure(int c, size_t T) {
    A022466_chunk *ch = &A022466_ch[c];
    if (ch->mcap > T) return;
    size_t nc = ch->mcap * 2;
    if (nc < T + 1) nc = T + 1;
    if (nc < 16) nc = 16;
    seq_t *nv = mem_new(seq_t, nc);
    for (size_t i = 0; i < ch->mcap; i++) nv[i] = ch->val[i];
    if (ch->val) mem_free(ch->val);
    unsigned char *nd = (unsigned char *)calloc(nc, 1);
    if (ch->done) { memcpy(nd, ch->done, ch->mcap); free(ch->done); }
    ch->val = nv;
    ch->done = nd;
    ch->mcap = nc;
}

static seq_t A022466_f(int c, size_t T) {
    if (T == 0) {
        seq_t cnt = 0;
        for (size_t i = 0; i < A022466_ch[c].len; i++)
            if (A022466_ch[c].s[i] == 1) cnt++;
        return cnt;
    }
    A022466_ensure(c, T);
    if (A022466_ch[c].done[T]) return A022466_ch[c].val[T];
    if (A022466_ch[c].npieces < 0) A022466_compute_pieces(c);
    seq_t sum = 0;
    int np = A022466_ch[c].npieces;
    for (int i = 0; i < np; i++) {
        int pc = A022466_ch[c].pieces[i];
        sum += A022466_f(pc, T - 1);
    }
    A022466_ensure(c, T);
    A022466_ch[c].val[T] = sum;
    A022466_ch[c].done[T] = 1;
    return sum;
}

seq_t a(idx_t n) {
    unsigned char one = 1;
    int c = A022466_intern(&one, 1);
    return A022466_f(c, (size_t)(n - 1));
}
