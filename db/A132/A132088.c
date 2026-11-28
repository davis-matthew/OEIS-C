/*
 * A132088  Number of times record values occur in A132085.
 * https://oeis.org/A132088
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of times the n-th record value of A132085 occurs
 *            in A132085. Computed by enumerating all admissible partitions
 *            (chains with next part >= (part+1)^2) to tabulate A132085, then
 *            counting occurrences of each strict record value (doubling the
 *            range until stable)
 * Range:     u8 n <= 93, u16 n <= 93, u32 n <= 93, u64 n <= 93, u128 n <= 93,
 *            big any n
 * Validated: partial, pass, 93 terms through n = 93 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint64_t *rc_cnt;
static uint64_t rc_N;

static void rc_rec(uint64_t last, uint64_t sum) {
    uint64_t v = (last + 1) * (last + 1);
    for (; sum + v <= rc_N; v++) {
        rc_cnt[sum + v]++;
        rc_rec(v, sum + v);
    }
}

static uint64_t rc_have_N = 0;
static uint64_t *rc_occ = 0;   /* occurrences of k-th record (1-based) */
static uint64_t *rc_first = 0; /* first index of k-th record */
static uint64_t rc_nrec = 0;

static void rc_build(uint64_t N) {
    rc_N = N;
    rc_cnt = (uint64_t *)calloc(N + 2, sizeof(uint64_t));
    for (uint64_t p = 1; p <= N; p++) {
        rc_cnt[p]++;
        rc_rec(p, p);
    }
    uint64_t mx = 0;
    for (uint64_t i = 1; i <= N; i++) if (rc_cnt[i] > mx) mx = rc_cnt[i];
    uint64_t *freq = (uint64_t *)calloc(mx + 2, sizeof(uint64_t));
    for (uint64_t i = 1; i <= N; i++) freq[rc_cnt[i]]++;
    free(rc_occ);
    free(rc_first);
    rc_occ = (uint64_t *)calloc(mx + 2, sizeof(uint64_t));
    rc_first = (uint64_t *)calloc(mx + 2, sizeof(uint64_t));
    rc_nrec = 0;
    uint64_t best = 0;
    for (uint64_t i = 1; i <= N; i++) {
        if (rc_cnt[i] > best) {
            best = rc_cnt[i];
            rc_nrec++;
            rc_occ[rc_nrec] = freq[best];
            rc_first[rc_nrec] = i;
        }
    }
    free(freq);
    free(rc_cnt);
    rc_cnt = 0;
    rc_have_N = N;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    uint64_t k = (uint64_t)n;
    uint64_t N = rc_have_N ? rc_have_N : 1024;
    for (;;) {
        if (rc_have_N != N) rc_build(N);
        if (rc_nrec >= k + 1 && N >= 2 * rc_first[k + 1])
            return (seq_t)rc_occ[k];
        if (N >= ((uint64_t)1 << 26)) return (seq_t)rc_occ[k <= rc_nrec ? k : rc_nrec];
        N *= 2;
    }
}
