/*
 * A022468  Number of 3's in n-th term of A007651.
 * https://oeis.org/A022468
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of 3's in the n-th look-and-say term (1, 11, 21,
 *            1211, ...). Computed by splitting each term into independent
 *            audioactive "atoms" (cuts X|Y where the last digit of X never
 *            equals the first digit of any L^t(Y)), then iterating atom
 *            counts
 * Range:     u8 n <= 25, u16 n <= 46, u32 n <= 88, u64 n <= 172,
 *            u128 n <= 339, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define LS_P 160
#define LS_T 32
#define LS_MAXN 4096

typedef struct {
    unsigned char *s;
    int len;
    int *kids;
    int nk;
    int three;
} ls_node;

static ls_node ls_nodes[LS_MAXN];
static int ls_nn = 0;
static int ls_built = 0;

/* returns 1 if cutting between s[i-1] and s[i] is safe for (heuristically) all future steps */
static int ls_safe_cut(const unsigned char *s, int m, int i) {
    unsigned char cur[LS_P + 4];
    unsigned char nxt[2 * LS_P + 16];
    unsigned char x = s[i - 1];
    int ylen = m - i;
    int len = ylen < LS_P ? ylen : LS_P;
    int complete = (ylen <= LS_P);
    int t, j, k;
    for (k = 0; k < len; k++) cur[k] = s[i + k];
    for (t = 0; t <= LS_T; t++) {
        if (len == 0) return 0;
        if (cur[0] == x) return 0;
        if (t == LS_T) break;
        int nl = 0;
        int newcomplete = complete;
        j = 0;
        while (j < len) {
            int r = 1;
            while (j + r < len && cur[j + r] == cur[j]) r++;
            if (j + r == len && !complete) { newcomplete = 0; break; }
            if (r > 9) return 0;
            nxt[nl++] = (unsigned char)r;
            nxt[nl++] = cur[j];
            j += r;
            if (nl >= LS_P) { newcomplete = 0; break; }
        }
        if (nl > LS_P) { nl = LS_P; newcomplete = 0; }
        for (k = 0; k < nl; k++) cur[k] = nxt[k];
        len = nl;
        complete = newcomplete;
    }
    return 1;
}

static int ls_find_or_add(const unsigned char *s, int len) {
    int i;
    for (i = 0; i < ls_nn; i++) {
        if (ls_nodes[i].len == len && memcmp(ls_nodes[i].s, s, (size_t)len) == 0) return i;
    }
    if (ls_nn >= LS_MAXN) return 0;
    ls_nodes[ls_nn].s = (unsigned char *)malloc((size_t)len + 1);
    memcpy(ls_nodes[ls_nn].s, s, (size_t)len);
    ls_nodes[ls_nn].len = len;
    ls_nodes[ls_nn].kids = NULL;
    ls_nodes[ls_nn].nk = 0;
    int c = 0;
    for (i = 0; i < len; i++) if (s[i] == 3) c++;
    ls_nodes[ls_nn].three = c;
    return ls_nn++;
}

static void ls_build(void) {
    unsigned char one = 1;
    int idx;
    ls_nn = 0;
    ls_find_or_add(&one, 1);
    for (idx = 0; idx < ls_nn; idx++) {
        int wl = ls_nodes[idx].len;
        const unsigned char *w = ls_nodes[idx].s;
        unsigned char *l = (unsigned char *)malloc((size_t)wl * 2 + 4);
        int ll = 0, j = 0;
        while (j < wl) {
            int r = 1;
            while (j + r < wl && w[j + r] == w[j]) r++;
            l[ll++] = (unsigned char)r;
            l[ll++] = w[j];
            j += r;
        }
        int *tmp = (int *)malloc(sizeof(int) * (size_t)(ll + 1));
        int nk = 0, start = 0, i;
        for (i = 1; i <= ll; i++) {
            if (i == ll || ls_safe_cut(l, ll, i)) {
                tmp[nk++] = ls_find_or_add(l + start, i - start);
                start = i;
            }
        }
        ls_nodes[idx].kids = tmp;
        ls_nodes[idx].nk = nk;
        free(l);
    }
    ls_built = 1;
}

seq_t a(idx_t n) {
    if (!ls_built) ls_build();
    int M = ls_nn;
    seq_t *c = mem_new(seq_t, (size_t)M);
    seq_t *nx = mem_new(seq_t, (size_t)M);
    int i, k;
    for (i = 0; i < M; i++) { c[i] = 0; nx[i] = 0; }
    c[0] = 1;
    for (idx_t step = 1; step < n; step++) {
        for (i = 0; i < M; i++) nx[i] = 0;
        for (i = 0; i < M; i++) {
            if (c[i] != 0) {
                for (k = 0; k < ls_nodes[i].nk; k++) nx[ls_nodes[i].kids[k]] += c[i];
            }
        }
        seq_t *tmp = c; c = nx; nx = tmp;
    }
    seq_t res = 0;
    for (i = 0; i < M; i++) {
        if (ls_nodes[i].three != 0) res += c[i] * (seq_t)ls_nodes[i].three;
    }
    mem_free(c);
    mem_free(nx);
    return res;
}
