/*
 * A366888  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A366887(i) = A366887(j) for all i, j >= 0.
 * https://oeis.org/A366888
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth sequence transform of A366887: a(n) = 1
 *            + (number of distinct values among A366887(0..k-1)), where k is
 *            the first index with A366887(k) = A366887(n); computed by
 *            scanning A366887 from 0
 * Range:     u8 n <= 116, u16 n <= 3948, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A366887_val(idx_t n)
{
    if (n == 0) return (seq_t)1;

    unsigned primes[64];
    int pc = 0;
    for (unsigned c = 2; pc < 64; c++) {
        int ok = 1;
        for (int j = 0; j < pc && primes[j] * primes[j] <= c; j++) {
            if (c % primes[j] == 0) { ok = 0; break; }
        }
        if (ok) primes[pc++] = c;
    }

    int flag[64];
    int cnt = 0;
    idx_t prev = 0, bitpos = 1, tmp = n;
    while (tmp) {
        if (tmp & 1) {
            flag[cnt++] = (bitpos - prev - 1) > 0;
            prev = bitpos;
        }
        bitpos++;
        tmp >>= 1;
    }
    flag[cnt - 1] = 1;

    seq_t result = 1;
    for (int i = 0; i < cnt; i++) {
        if (flag[i] && primes[i] != 2)
            result *= (seq_t)(primes[i] + 1);
    }
    return result;
}

static idx_t *rgs_res = 0;
static idx_t rgs_cnt = 0, rgs_cap = 0;
static seq_t *rgs_seen = 0;
static idx_t rgs_nseen = 0, rgs_scap = 0;

seq_t a(idx_t n)
{
    while (rgs_cnt <= n) {
        if (rgs_cnt == rgs_cap) {
            idx_t nc = rgs_cap ? rgs_cap * 2 : 1024;
            idx_t *np = (idx_t *)malloc(sizeof(idx_t) * (size_t)nc);
            for (idx_t i = 0; i < rgs_cnt; i++) np[i] = rgs_res[i];
            if (rgs_res) free(rgs_res);
            rgs_res = np;
            rgs_cap = nc;
        }
        seq_t v = A366887_val(rgs_cnt);
        idx_t found = rgs_nseen;
        for (idx_t j = 0; j < rgs_nseen; j++) {
            if (rgs_seen[j] == v) { found = j; break; }
        }
        if (found == rgs_nseen) {
            if (rgs_nseen == rgs_scap) {
                idx_t ns = rgs_scap ? rgs_scap * 2 : 256;
                seq_t *sp = mem_new(seq_t, (size_t)ns);
                for (idx_t i = 0; i < rgs_nseen; i++) sp[i] = rgs_seen[i];
                if (rgs_seen) mem_free(rgs_seen);
                rgs_seen = sp;
                rgs_scap = ns;
            }
            rgs_seen[rgs_nseen++] = v;
        }
        rgs_res[rgs_cnt++] = found + 1;
    }
    return (seq_t)rgs_res[n];
}
