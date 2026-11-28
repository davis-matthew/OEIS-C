/*
 * A366891  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A365425(i) = A365425(j), A206787(A163511(i)) =
 *          A206787(A163511(j)) and A336651(A163511(n)) = A336651(A163511(j))
 *          for all i, j >= 0.
 * https://oeis.org/A366891
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the triple
 *            [A365425(n), A206787(A163511(n)), A336651(A163511(n))]; a(n) =
 *            a(2n) = a(A000265(n)). Computed by hashing the triple for each
 *            odd m <= odd part of n from the binary gaps of m, then taking
 *            the rank of first occurrence
 * Range:     u8 n <= 524, u16 n <= 25844, u32 n <= 25804, u64 n <= 25682,
 *            u128 n <= 25646, big n <= 26390
 * Validated: full, timeout, 26391 terms through n = 26390 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static void A366891_triple(uint64_t m, uint64_t out[3])
{
    static uint64_t pr[70];
    static int pc = 0;
    if (pc == 0) {
        for (uint64_t c = 2; pc < 70; c++) {
            int ok = 1;
            for (int k = 0; k < pc; k++) {
                if (pr[k] * pr[k] > c) break;
                if (c % pr[k] == 0) { ok = 0; break; }
            }
            if (ok) pr[pc++] = c;
        }
    }
    uint64_t ex[70];
    int r = 0;
    uint64_t prev = 0, cur = 0, t = m;
    while (t) {
        cur++;
        if (t & 1) {
            r++;
            ex[r] = cur - prev - 1;
            prev = cur;
        }
        t >>= 1;
    }
    if (r >= 1) ex[r] += 1;

    uint64_t v[70];
    int cnt = 0;
    uint64_t h2 = 1, h3 = 1;
    for (int i = 2; i <= r; i++) {
        if (ex[i] > 0) {
            v[cnt++] = ex[i];
            h2 *= (pr[i - 1] + 1);
            for (uint64_t e = 1; e < ex[i]; e++) h3 *= pr[i - 1];
        }
    }
    for (int i = 0; i < cnt; i++)
        for (int j = i + 1; j < cnt; j++)
            if (v[i] < v[j]) { uint64_t x = v[i]; v[i] = v[j]; v[j] = x; }
    uint64_t h1 = 1469598103934665603ULL;
    for (int i = 0; i < cnt; i++) {
        h1 ^= v[i] + 0x9e3779b97f4a7c15ULL;
        h1 *= 1099511628211ULL;
    }
    out[0] = h1; out[1] = h2; out[2] = h3;
}

seq_t a(idx_t n)
{
    uint64_t o = (uint64_t)n;
    if (o == 0) return (seq_t)1;
    while ((o & 1) == 0) o >>= 1;

    uint64_t total = (o + 1) / 2;
    uint64_t *list = (uint64_t *)malloc((size_t)(total * 3) * sizeof(uint64_t));
    uint64_t k = 0;
    uint64_t result = 0;
    for (uint64_t m = 1; m <= o; m += 2) {
        uint64_t tr[3];
        A366891_triple(m, tr);
        uint64_t found = 0;
        uint64_t idx = 0;
        for (uint64_t i = 0; i < k; i++) {
            if (list[3 * i] == tr[0] && list[3 * i + 1] == tr[1] && list[3 * i + 2] == tr[2]) {
                found = 1; idx = i; break;
            }
        }
        if (!found) {
            list[3 * k] = tr[0]; list[3 * k + 1] = tr[1]; list[3 * k + 2] = tr[2];
            idx = k;
            k++;
        }
        if (m == o) result = idx + 1;
    }
    free(list);
    return (seq_t)result;
}
