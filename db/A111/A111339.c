/*
 * A111339  Conjectured to be the numbers that do not appear in A006509.
 * https://oeis.org/A111339
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard
 * Formula:   a(n) = n-th positive integer never visited by Cald's sequence
 *            A006509 (a(1)=1; a(k+1)=a(k)-prime(k) if positive and new, else
 *            a(k)+prime(k) if new, else 0); computed by simulating 10^6 steps
 *            of A006509 and listing the unvisited values
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static unsigned char *k_seen = NULL;
static uint64_t k_cap = 0;
static uint64_t *k_list = NULL;
static uint64_t k_cnt = 0;
static bool k_ready = false;

static void k_ensure(uint64_t v) {
    if (v < k_cap) return;
    uint64_t nc = k_cap ? k_cap : 1024;
    while (nc <= v) nc *= 2;
    k_seen = (unsigned char *)realloc(k_seen, (size_t)nc);
    memset(k_seen + k_cap, 0, (size_t)(nc - k_cap));
    k_cap = nc;
}

static void k_build(void) {
    const uint64_t LIM = 16000000ULL;
    const uint64_t STEPS = 1000000ULL;
    unsigned char *comp = (unsigned char *)calloc((size_t)(LIM + 1), 1);
    uint64_t *pr = (uint64_t *)malloc((size_t)(STEPS + 10) * sizeof(uint64_t));
    uint64_t np = 0;
    for (uint64_t i = 2; i <= LIM && np < STEPS; i++) {
        if (!comp[i]) {
            pr[np++] = i;
            for (uint64_t j = i * i; j <= LIM; j += i) comp[j] = 1;
        }
    }
    free(comp);
    uint64_t cur = 1, maxv = 1;
    k_ensure(1);
    k_seen[1] = 1;
    for (uint64_t i = 0; i < np; i++) {
        uint64_t p = pr[i];
        uint64_t nx = 0;
        if (cur > p && !(cur - p < k_cap && k_seen[cur - p])) {
            nx = cur - p;
        } else {
            uint64_t t = cur + p;
            if (!(t < k_cap && k_seen[t])) nx = t;
        }
        if (nx) {
            k_ensure(nx);
            k_seen[nx] = 1;
            if (nx > maxv) maxv = nx;
        }
        cur = nx;
    }
    free(pr);
    /* only values up to a safe bound are trusted */
    uint64_t bound = maxv < 1000000ULL ? maxv : 1000000ULL;
    k_list = (uint64_t *)malloc((size_t)(bound + 1) * sizeof(uint64_t));
    for (uint64_t v = 1; v <= bound; v++)
        if (!k_seen[v]) k_list[k_cnt++] = v;
    k_ready = true;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    if (!k_ready) k_build();
    if ((uint64_t)n > k_cnt) return 0;
    return (seq_t)k_list[n - 1];
}
