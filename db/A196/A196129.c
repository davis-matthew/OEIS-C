/*
 * A196129  A002110(n)-(p[i]+p[i+1]+...+p[i+n-1]), where p[i] is the largest
 *          prime such that this is nonnegative.
 * https://oeis.org/A196129
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = A002110(n) - (p[i]+...+p[i+n-1]) for the largest
 *            i with that sum <= A002110(n); the window of n consecutive
 *            primes is found next to A002110(n)/n (multiprecision, sieve
 *            residues + Miller-Rabin)
 * Range:     u8 n <= 12, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define A196129_ML 96
#define A196129_SPMAX 2000

static uint32_t A196129_sp[400];
static int A196129_nsp = 0;

static void A196129_init_sp(void)
{
    char s[A196129_SPMAX + 1];
    int i, j;
    if (A196129_nsp) return;
    memset(s, 0, sizeof(s));
    for (i = 2; i <= A196129_SPMAX; i++) {
        if (s[i]) continue;
        A196129_sp[A196129_nsp++] = (uint32_t)i;
        for (j = i * i; j <= A196129_SPMAX; j += i) s[j] = 1;
    }
}

static int A196129_cmpL(const uint32_t *a, const uint32_t *b, int L)
{
    int i;
    for (i = L - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}

static void A196129_subL(uint32_t *a, const uint32_t *b, int L)
{
    uint64_t br = 0;
    int i;
    for (i = 0; i < L; i++) {
        uint64_t s = (uint64_t)a[i] - b[i] - br;
        a[i] = (uint32_t)s;
        br = (s >> 32) ? 1 : 0;
    }
}

static void A196129_addL(uint32_t *a, const uint32_t *b, int L)
{
    uint64_t c = 0;
    int i;
    for (i = 0; i < L; i++) {
        uint64_t s = (uint64_t)a[i] + b[i] + c;
        a[i] = (uint32_t)s;
        c = s >> 32;
    }
}

static void A196129_add1(uint32_t *a)
{
    int i;
    for (i = 0; i < A196129_ML; i++) {
        if (++a[i] != 0) break;
    }
}

static void A196129_sub1(uint32_t *a)
{
    int i;
    for (i = 0; i < A196129_ML; i++) {
        if (a[i]-- != 0) break;
    }
}

static void A196129_mul_small(uint32_t *a, uint32_t m)
{
    uint64_t c = 0;
    int i;
    for (i = 0; i < A196129_ML; i++) {
        uint64_t s = (uint64_t)a[i] * m + c;
        a[i] = (uint32_t)s;
        c = s >> 32;
    }
}

static uint32_t A196129_divmod_small(uint32_t *a, uint32_t d, bool store)
{
    uint64_t r = 0;
    int i;
    for (i = A196129_ML - 1; i >= 0; i--) {
        uint64_t cur = (r << 32) | a[i];
        if (store) a[i] = (uint32_t)(cur / d);
        r = cur % d;
    }
    return (uint32_t)r;
}

static int A196129_len(const uint32_t *a)
{
    int i;
    for (i = A196129_ML - 1; i >= 0; i--)
        if (a[i]) return i + 1;
    return 0;
}

static void A196129_mm(uint32_t *r, const uint32_t *a, const uint32_t *b,
                       const uint32_t *m, uint32_t minv, int L)
{
    uint32_t t[A196129_ML + 2];
    int i, j;
    uint64_t s, c;
    for (i = 0; i < L + 2; i++) t[i] = 0;
    for (i = 0; i < L; i++) {
        uint32_t u;
        c = 0;
        for (j = 0; j < L; j++) {
            s = (uint64_t)t[j] + (uint64_t)a[j] * b[i] + c;
            t[j] = (uint32_t)s;
            c = s >> 32;
        }
        s = (uint64_t)t[L] + c;
        t[L] = (uint32_t)s;
        t[L + 1] = (uint32_t)(s >> 32);
        u = (uint32_t)(t[0] * minv);
        s = (uint64_t)t[0] + (uint64_t)u * m[0];
        c = s >> 32;
        for (j = 1; j < L; j++) {
            s = (uint64_t)t[j] + (uint64_t)u * m[j] + c;
            t[j - 1] = (uint32_t)s;
            c = s >> 32;
        }
        s = (uint64_t)t[L] + c;
        t[L - 1] = (uint32_t)s;
        t[L] = t[L + 1] + (uint32_t)(s >> 32);
    }
    if (t[L] || A196129_cmpL(t, m, L) >= 0) A196129_subL(t, m, L);
    for (i = 0; i < L; i++) r[i] = t[i];
}

static void A196129_dbl(uint32_t *r, const uint32_t *m, int L)
{
    uint32_t c = 0;
    int i;
    for (i = 0; i < L; i++) {
        uint32_t t = r[i];
        r[i] = (t << 1) | c;
        c = t >> 31;
    }
    if (c || A196129_cmpL(r, m, L) >= 0) A196129_subL(r, m, L);
}

/* Miller-Rabin for odd nn > 4e6 with L limbs */
static bool A196129_mr(const uint32_t *nn, int L)
{
    static const uint32_t bases[4] = {2, 3, 5, 7};
    uint32_t d[A196129_ML], one[A196129_ML], mone[A196129_ML], r2[A196129_ML];
    uint32_t bp[A196129_ML], bm[A196129_ML], y[A196129_ML];
    uint32_t inv, minv;
    int i, k, s, dbits, bi;

    inv = nn[0];
    for (i = 0; i < 4; i++) inv *= 2u - nn[0] * inv;
    minv = 0u - inv;

    for (i = 0; i < L; i++) d[i] = nn[i];
    d[0] -= 1;
    s = 0;
    while ((d[0] & 1u) == 0) {
        for (i = 0; i < L; i++) {
            d[i] = (d[i] >> 1) | ((i + 1 < L) ? (d[i + 1] << 31) : 0u);
        }
        s++;
    }
    dbits = 0;
    for (i = L - 1; i >= 0; i--) {
        if (d[i]) {
            uint32_t v = d[i];
            int b = 0;
            while (v) { b++; v >>= 1; }
            dbits = i * 32 + b;
            break;
        }
    }

    for (i = 0; i < L; i++) one[i] = 0;
    one[0] = 1;
    for (i = 0; i < 32 * L; i++) A196129_dbl(one, nn, L);
    for (i = 0; i < L; i++) r2[i] = one[i];
    for (i = 0; i < 32 * L; i++) A196129_dbl(r2, nn, L);
    for (i = 0; i < L; i++) mone[i] = nn[i];
    A196129_subL(mone, one, L);

    for (bi = 0; bi < 4; bi++) {
        bool ok = false;
        for (i = 0; i < L; i++) bp[i] = 0;
        bp[0] = bases[bi];
        A196129_mm(bm, bp, r2, nn, minv, L);
        for (i = 0; i < L; i++) y[i] = one[i];
        for (k = dbits - 1; k >= 0; k--) {
            A196129_mm(y, y, y, nn, minv, L);
            if ((d[k >> 5] >> (k & 31)) & 1u) A196129_mm(y, y, bm, nn, minv, L);
        }
        if (A196129_cmpL(y, one, L) == 0 || A196129_cmpL(y, mone, L) == 0) continue;
        for (k = 1; k < s; k++) {
            A196129_mm(y, y, y, nn, minv, L);
            if (A196129_cmpL(y, mone, L) == 0) { ok = true; break; }
            if (A196129_cmpL(y, one, L) == 0) return false;
        }
        if (!ok) return false;
    }
    return true;
}

typedef struct {
    uint32_t x[A196129_ML];
    uint16_t r[400];
} A196129_walk;

static void A196129_walk_init(A196129_walk *w, const uint32_t *x)
{
    int i;
    for (i = 0; i < A196129_ML; i++) w->x[i] = x[i];
    for (i = 0; i < A196129_nsp; i++)
        w->r[i] = (uint16_t)A196129_divmod_small(w->x, A196129_sp[i], false);
}

static bool A196129_small_prime(uint32_t v)
{
    int i;
    if (v < 2) return false;
    for (i = 0; i < A196129_nsp; i++) {
        uint32_t p = A196129_sp[i];
        if (p * p > v) break;
        if (v % p == 0) return false;
    }
    return true;
}

/* move to the next prime in direction dir; false if it would go below 2 */
static bool A196129_walk_next(A196129_walk *w, int dir)
{
    int i;
    for (;;) {
        int L;
        bool comp;
        if (dir > 0) {
            A196129_add1(w->x);
            for (i = 0; i < A196129_nsp; i++) {
                uint16_t v = (uint16_t)(w->r[i] + 1);
                w->r[i] = (v == A196129_sp[i]) ? (uint16_t)0 : v;
            }
        } else {
            if (A196129_len(w->x) == 0) return false;
            A196129_sub1(w->x);
            for (i = 0; i < A196129_nsp; i++)
                w->r[i] = w->r[i] ? (uint16_t)(w->r[i] - 1) : (uint16_t)(A196129_sp[i] - 1);
        }
        L = A196129_len(w->x);
        if (L <= 1 && w->x[0] < 4000000u) {
            if (dir < 0 && w->x[0] < 2) return false;
            if (A196129_small_prime(w->x[0])) return true;
            continue;
        }
        comp = false;
        for (i = 0; i < A196129_nsp; i++)
            if (w->r[i] == 0) { comp = true; break; }
        if (comp) continue;
        if (A196129_mr(w->x, L)) return true;
    }
}

seq_t a(idx_t n)
{
    uint32_t P[A196129_ML], C[A196129_ML], S[A196129_ML], T[A196129_ML];
    A196129_walk lo, hi;
    uint32_t *buf;
    size_t N = (size_t)n, k, j, h, slot;
    idx_t cnt = 0;
    uint32_t c = 2;
    int i, L;
    seq_t res = 0;

    A196129_init_sp();
    memset(P, 0, sizeof(P));
    P[0] = 1;
    while (cnt < n) {
        if (A196129_small_prime(c)) { A196129_mul_small(P, c); cnt++; }
        c++;
    }
    memcpy(C, P, sizeof(P));
    A196129_divmod_small(C, (uint32_t)n, true);

    buf = (uint32_t *)malloc(N * A196129_ML * sizeof(uint32_t));
    k = N / 2;
    memcpy(T, C, sizeof(T));
    A196129_add1(T);
    A196129_walk_init(&lo, T);
    A196129_walk_init(&hi, C);
    for (j = 0; j < k; j++) {
        A196129_walk_next(&lo, -1);
        memcpy(buf + (k - 1 - j) * A196129_ML, lo.x, sizeof(lo.x));
    }
    for (j = k; j < N; j++) {
        A196129_walk_next(&hi, 1);
        memcpy(buf + j * A196129_ML, hi.x, sizeof(hi.x));
    }
    memset(S, 0, sizeof(S));
    for (j = 0; j < N; j++) A196129_addL(S, buf + j * A196129_ML, A196129_ML);
    h = 0;

    if (A196129_cmpL(S, P, A196129_ML) > 0) {
        while (A196129_cmpL(S, P, A196129_ML) > 0) {
            if (!A196129_walk_next(&lo, -1)) break;
            slot = (h + N - 1) % N;
            A196129_subL(S, buf + slot * A196129_ML, A196129_ML);
            A196129_addL(S, lo.x, A196129_ML);
            memcpy(buf + slot * A196129_ML, lo.x, sizeof(lo.x));
            h = slot;
        }
    } else {
        for (;;) {
            if (!A196129_walk_next(&hi, 1)) break;
            memcpy(T, S, sizeof(T));
            A196129_addL(T, hi.x, A196129_ML);
            A196129_subL(T, buf + h * A196129_ML, A196129_ML);
            if (A196129_cmpL(T, P, A196129_ML) > 0) break;
            memcpy(S, T, sizeof(S));
            memcpy(buf + h * A196129_ML, hi.x, sizeof(hi.x));
            h = (h + 1) % N;
        }
    }

    memcpy(T, P, sizeof(T));
    A196129_subL(T, S, A196129_ML);
    free(buf);

    L = A196129_len(T);
    for (i = L - 1; i >= 0; i--) {
        res = res * (seq_t)65536;
        res = res * (seq_t)65536;
        res += (seq_t)T[i];
    }
    return res;
}
