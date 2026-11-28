/*
 * A095295  Number of A095285-primes in range ]2^n,2^(n+1)].
 * https://oeis.org/A095295
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{p prime : 2^n < p <= 2^(n+1), A000120(p) <= 5 + (number
 *            of 0 bits of p)}, i.e. popcount(p) <= floor((n+6)/2); computed
 *            by a segmented mod-30 wheel sieve of the interval (pre-sieved by
 *            7..79) with table-driven popcount counting
 * Range:     u8 n <= 11, u16 n <= 20, u32 n <= 33, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 33 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define A095295_CACHE 64
#define A095295_SEGB ((size_t)1 << 17)
#define A095295_NPAT 5

static const unsigned A095295_W[8] = {1, 7, 11, 13, 17, 19, 23, 29};
static unsigned char A095295_pc16[65536];
static bool A095295_pc_ready = false;
static int A095295_bitidx[30];
static unsigned A095295_off64[64];

static unsigned char *A095295_pat[A095295_NPAT];
static uint64_t A095295_per[A095295_NPAT];
static bool A095295_pat_ready = false;

static void A095295_init_tables(void)
{
    if (A095295_pc_ready) return;
    A095295_pc16[0] = 0;
    for (unsigned i = 1; i < 65536; i++)
        A095295_pc16[i] = (unsigned char)(A095295_pc16[i >> 1] + (i & 1));
    for (int i = 0; i < 30; i++) A095295_bitidx[i] = -1;
    for (int k = 0; k < 8; k++) A095295_bitidx[A095295_W[k]] = k;
    for (int k = 0; k < 64; k++) A095295_off64[k] = 30u * (unsigned)(k >> 3) + A095295_W[k & 7];
    A095295_pc_ready = true;
}

static unsigned A095295_pc64(uint64_t x)
{
    return (unsigned)A095295_pc16[x & 0xFFFF] + A095295_pc16[(x >> 16) & 0xFFFF]
         + A095295_pc16[(x >> 32) & 0xFFFF] + A095295_pc16[x >> 48];
}

static bool A095295_isprime_small(uint64_t v)
{
    if (v < 2) return false;
    if (v % 2 == 0) return v == 2;
    for (uint64_t d = 3; d * d <= v; d += 2)
        if (v % d == 0) return false;
    return true;
}

static unsigned char *A095295_make_pattern(const unsigned *ps, int cnt, uint64_t *period)
{
    uint64_t P = 1;
    for (int i = 0; i < cnt; i++) P *= ps[i];
    size_t len = (size_t)P + A095295_SEGB;
    unsigned char *pat = (unsigned char *)calloc(len, 1);
    for (int i = 0; i < cnt; i++) {
        uint64_t p = ps[i];
        for (int j = 0; j < 8; j++) {
            uint64_t pw = p * A095295_W[j];
            unsigned char m = (unsigned char)(1u << A095295_bitidx[pw % 30]);
            for (uint64_t b = pw / 30; b < len; b += p) pat[b] |= m;
        }
    }
    *period = P;
    return pat;
}

static void A095295_init_patterns(void)
{
    static const unsigned g0[6] = {7, 11, 13, 17, 19, 23};
    static const unsigned g1[4] = {29, 31, 37, 41};
    static const unsigned g2[3] = {43, 47, 53};
    static const unsigned g3[3] = {59, 61, 67};
    static const unsigned g4[3] = {71, 73, 79};
    if (A095295_pat_ready) return;
    A095295_pat[0] = A095295_make_pattern(g0, 6, &A095295_per[0]);
    A095295_pat[1] = A095295_make_pattern(g1, 4, &A095295_per[1]);
    A095295_pat[2] = A095295_make_pattern(g2, 3, &A095295_per[2]);
    A095295_pat[3] = A095295_make_pattern(g3, 3, &A095295_per[3]);
    A095295_pat[4] = A095295_make_pattern(g4, 3, &A095295_per[4]);
    A095295_pat_ready = true;
}

static uint64_t A095295_count(unsigned n)
{
    uint64_t lo = (uint64_t)1 << n;
    uint64_t hi = (uint64_t)1 << (n + 1);
    unsigned maxones = (n + 6) / 2;
    uint64_t count = 0;

    A095295_init_tables();

    if (n < 20) {
        for (uint64_t v = lo + 1; v < hi; v += 2)
            if (A095295_pc64(v) <= maxones && A095295_isprime_small(v))
                count++;
        return count;
    }

    A095295_init_patterns();

    /* base primes 83 .. sqrt(hi) */
    uint64_t r = 1;
    while ((r + 1) * (r + 1) <= hi) r++;
    unsigned char *comp = (unsigned char *)calloc((size_t)r + 1, 1);
    uint32_t *pr = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)r / 2 + 2));
    size_t np = 0;
    for (uint64_t i = 3; i <= r; i += 2) {
        if (!comp[i]) {
            if (i >= 83) pr[np++] = (uint32_t)i;
            for (uint64_t j = i * i; j <= r; j += 2 * i) comp[j] = 1;
        }
    }
    free(comp);

    uint64_t G0 = lo / 30, B1 = (hi - 1) / 30;
    uint32_t *off = (uint32_t *)malloc(sizeof(uint32_t) * (np * 8 + 1));
    unsigned char *msk = (unsigned char *)malloc(np * 8 + 1);
    for (size_t i = 0; i < np; i++) {
        uint64_t p = pr[i];
        for (int j = 0; j < 8; j++) {
            uint64_t pw = p * A095295_W[j];
            uint64_t c = pw / 30;
            msk[i * 8 + j] = (unsigned char)(1u << A095295_bitidx[pw % 30]);
            uint64_t t = G0 > c ? (G0 - c + p - 1) / p : 0;
            off[i * 8 + j] = (uint32_t)(p * t + c - G0);
        }
    }

    unsigned char *seg = (unsigned char *)malloc(A095295_SEGB + 16);
    for (uint64_t G = G0; G <= B1; G += A095295_SEGB) {
        size_t L = (size_t)((B1 - G + 1 < (uint64_t)A095295_SEGB) ? B1 - G + 1 : (uint64_t)A095295_SEGB);

        const unsigned char *a0 = A095295_pat[0] + G % A095295_per[0];
        const unsigned char *a1 = A095295_pat[1] + G % A095295_per[1];
        const unsigned char *a2 = A095295_pat[2] + G % A095295_per[2];
        const unsigned char *a3 = A095295_pat[3] + G % A095295_per[3];
        const unsigned char *a4 = A095295_pat[4] + G % A095295_per[4];
        for (size_t i = 0; i < L; i++)
            seg[i] = (unsigned char)(a0[i] | a1[i] | a2[i] | a3[i] | a4[i]);

        for (size_t i = 0; i < np; i++) {
            size_t p = pr[i];
            uint32_t *o = off + i * 8;
            const unsigned char *m = msk + i * 8;
            size_t mx = o[0];
            for (int j = 1; j < 8; j++) if (o[j] > mx) mx = o[j];
            size_t x = 0;
            if (mx < L) {
                size_t lim = L - mx;
                unsigned char *s0 = seg + o[0], *s1 = seg + o[1], *s2 = seg + o[2], *s3 = seg + o[3];
                unsigned char *s4 = seg + o[4], *s5 = seg + o[5], *s6 = seg + o[6], *s7 = seg + o[7];
                unsigned char m0 = m[0], m1 = m[1], m2 = m[2], m3 = m[3];
                unsigned char m4 = m[4], m5 = m[5], m6 = m[6], m7 = m[7];
                for (; x < lim; x += p) {
                    s0[x] |= m0; s1[x] |= m1; s2[x] |= m2; s3[x] |= m3;
                    s4[x] |= m4; s5[x] |= m5; s6[x] |= m6; s7[x] |= m7;
                }
            }
            for (int j = 0; j < 8; j++) {
                size_t b = (size_t)o[j] + x;
                unsigned char mm = m[j];
                while (b < L) { seg[b] |= mm; b += p; }
                o[j] = (uint32_t)(b - L);
            }
        }

        /* range edges */
        if (G == G0)
            for (int k = 0; k < 8; k++)
                if (30 * G0 + A095295_W[k] <= lo) seg[0] |= (unsigned char)(1u << k);
        if (B1 >= G && B1 < G + L)
            for (int k = 0; k < 8; k++)
                if (30 * B1 + A095295_W[k] >= hi) seg[B1 - G] |= (unsigned char)(1u << k);

        size_t nw = (L + 7) / 8;
        for (size_t i = L; i < nw * 8; i++) seg[i] = 0xFF;

        uint64_t base = 30 * G;
        for (size_t w = 0; w < nw; w++, base += 240) {
            const unsigned char *s = seg + 8 * w;
            uint64_t word = (uint64_t)s[0] | ((uint64_t)s[1] << 8) | ((uint64_t)s[2] << 16)
                          | ((uint64_t)s[3] << 24) | ((uint64_t)s[4] << 32) | ((uint64_t)s[5] << 40)
                          | ((uint64_t)s[6] << 48) | ((uint64_t)s[7] << 56);
            uint64_t c = ~word;
            if (!c) continue;
            uint64_t lowb = base & 0xFFFF;
            if (lowb <= 65536 - 240) {
                int t = (int)maxones - (int)A095295_pc64(base >> 16);
                if (t < 0) continue;
                if (t >= 16) { count += A095295_pc64(c); continue; }
                unsigned ut = (unsigned)t;
                while (c) {
                    int k = __builtin_ctzll(c);
                    c &= c - 1;
                    count += (A095295_pc16[lowb + A095295_off64[k]] <= ut);
                }
            } else {
                while (c) {
                    int k = __builtin_ctzll(c);
                    c &= c - 1;
                    count += (A095295_pc64(base + A095295_off64[k]) <= maxones);
                }
            }
        }
    }

    free(seg); free(off); free(msk); free(pr);
    return count;
}

seq_t a(idx_t n)
{
    static bool have[A095295_CACHE];
    static uint64_t cache[A095295_CACHE];

    if (n < 1 || n >= 62) return 0;
    if (have[n]) return (seq_t)cache[n];
    uint64_t c = A095295_count((unsigned)n);
    cache[n] = c;
    have[n] = true;
    return (seq_t)c;
}
