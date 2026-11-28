/*
 * A262687  a(n) = index of first n in A262680; positions of records in
 *          A262680.
 * https://oeis.org/A262687
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = least m with A262680(m) = n, where A262680(m) is the
 *            number of nonzero squares on the trajectory m -> m - d(m) -> ...
 *            -> 0 (d = A000005). Search: linear sieve of d(k) up to a limit,
 *            then c(m) = c(m - d(m)) + [m is square], c(0) = 0; the limit
 *            doubles until the n-th record appears
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 12, u64 n <= 12, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static uint64_t rec_pos[256];
static size_t nrec = 0;
static uint64_t cur_limit = (uint64_t)1 << 16;

static int build(uint64_t L)
{
    uint16_t *d = (uint16_t *)calloc((size_t)(L + 1), sizeof(uint16_t));
    uint8_t *e = (uint8_t *)calloc((size_t)(L + 1), sizeof(uint8_t));
    size_t pcap = (size_t)(L / 8 + 1024);
    uint32_t *pr = (uint32_t *)malloc(pcap * sizeof(uint32_t));
    size_t np = 0;
    uint64_t i, m;
    if (!d || !e || !pr) {
        free(d); free(e); free(pr);
        return 0;
    }
    d[1] = 1;
    for (i = 2; i <= L; i++) {
        size_t j;
        if (d[i] == 0) {
            d[i] = 2;
            e[i] = 1;
            if (np < pcap) pr[np++] = (uint32_t)i;
        }
        for (j = 0; j < np; j++) {
            uint64_t p = pr[j];
            uint64_t ip = p * i;
            if (ip > L) break;
            if (i % p == 0) {
                e[ip] = (uint8_t)(e[i] + 1);
                d[ip] = (uint16_t)(d[i] / (e[i] + 1) * (e[i] + 2));
                break;
            } else {
                e[ip] = 1;
                d[ip] = (uint16_t)(d[i] * 2);
            }
        }
    }
    free(pr);

    /* reuse e as c: c(m) = c(m - d(m)) + [m square] */
    {
        uint64_t s = 1, sq = 1;
        size_t cnt = 0;
        e[0] = 0;
        rec_pos[cnt++] = 0;
        for (m = 1; m <= L; m++) {
            unsigned add = 0;
            unsigned v;
            if (m == sq) {
                add = 1;
                s++;
                sq = s * s;
            }
            v = (unsigned)e[m - d[m]] + add;
            e[m] = (uint8_t)v;
            if (v == cnt && cnt < 256) rec_pos[cnt++] = m;
        }
        nrec = cnt;
    }
    free(d);
    free(e);
    return 1;
}

seq_t a(idx_t n)
{
    while ((size_t)n >= nrec) {
        if (!build(cur_limit)) return (seq_t)0;
        if ((size_t)n < nrec) break;
        cur_limit *= 2;
    }
    return (seq_t)rec_pos[n];
}
