/*
 * A359214  a(n) is the least k >= 0 such that A359194^k(A358668(n)) = n
 *          (where A359194^k denotes the k-th iterate of A359194).
 * https://oeis.org/A359214
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   search: walk the orbits of m = 0,1,2,... under A359194 (binary
 *            complement of 3*x, using multiword integers); the first m whose
 *            orbit reaches n is A358668(n), and a(n) is the number of steps
 *            it takes to get there
 * Range:     u8 n <= 75, u16 n <= 288, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>

static idx_t *a359214_lab = NULL;   /* A358668 label */
static idx_t *a359214_dist = NULL;  /* steps from label to index */
static idx_t a359214_N = 0;

static uint32_t *a359214_w = NULL;
static size_t a359214_cap = 0;

static void a359214_reserve(size_t need)
{
    if (need > a359214_cap) {
        size_t nc = a359214_cap ? a359214_cap : 16;
        while (nc < need) nc *= 2;
        a359214_w = (uint32_t *)realloc(a359214_w, nc * sizeof(uint32_t));
        a359214_cap = nc;
    }
}

/* x <- A359194(x) on a little-endian multiword integer of *len words */
static void a359214_step(size_t *len)
{
    size_t L = *len, i;
    uint32_t *w;
    if (L == 0) {
        a359214_reserve(1);
        a359214_w[0] = 1;
        *len = 1;
        return;
    }
    a359214_reserve(L + 1);
    w = a359214_w;
    {
        uint64_t carry = 0;
        for (i = 0; i < L; i++) {
            uint64_t t = (uint64_t)w[i] * 3u + carry;
            w[i] = (uint32_t)t;
            carry = t >> 32;
        }
        if (carry) w[L++] = (uint32_t)carry;
    }
    {
        uint32_t top = w[L - 1];
        int b = 0;
        uint32_t mask;
        while (b < 32 && (top >> b) != 0) b++;
        mask = (b == 32) ? 0xFFFFFFFFu : ((1u << b) - 1u);
        for (i = 0; i + 1 < L; i++) w[i] = ~w[i];
        w[L - 1] = (~top) & mask;
    }
    while (L > 0 && w[L - 1] == 0) L--;
    *len = L;
}

static void a359214_build(idx_t N)
{
    idx_t i, m;
    const idx_t NONE = (idx_t)~(idx_t)0;
    free(a359214_lab);
    free(a359214_dist);
    a359214_lab = (idx_t *)malloc((size_t)(N + 1) * sizeof(idx_t));
    a359214_dist = (idx_t *)malloc((size_t)(N + 1) * sizeof(idx_t));
    for (i = 0; i <= N; i++) { a359214_lab[i] = NONE; a359214_dist[i] = 0; }

    for (m = 0; m <= N; m++) {
        size_t len;
        idx_t steps = 0;
        a359214_reserve(2);
        a359214_w[0] = (uint32_t)(m & 0xFFFFFFFFu);
        a359214_w[1] = (uint32_t)(m >> 32);
        len = 2;
        while (len > 0 && a359214_w[len - 1] == 0) len--;
        for (;;) {
            if (len <= 2) {
                uint64_t v = 0;
                if (len >= 1) v = a359214_w[0];
                if (len == 2) v |= (uint64_t)a359214_w[1] << 32;
                if (v <= (uint64_t)N) {
                    if (a359214_lab[v] != NONE) break;
                    a359214_lab[v] = m;
                    a359214_dist[v] = steps;
                }
            }
            if (steps > 20000000u) break;   /* safety guard */
            a359214_step(&len);
            steps++;
        }
    }
    a359214_N = N;
}

seq_t a(idx_t n)
{
    if (!a359214_lab || n > a359214_N) {
        idx_t N = n < 1024 ? 1024 : n;
        if (a359214_lab && N < 2 * a359214_N) N = 2 * a359214_N;
        a359214_build(N);
    }
    if (a359214_lab[n] == (idx_t)~(idx_t)0) return (seq_t)0;
    return (seq_t)a359214_dist[n];
}
