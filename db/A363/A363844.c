/*
 * A363844  Number of k <= P(n) such that gcd(k,P(n)) > 1, yet there is a
 *          prime q | k that does not divide P(n), where P(n) = A002110(n).
 * https://oeis.org/A363844
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, hard
 * Formula:   a(n) = A002110(n) - A005867(n) - A363061(n) + 1, where
 *            A363061(n) = #{k <= P(n) : k is prime(n)-smooth}, P(n) =
 *            A002110(n). The smooth count uses Psi(y,i) = Sum_{e>=0}
 *            Psi(floor(y/prime(i)^e), i-1), with a small table for y <= 2^16
 *            and sorted lists of prime(i)-smooth numbers <= 2^58 (i <= 8) as
 *            b...
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 9, u64 n <= 15, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef unsigned __int128 a363844_u128;

#define A363844_L 65536u
#define A363844_TM 64
#define A363844_K 8
#define A363844_M (((uint64_t)1) << 58)

static uint64_t *a363844_pr = NULL;
static size_t a363844_prn = 0, a363844_prcap = 0;
static uint32_t *a363844_tab = NULL;
static uint64_t *a363844_lst[A363844_K + 1];
static size_t a363844_len[A363844_K + 1];
static int a363844_ready = 0;

static int a363844_primes(size_t need)
{
    uint64_t c;
    if (a363844_prn >= need) return 1;
    if (a363844_prcap < need) {
        size_t nc = a363844_prcap ? a363844_prcap : 64;
        uint64_t *np;
        while (nc < need) nc *= 2;
        np = (uint64_t *)realloc(a363844_pr, nc * sizeof(uint64_t));
        if (!np) return 0;
        a363844_pr = np;
        a363844_prcap = nc;
    }
    c = a363844_prn ? a363844_pr[a363844_prn - 1] + 1 : 2;
    while (a363844_prn < need) {
        int isp = 1;
        size_t j;
        for (j = 0; j < a363844_prn; j++) {
            uint64_t p = a363844_pr[j];
            if (p * p > c) break;
            if (c % p == 0) { isp = 0; break; }
        }
        if (isp) a363844_pr[a363844_prn++] = c;
        c++;
    }
    return 1;
}

static int a363844_init(void)
{
    uint8_t *gidx;
    uint32_t *rem;
    uint32_t y;
    int i, j;
    if (a363844_ready) return 1;
    if (!a363844_primes(A363844_TM)) return 0;

    gidx = (uint8_t *)malloc((size_t)(A363844_L + 1));
    rem = (uint32_t *)malloc((size_t)(A363844_L + 1) * sizeof(uint32_t));
    a363844_tab = (uint32_t *)malloc((size_t)(A363844_TM + 1) * (A363844_L + 1) * sizeof(uint32_t));
    if (!gidx || !rem || !a363844_tab) {
        free(gidx); free(rem); free(a363844_tab); a363844_tab = NULL;
        return 0;
    }
    for (y = 0; y <= A363844_L; y++) { rem[y] = y; gidx[y] = 0; }
    for (j = 0; j < A363844_TM; j++) {
        uint32_t p = (uint32_t)a363844_pr[j];
        uint32_t k;
        for (k = p; k <= A363844_L; k += p) {
            while (rem[k] % p == 0) rem[k] /= p;
            gidx[k] = (uint8_t)(j + 1);
        }
    }
    for (y = 2; y <= A363844_L; y++)
        if (rem[y] > 1) gidx[y] = 255;
    for (i = 0; i <= A363844_TM; i++) {
        uint32_t *row = a363844_tab + (size_t)i * (A363844_L + 1);
        row[0] = 0;
        for (y = 1; y <= A363844_L; y++)
            row[y] = row[y - 1] + ((int)gidx[y] <= i ? 1u : 0u);
    }
    free(gidx);
    free(rem);

    /* sorted lists of prime(i)-smooth numbers <= M */
    a363844_lst[0] = (uint64_t *)malloc(sizeof(uint64_t));
    if (!a363844_lst[0]) return 0;
    a363844_lst[0][0] = 1;
    a363844_len[0] = 1;
    for (i = 1; i <= A363844_K; i++) {
        uint64_t p = a363844_pr[i - 1];
        const uint64_t *A = a363844_lst[i - 1];
        size_t na = a363844_len[i - 1];
        size_t cap = na * 4 + 16, cnt = 0, ia = 0, ib = 0;
        uint64_t *out = (uint64_t *)malloc(cap * sizeof(uint64_t));
        if (!out) return 0;
        for (;;) {
            uint64_t va = ia < na ? A[ia] : UINT64_MAX;
            uint64_t vb = ib < cnt ? out[ib] * p : UINT64_MAX;
            uint64_t v = va < vb ? va : vb;
            if (v > A363844_M) break;
            if (va < vb) ia++; else ib++;
            if (cnt == cap) {
                uint64_t *no;
                cap *= 2;
                no = (uint64_t *)realloc(out, cap * sizeof(uint64_t));
                if (!no) { free(out); return 0; }
                out = no;
            }
            out[cnt++] = v;
        }
        a363844_lst[i] = out;
        a363844_len[i] = cnt;
    }
    a363844_ready = 1;
    return 1;
}

static uint64_t a363844_lookup(int i, uint64_t y)
{
    const uint64_t *arr = a363844_lst[i];
    size_t lo = 0, hi = a363844_len[i];
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (arr[mid] <= y) lo = mid + 1; else hi = mid;
    }
    return (uint64_t)lo;
}

/* number of prime(i)-smooth numbers <= y */
static uint64_t a363844_cnt64(uint64_t y, int i)
{
    uint64_t tot = 0, t, p;
    if (y == 0) return 0;
    while (i > 0 && a363844_pr[i - 1] > y) i--;
    if (i == 0) return 1;
    if (y <= A363844_L && i <= A363844_TM)
        return a363844_tab[(size_t)i * (A363844_L + 1) + (size_t)y];
    if (i == 1) {
        t = y;
        while (t) { tot++; t >>= 1; }
        return tot;
    }
    if (i <= A363844_K && y <= A363844_M)
        return a363844_lookup(i, y);
    p = a363844_pr[i - 1];
    for (t = y; t; t /= p)
        tot += a363844_cnt64(t, i - 1);
    return tot;
}

static a363844_u128 a363844_cnt128(a363844_u128 y, int i)
{
    a363844_u128 tot = 0, t;
    uint64_t p;
    if ((y >> 64) == 0) return (a363844_u128)a363844_cnt64((uint64_t)y, i);
    if (i == 0) return 1;
    p = a363844_pr[i - 1];
    for (t = y; t; t /= p)
        tot += a363844_cnt128(t, i - 1);
    return tot;
}

static seq_t a363844_from128(a363844_u128 r)
{
    seq_t hi = (seq_t)(uint64_t)(r >> 64);
    seq_t lo = (seq_t)(uint64_t)r;
    seq_t b32 = (seq_t)(uint64_t)4294967296ull;
    return hi * b32 * b32 + lo;
}

static int a363844_fits124(seq_t y)
{
    seq_t t = y;
    int j;
    for (j = 0; j < 4; j++) t = t >> 31;
    return t == 0;
}

static a363844_u128 a363844_to128(seq_t y)
{
    a363844_u128 r = 0;
    seq_t t = y;
    int j;
    for (j = 0; j < 4; j++) {
        a363844_u128 c = (a363844_u128)(uint64_t)(long long)(t & (seq_t)0x7FFFFFFF);
        r |= c << (31 * j);
        t = t >> 31;
    }
    return r;
}

static seq_t a363844_cnt_seq(seq_t y, int i)
{
    seq_t tot = 0, t;
    if (y == 0) return 0;
    if (a363844_fits124(y))
        return a363844_from128(a363844_cnt128(a363844_to128(y), i));
    if (i == 0) return 1;
    for (t = y; t > 0; t /= (seq_t)a363844_pr[i - 1])
        tot += a363844_cnt_seq(t, i - 1);
    return tot;
}

seq_t a(idx_t n)
{
    size_t need = (n > 64) ? (size_t)n : 64;
    seq_t P = 1, phi = 1, S;
    idx_t i;
    if (!a363844_init() || !a363844_primes(need)) return 0;
    for (i = 0; i < n; i++) {
        P *= (seq_t)a363844_pr[i];
        phi *= (seq_t)(a363844_pr[i] - 1);
    }
    if (n <= 26) {
        a363844_u128 X = 1;
        for (i = 0; i < n; i++) X *= (a363844_u128)a363844_pr[i];
        S = a363844_from128(a363844_cnt128(X, (int)n));
    } else {
        S = a363844_cnt_seq(P, (int)n);
    }
    return P + 1 - phi - S;
}
