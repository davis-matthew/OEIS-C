/*
 * A131070  Number of pairs of integers (a, b) such that n=a+b and
 *          n=Sum_digits(a)^Sum_digits(b), n belonging to A131069.
 * https://oeis.org/A131070
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  hard, nonn
 * Formula:   a(n) = number of pairs (a,b), a+b=m, m = S(a)^S(b), where m is
 *            the (n+1)-th term of A131069 (m>=1 with at least one such pair);
 *            computed by enumerating m = x^y with x=S(a)<=171 and a digit-DP
 *            with carries
 * Range:     u8 n <= 16, u16 n <= 16, u32 n <= 16, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

typedef unsigned long long ull;

typedef struct { ull n; int x; int y; } cand_t;

static int cand_cmp(const void *p, const void *q) {
    const cand_t *a = (const cand_t *)p, *b = (const cand_t *)q;
    if (a->n < b->n) return -1;
    if (a->n > b->n) return 1;
    return a->x - b->x;
}

static int dsum(ull v) { int s = 0; while (v) { s += (int)(v % 10); v /= 10; } return s; }

/* number of a in [0,n] with S(a)=x and S(n-a)=y, where c carries = (x+y-S(n))/9 */
static ull count_pairs(ull n, int x, int y) {
    int dg[24], nd = 0, i, sn;
    ull t = n;
    while (t) { dg[nd++] = (int)(t % 10); t /= 10; }
    sn = dsum(n);
    if (x > 9 * nd) return 0;
    if (x + y < sn) return 0;
    if ((x + y - sn) % 9 != 0) return 0;
    int cn = (x + y - sn) / 9;
    if (cn > nd) return 0;
    static ull dp[2][2][172][21];
    int cur = 0, cin, sa, c, ad, co;
    for (cin = 0; cin < 2; cin++) for (sa = 0; sa <= x; sa++) for (c = 0; c <= cn; c++) dp[0][cin][sa][c] = 0;
    dp[0][0][0][0] = 1;
    for (i = 0; i < nd; i++) {
        int nx = cur ^ 1;
        for (cin = 0; cin < 2; cin++) for (sa = 0; sa <= x; sa++) for (c = 0; c <= cn; c++) dp[nx][cin][sa][c] = 0;
        for (cin = 0; cin < 2; cin++)
            for (sa = 0; sa <= x; sa++)
                for (c = 0; c <= cn; c++) {
                    ull v = dp[cur][cin][sa][c];
                    if (!v) continue;
                    for (ad = 0; ad <= 9 && sa + ad <= x; ad++)
                        for (co = 0; co < 2; co++) {
                            int bd = dg[i] + 10 * co - ad - cin;
                            if (bd < 0 || bd > 9) continue;
                            if (c + co > cn) continue;
                            dp[nx][co][sa + ad][c + co] += v;
                        }
                }
        cur = nx;
    }
    return dp[cur][0][x][cn];
}

static ull *terms = 0;
static size_t nterms = 0;

static void build(void) {
    const ull LIMIT = 9000000000000000000ULL;
    size_t cap = 20000, cnt = 0, i;
    cand_t *cs = (cand_t *)malloc(cap * sizeof(cand_t));
    int x;
    for (x = 2; x <= 171; x++) {
        ull p = (ull)x;
        int y = 1;
        while (p <= LIMIT) {
            if (cnt == cap) { cap *= 2; cs = (cand_t *)realloc(cs, cap * sizeof(cand_t)); }
            cs[cnt].n = p; cs[cnt].x = x; cs[cnt].y = y; cnt++;
            if (p > LIMIT / (ull)x) break;
            p *= (ull)x; y++;
        }
    }
    qsort(cs, cnt, sizeof(cand_t), cand_cmp);
    terms = (ull *)malloc((cnt + 2) * sizeof(ull));
    nterms = 0;
    terms[nterms++] = 1; /* n=1: (a,b)=(1,0) */
    i = 0;
    while (i < cnt) {
        size_t j = i;
        ull tot = 0;
        while (j < cnt && cs[j].n == cs[i].n) {
            tot += count_pairs(cs[j].n, cs[j].x, cs[j].y);
            j++;
        }
        if (tot > 0) terms[nterms++] = tot;
        i = j;
    }
    free(cs);
}

seq_t a(idx_t n) {
    if (!terms) build();
    if (n >= (idx_t)nterms) return (seq_t)0;
    return (seq_t)terms[(size_t)n];
}
