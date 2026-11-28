/*
 * A138900  First gap of length at least n in A136110, lower end.
 * https://oeis.org/A138900
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   no closed form. Simulate A136110 with a sieve: walk the positive
 *            integers, skip the deleted ones, and for each survivor v delete
 *            the tau(v)-th survivor after it. tau comes from a segmented
 *            divisor-count sieve. a(n) is the lower end (the survivor just
 *            before the gap) of the first gap between conse...
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 18, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

#define G_SEG    (1u << 16)      /* sieve segment size (multiple of 64) */
#define G_RW     1024u           /* ring of deletion-bit words (65536 bits) */
#define G_MAXREC 512

static bool g_init = false;
static uint32_t *g_primes = NULL;
static size_t g_np = 0;
static uint16_t *g_t = NULL;     /* partial divisor count */
static uint32_t *g_prod = NULL;  /* product of small prime powers found */
static uint64_t g_lo = 0, g_hi = 0;
static uint64_t *g_ring = NULL;  /* bit set = deleted */
static uint64_t g_W = 0;         /* next word index to process */
static uint64_t g_prev = 0;
static uint64_t g_maxgap = 0;
static uint64_t g_recgap[G_MAXREC];
static uint64_t g_recend[G_MAXREC];
static size_t g_nrec = 0;

static void g_segment(uint64_t lo)
{
    uint64_t hi = lo + G_SEG;
    g_lo = lo; g_hi = hi;
    for (uint32_t i = 0; i < G_SEG; i++) {
        uint64_t v = lo + i;
        if (v == 0) { g_t[i] = 1; g_prod[i] = 1; continue; }
        unsigned e = (unsigned)__builtin_ctzll(v);
        g_t[i] = (uint16_t)(e + 1);
        g_prod[i] = (uint32_t)1u << e;
    }
    for (size_t pi = 1; pi < g_np; pi++) {
        uint64_t p = g_primes[pi];
        if (p * p >= hi) break;
        uint64_t pk = p;
        unsigned k = 1;
        for (;;) {
            uint64_t start = ((lo + pk - 1) / pk) * pk;
            uint32_t i0 = (uint32_t)(start - lo);
            uint32_t step = (uint32_t)pk;
            uint32_t pp = (uint32_t)p;
            if (k == 1) {
                for (uint32_t i = i0; i < G_SEG; i += step) {
                    g_t[i] = (uint16_t)(g_t[i] << 1);
                    g_prod[i] *= pp;
                }
            } else if (k == 2) {
                for (uint32_t i = i0; i < G_SEG; i += step) {
                    g_t[i] = (uint16_t)((g_t[i] >> 1) * 3);
                    g_prod[i] *= pp;
                }
            } else {
                for (uint32_t i = i0; i < G_SEG; i += step) {
                    g_t[i] = (uint16_t)(g_t[i] / k * (k + 1));
                    g_prod[i] *= pp;
                }
            }
            if (pk > (hi - 1) / p) break;
            pk *= p;
            k++;
        }
    }
}

static void g_setup(void)
{
    const uint32_t L = 65536;
    unsigned char *s = (unsigned char *)calloc(L + 1, 1);
    g_primes = (uint32_t *)malloc(sizeof(uint32_t) * 7000);
    g_np = 0;
    for (uint32_t i = 2; i <= L; i++) {
        if (!s[i]) {
            g_primes[g_np++] = i;
            for (uint64_t j = (uint64_t)i * i; j <= L; j += i) s[j] = 1;
        }
    }
    free(s);
    g_t = (uint16_t *)malloc(sizeof(uint16_t) * G_SEG);
    g_prod = (uint32_t *)malloc(sizeof(uint32_t) * G_SEG);
    g_ring = (uint64_t *)calloc(G_RW, sizeof(uint64_t));
    g_ring[0] = 1;  /* value 0 is not in the list */
    g_W = 0;
    g_segment(0);
    g_init = true;
}

/* mark as deleted the need-th non-deleted value after v */
static void g_delete_after(uint64_t v, unsigned need)
{
    uint64_t wi = v >> 6;
    unsigned b = (unsigned)(v & 63);
    uint64_t x = ~g_ring[wi & (G_RW - 1)];
    x = (b == 63) ? 0 : (x & (~0ULL << (b + 1)));
    for (;;) {
        unsigned c = (unsigned)__builtin_popcountll(x);
        if (c >= need) {
            while (--need) x &= x - 1;
            g_ring[wi & (G_RW - 1)] |= 1ULL << __builtin_ctzll(x);
            return;
        }
        need -= c;
        wi++;
        x = ~g_ring[wi & (G_RW - 1)];
    }
}

static void g_process_word(void)
{
    uint64_t base = g_W << 6;
    if (base >= g_hi) g_segment(base);
    uint64_t *r = &g_ring[g_W & (G_RW - 1)];
    unsigned from = 0;
    for (;;) {
        uint64_t x = (from >= 64) ? 0 : (~*r & (~0ULL << from));
        if (!x) break;
        unsigned bit = (unsigned)__builtin_ctzll(x);
        uint64_t v = base + bit;
        if (g_prev && v - g_prev - 1 > g_maxgap) {
            g_maxgap = v - g_prev - 1;
            if (g_nrec < G_MAXREC) {
                g_recgap[g_nrec] = g_maxgap;
                g_recend[g_nrec] = g_prev;
                g_nrec++;
            }
        }
        g_prev = v;
        uint32_t i = (uint32_t)(v - g_lo);
        unsigned tau = g_t[i];
        if ((uint64_t)g_prod[i] != v) tau *= 2;
        g_delete_after(v, tau);
        from = bit + 1;
    }
    *r = 0;
    g_W++;
}

seq_t a(idx_t n)
{
    if (!g_init) g_setup();
    for (;;) {
        for (size_t r = 0; r < g_nrec; r++)
            if (g_recgap[r] >= (uint64_t)n) return (seq_t)g_recend[r];
        size_t before = g_nrec;
        while (g_nrec == before) g_process_word();
    }
}
