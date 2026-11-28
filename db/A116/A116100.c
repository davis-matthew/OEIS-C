/*
 * A116100  Partial sums of A004977.
 * https://oeis.org/A116100
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, base
 * Formula:   a(n) = Sum_{k=1..n} A004977(k), where A004977(k) is the digit
 *            sum of the k-th term of the look-and-say sequence A005150
 *            (computed with Conway atom decay counts)
 * Range:     u8 n <= 12, u16 n <= 32, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *la_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *la_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static int la_las(const char *s, int len, char *out, int drop) {
    int o = 0, j = 0;
    while (j < len) {
        int c = 1;
        while (j + c < len && s[j + c] == s[j]) c++;
        if (drop && j + c == len) break;
        out[o++] = (char)('0' + c);
        out[o++] = s[j];
        j += c;
    }
    return o;
}

#define LA_MAXA 2048
#define LA_SCAP 256
#define LA_SK 40

static int la_natoms = 0;
static char *la_astr[LA_MAXA];
static int la_alen[LA_MAXA];
static int la_ads[LA_MAXA];
static int la_nch[LA_MAXA];
static int *la_chl[LA_MAXA];

static int la_can_split(char d, const char *r, int rlen) {
    char b1[2 * LA_SCAP + 8], b2[2 * LA_SCAP + 8];
    char *cur = b1, *nx = b2, *t;
    int len = rlen < LA_SCAP ? rlen : LA_SCAP;
    int trunc = rlen > LA_SCAP;
    int k, nl;
    memcpy(cur, r, (size_t)len);
    for (k = 0; k <= LA_SK; k++) {
        if (len == 0) return 1;
        if (cur[0] == d) return 0;
        if (k == LA_SK) break;
        nl = la_las(cur, len, nx, trunc);
        if (nl > LA_SCAP) { nl = LA_SCAP; trunc = 1; }
        t = cur; cur = nx; nx = t;
        len = nl;
    }
    return 1;
}

static int la_find_or_add(const char *s, int len) {
    int i, j, ds = 0;
    for (i = 0; i < la_natoms; i++)
        if (la_alen[i] == len && memcmp(la_astr[i], s, (size_t)len) == 0) return i;
    la_astr[la_natoms] = (char *)malloc((size_t)len + 1);
    memcpy(la_astr[la_natoms], s, (size_t)len);
    la_alen[la_natoms] = len;
    for (j = 0; j < len; j++) ds += s[j] - '0';
    la_ads[la_natoms] = ds;
    la_nch[la_natoms] = -1;
    return la_natoms++;
}

static void la_build_atoms(void) {
    int idx, i;
    la_find_or_add("1", 1);
    for (idx = 0; idx < la_natoms; idx++) {
        int len = la_alen[idx];
        char *nx = (char *)malloc((size_t)(2 * len + 2));
        int nl = la_las(la_astr[idx], len, nx, 0);
        int *tmp = (int *)malloc(sizeof(int) * (size_t)(nl + 1));
        int cnt = 0, start = 0;
        for (i = 1; i <= nl; i++) {
            if (i == nl || (nx[i] != nx[i - 1] && la_can_split(nx[i - 1], nx + i, nl - i))) {
                tmp[cnt++] = la_find_or_add(nx + start, i - start);
                start = i;
            }
        }
        la_nch[idx] = cnt;
        la_chl[idx] = tmp;
        free(nx);
    }
}

static seq_t *la_cntv = NULL, *la_tmpv = NULL, *la_res = NULL;
static idx_t la_done = 0, la_rescap = 0;

static seq_t la_eval_sum(void) {
    seq_t s = 0;
    int i;
    for (i = 0; i < la_natoms; i++)
        if (la_cntv[i] != 0) s += la_cntv[i] * (seq_t)la_ads[i];
    return s;
}

static seq_t A004977_a(idx_t n) {
    int i, j;
    if (n < 1) return 0;
    if (la_natoms == 0) {
        la_build_atoms();
        la_cntv = la_alloc_zero((idx_t)la_natoms);
        la_tmpv = la_alloc_zero((idx_t)la_natoms);
        la_cntv[0] = 1;
        la_rescap = 64;
        la_res = la_alloc_zero(la_rescap + 1);
        la_res[1] = la_eval_sum();
        la_done = 1;
    }
    if (n > la_rescap) {
        idx_t nc = la_rescap;
        while (nc < n) nc *= 2;
        la_res = la_grow_zero(la_res, la_rescap + 1, nc + 1);
        la_rescap = nc;
    }
    while (la_done < n) {
        seq_t *t;
        for (j = 0; j < la_natoms; j++) la_tmpv[j] = 0;
        for (i = 0; i < la_natoms; i++) {
            if (la_cntv[i] == 0) continue;
            for (j = 0; j < la_nch[i]; j++) la_tmpv[la_chl[i][j]] += la_cntv[i];
        }
        t = la_cntv; la_cntv = la_tmpv; la_tmpv = t;
        la_done++;
        la_res[la_done] = la_eval_sum();
    }
    return la_res[n];
}

static seq_t *ps_arr = NULL;
static idx_t ps_cap = 0, ps_done = 0;

seq_t a(idx_t n) {
    if (n < 1) return 0;
    if (ps_arr == NULL) {
        ps_cap = 64;
        ps_arr = la_alloc_zero(ps_cap + 1);
        ps_done = 0;
    }
    if (n > ps_cap) {
        idx_t nc = ps_cap;
        while (nc < n) nc *= 2;
        ps_arr = la_grow_zero(ps_arr, ps_cap + 1, nc + 1);
        ps_cap = nc;
    }
    while (ps_done < n) {
        idx_t k = ps_done + 1;
        seq_t prev = (ps_done == 0) ? (seq_t)0 : ps_arr[ps_done];
        ps_arr[k] = prev + A004977_a(k);
        ps_done = k;
    }
    return ps_arr[n];
}
