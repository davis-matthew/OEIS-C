/*
 * A137271  Numbers n such that pi(n^2)=pi((n-k)^2)+n, where k=A000193(n).
 * https://oeis.org/A137271
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m such that pi(m^2) - pi((m-k)^2) = m, k =
 *            A000193(m) = round(log(m)); computed by a mod-30 wheel segmented
 *            prime sieve that records pi(m^2) for every m
 * Range:     u8 n <= 12, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A137271_SEGB (1u << 17)          /* segment size in wheel bytes (30 numbers each) */

static const unsigned A137271_R[8] = {1, 7, 11, 13, 17, 19, 23, 29};
static int A137271_ridx[30];
static unsigned char A137271_low[30];    /* bits i with R[i] <= r */
static unsigned char A137271_pat[1001];  /* presieve pattern for 7, 11, 13 */
static int A137271_inited = 0;

static uint64_t *A137271_base = 0;       /* base primes */
static size_t A137271_base_n = 0;
static uint64_t A137271_base_lim = 0;

static size_t A137271_nact = 0;          /* active sieving primes = base[first17 .. ) */
static size_t A137271_first = 0;         /* index of 17 in base */
static uint64_t *A137271_nx = 0;         /* next byte index, 8 per active prime */
static unsigned char *A137271_bt = 0;    /* bit masks, 8 per active prime */
static size_t A137271_act_cap = 0;

static uint64_t A137271_B0 = 0;          /* next segment start (byte index) */
static uint64_t A137271_total = 0;       /* wheel primes in bytes < B0 */

static uint64_t *A137271_pis = 0;        /* pis[m] = pi(m^2) */
static size_t A137271_pis_n = 0, A137271_pis_cap = 0;

static uint64_t *A137271_terms = 0;
static size_t A137271_terms_n = 0, A137271_terms_cap = 0;
static uint64_t A137271_scanned = 0;

static void A137271_push_pis(uint64_t v)
{
    if (A137271_pis_n == A137271_pis_cap) {
        A137271_pis_cap = A137271_pis_cap ? A137271_pis_cap * 2 : 4096;
        A137271_pis = (uint64_t *)realloc(A137271_pis, A137271_pis_cap * sizeof(uint64_t));
    }
    A137271_pis[A137271_pis_n++] = v;
}

static void A137271_regen_base(uint64_t lim)
{
    unsigned char *s = (unsigned char *)calloc((size_t)lim + 1, 1);
    size_t c = 0;
    uint64_t i, j;
    free(A137271_base);
    A137271_base = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)lim / 2 + 4));
    for (i = 2; i <= lim; i++) {
        if (!s[i]) {
            A137271_base[c++] = i;
            for (j = i * i; j <= lim; j += i) s[j] = 1;
        }
    }
    free(s);
    A137271_base_n = c;
    A137271_base_lim = lim;
}

static void A137271_init(void)
{
    int i, r;
    unsigned j;
    for (r = 0; r < 30; r++) A137271_ridx[r] = -1;
    for (i = 0; i < 8; i++) A137271_ridx[A137271_R[i]] = i;
    for (r = 0; r < 30; r++) {
        unsigned char m = 0;
        for (i = 0; i < 8; i++)
            if (A137271_R[i] <= (unsigned)r) m |= (unsigned char)(1u << i);
        A137271_low[r] = m;
    }
    for (j = 0; j < 1001; j++) {
        unsigned char m = 0;
        for (i = 0; i < 8; i++) {
            uint64_t v = 30ull * j + A137271_R[i];
            if (v % 7 == 0 || v % 11 == 0 || v % 13 == 0) m |= (unsigned char)(1u << i);
        }
        A137271_pat[j] = m;
    }
    A137271_regen_base(1 << 16);
    A137271_first = 0;
    while (A137271_base[A137271_first] < 17) A137271_first++;
    A137271_nact = A137271_first;
    A137271_push_pis(0); /* pi(0) */
    A137271_push_pis(0); /* pi(1) */
    A137271_push_pis(2); /* pi(4) */
    A137271_inited = 1;
}

static uint64_t A137271_cnt(const unsigned char *s, size_t from, size_t to)
{
    uint64_t c = 0;
    while (from < to && (from & 7)) { c += 8 - (uint64_t)__builtin_popcount(s[from]); from++; }
    while (from + 8 <= to) {
        uint64_t w;
        memcpy(&w, s + from, 8);
        c += 64 - (uint64_t)__builtin_popcountll(w);
        from += 8;
    }
    while (from < to) { c += 8 - (uint64_t)__builtin_popcount(s[from]); from++; }
    return c;
}

static void A137271_segment(void)
{
    static unsigned char seg[A137271_SEGB];
    uint64_t B0 = A137271_B0, B1 = B0 + A137271_SEGB;
    uint64_t hi = 30 * B1;
    size_t t, i;

    /* activate new sieving primes with p^2 < hi */
    for (;;) {
        uint64_t p;
        if (A137271_nact >= A137271_base_n) { A137271_regen_base(A137271_base_lim * 2); continue; }
        p = A137271_base[A137271_nact];
        if (p * p >= hi) break;
        {
            size_t a = A137271_nact - A137271_first;
            int c;
            if (a + 1 > A137271_act_cap) {
                A137271_act_cap = A137271_act_cap ? A137271_act_cap * 2 : 1024;
                A137271_nx = (uint64_t *)realloc(A137271_nx, A137271_act_cap * 8 * sizeof(uint64_t));
                A137271_bt = (unsigned char *)realloc(A137271_bt, A137271_act_cap * 8);
            }
            for (c = 0; c < 8; c++) {
                uint64_t q0 = p + (uint64_t)((A137271_R[c] + 30 - (unsigned)(p % 30)) % 30);
                uint64_t m = p * q0;
                A137271_nx[a * 8 + c] = m / 30;
                A137271_bt[a * 8 + c] = (unsigned char)(1u << A137271_ridx[m % 30]);
            }
        }
        A137271_nact++;
    }

    /* presieve 7, 11, 13 */
    {
        size_t off = (size_t)(B0 % 1001), done = 0;
        while (done < A137271_SEGB) {
            size_t len = 1001 - off;
            if (len > A137271_SEGB - done) len = A137271_SEGB - done;
            memcpy(seg + done, A137271_pat + off, len);
            done += len;
            off = 0;
        }
        if (B0 == 0) {
            seg[0] &= (unsigned char)~0x0Eu; /* 7, 11, 13 are prime */
            seg[0] |= 0x01u;                 /* 1 is not prime */
        }
    }

    /* sieve */
    {
        size_t na = A137271_nact - A137271_first;
        for (i = 0; i < na; i++) {
            uint64_t p = A137271_base[A137271_first + i];
            int c;
            for (c = 0; c < 8; c++) {
                uint64_t j = A137271_nx[i * 8 + c];
                unsigned char m = A137271_bt[i * 8 + c];
                for (; j < B1; j += p) seg[j - B0] |= m;
                A137271_nx[i * 8 + c] = j;
            }
        }
    }

    /* record pi(m^2) for squares in this segment */
    {
        size_t cur = 0;
        for (;;) {
            uint64_t m = (uint64_t)A137271_pis_n;
            uint64_t s = m * m;
            size_t b;
            if (s >= hi) break;
            b = (size_t)(s / 30 - B0);
            A137271_total += A137271_cnt(seg, cur, b);
            cur = b;
            t = (size_t)__builtin_popcount((unsigned char)(~seg[b]) & A137271_low[s % 30]);
            A137271_push_pis(3 + A137271_total + (uint64_t)t);
        }
        A137271_total += A137271_cnt(seg, cur, A137271_SEGB);
    }
    A137271_B0 = B1;
}

seq_t a(idx_t idx)
{
    if (!A137271_inited) A137271_init();
    while (A137271_terms_n < (size_t)idx) {
        uint64_t n = A137271_scanned + 1;
        long long k;
        while (A137271_pis_n <= n) A137271_segment();
        k = (long long)floorl(logl((long double)n) + 0.5L);
        if (k < 0) k = 0;
        if (A137271_pis[n] - A137271_pis[n - (uint64_t)k] == n) {
            if (A137271_terms_n == A137271_terms_cap) {
                A137271_terms_cap = A137271_terms_cap ? A137271_terms_cap * 2 : 64;
                A137271_terms = (uint64_t *)realloc(A137271_terms, A137271_terms_cap * sizeof(uint64_t));
            }
            A137271_terms[A137271_terms_n++] = n;
        }
        A137271_scanned = n;
    }
    return (seq_t)A137271_terms[idx - 1];
}
