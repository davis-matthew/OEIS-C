/*
 * A188439  Irregular triangle of odd primitive abundant numbers (A006038) in
 *          which row n has numbers with n distinct prime factors.
 * https://oeis.org/A188439
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   search, no closed form. A DFS builds odd numbers with exactly
 *            k=3 or k=4 distinct primes, keeping prefixes deficient. The
 *            terms kept are abundant with every n/p non-abundant (A006038).
 *            The rows are sorted and concatenated, row 3 first
 * Range:     u8 none, u16 n <= 6, u32 n <= 446, u64 n <= 586, u128 n <= 586,
 *            big any n
 * Validated: full, pass, 584 terms through n = 586 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef unsigned __int128 A188439_u128;
typedef uint64_t A188439_u64;

#define A188439_LIM (1u << 22)
#define A188439_CAP ((A188439_u128)1000000000000000000ULL)

static unsigned char *A188439_comp = NULL;
static A188439_u64 *A188439_rows[2] = {NULL, NULL};
static size_t A188439_cnt[2] = {0, 0};
static size_t A188439_cap[2] = {0, 0};
static int A188439_K = 3;
static bool A188439_done = false;

static A188439_u64 A188439_mulm(A188439_u64 a, A188439_u64 b, A188439_u64 m) {
    return (A188439_u64)((A188439_u128)a * b % m);
}
static A188439_u64 A188439_powm(A188439_u64 b, A188439_u64 e, A188439_u64 m) {
    A188439_u64 r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = A188439_mulm(r, b, m);
        b = A188439_mulm(b, b, m);
        e >>= 1;
    }
    return r;
}
static bool A188439_mr(A188439_u64 n) {
    static const A188439_u64 bs[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return false;
    for (int i = 0; i < 12; i++) {
        if (n % bs[i] == 0) return n == bs[i];
    }
    A188439_u64 d = n - 1;
    int r = 0;
    while ((d & 1) == 0) { d >>= 1; r++; }
    for (int i = 0; i < 12; i++) {
        A188439_u64 x = A188439_powm(bs[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int j = 1; j < r; j++) {
            x = A188439_mulm(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

static A188439_u64 A188439_nextp(A188439_u64 q) {
    q = (q & 1) ? q + 2 : q + 1;
    for (;; q += 2) {
        if (q < A188439_LIM) {
            if (!A188439_comp[q]) return q;
        } else if (A188439_mr(q)) {
            return q;
        }
    }
}

static void A188439_push(int row, A188439_u64 v) {
    if (A188439_cnt[row] == A188439_cap[row]) {
        A188439_cap[row] = A188439_cap[row] ? A188439_cap[row] * 2 : 1024;
        A188439_rows[row] = (A188439_u64 *)realloc(A188439_rows[row], sizeof(A188439_u64) * A188439_cap[row]);
    }
    A188439_rows[row][A188439_cnt[row]++] = v;
}

static A188439_u64 A188439_pr[8];
static A188439_u128 A188439_sg[8], A188439_sgp[8];

static void A188439_dfs(int j, A188439_u128 m, A188439_u128 s, A188439_u64 last) {
    int t = A188439_K - j;
    for (A188439_u64 q = A188439_nextp(last);; q = A188439_nextp(q)) {
        A188439_u128 qt = 1;
        bool over = false;
        for (int i = 0; i < t; i++) {
            qt *= q;
            if (m * qt > A188439_CAP) { over = true; break; }
        }
        if (over) break;
        A188439_u128 lhs = s * q, rhs = 2 * m * (q - 1);
        for (int i = 0; i < t - 1; i++) {
            lhs *= (q + 2);
            rhs *= (q + 1);
        }
        if (lhs <= rhs) break;
        A188439_u128 pe = 1, sg = 1;
        for (int e = 1;; e++) {
            A188439_u128 prev = sg;
            pe *= q;
            sg += pe;
            A188439_u128 m2 = m * pe;
            A188439_u128 low = m2;
            for (int i = 0; i < t - 1; i++) low *= q;
            if (low > A188439_CAP) break;
            A188439_u128 s2 = s * sg;
            if (t == 1) {
                if (s2 > 2 * m2) {
                    bool prim = true;
                    for (int i = 0; i < j; i++) {
                        A188439_u128 sd = s2 / A188439_sg[i] * A188439_sgp[i];
                        A188439_u128 nd = m2 / A188439_pr[i];
                        if (sd > 2 * nd) { prim = false; break; }
                    }
                    if (prim) A188439_push(A188439_K - 3, (A188439_u64)m2);
                    break;
                }
            } else {
                if (s2 >= 2 * m2) break;
                A188439_u128 l2 = s2, r2 = 2 * m2;
                for (int i = 0; i < t - 1; i++) {
                    l2 *= (q + 2);
                    r2 *= (q + 1);
                }
                if (l2 > r2) {
                    A188439_pr[j] = q;
                    A188439_sg[j] = sg;
                    A188439_sgp[j] = prev;
                    A188439_dfs(j + 1, m2, s2, q);
                }
            }
        }
    }
}

static int A188439_cmp(const void *a, const void *b) {
    A188439_u64 x = *(const A188439_u64 *)a, y = *(const A188439_u64 *)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

static void A188439_init(void) {
    A188439_comp = (unsigned char *)calloc(A188439_LIM + 1, 1);
    for (A188439_u64 i = 3; i * i < A188439_LIM; i += 2) {
        if (!A188439_comp[i]) {
            for (A188439_u64 j = i * i; j < A188439_LIM; j += 2 * i) A188439_comp[j] = 1;
        }
    }
    for (int k = 3; k <= 4; k++) {
        A188439_K = k;
        A188439_dfs(0, 1, 1, 2);
        if (A188439_cnt[k - 3])
            qsort(A188439_rows[k - 3], A188439_cnt[k - 3], sizeof(A188439_u64), A188439_cmp);
    }
    A188439_done = true;
}

seq_t a(idx_t n) {
    if (!A188439_done) A188439_init();
    if (n < 3) return (seq_t)0;
    size_t idx = (size_t)(n - 3);
    for (int r = 0; r < 2; r++) {
        if (idx < A188439_cnt[r]) return (seq_t)A188439_rows[r][idx];
        idx -= A188439_cnt[r];
    }
    return (seq_t)0;
}
