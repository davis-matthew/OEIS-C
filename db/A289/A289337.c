/*
 * A289337  Composite numbers (pseudoprimes) n, that are not Carmichael
 *          numbers, such that A000670(n-1) == 0 (mod n).
 * https://oeis.org/A289337
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th composite non-Carmichael m with A000670(m-1) == 0
 *            (mod m); found by search. Uses Good's periodicity A000670(k+p-1)
 *            == A000670(k) (mod p), k>=1, to pre-filter by prime factors
 * Range:     u8 n <= 2, u16 n <= 9, u32 n <= 9, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A289337_fub_mod(uint64_t m, uint64_t mod) {
    uint64_t *A = (uint64_t *)malloc((m + 1) * sizeof(uint64_t));
    uint64_t *C = (uint64_t *)malloc((m + 1) * sizeof(uint64_t));
    uint64_t i, k, res;
    A[0] = 1 % mod;
    C[0] = 1 % mod;
    for (i = 1; i <= m; i++) {
        uint64_t s = 0;
        C[i] = 0;
        for (k = i; k >= 1; k--) {
            uint64_t t = C[k] + C[k - 1];
            if (t >= mod) t -= mod;
            C[k] = t;
        }
        for (k = 1; k <= i; k++) {
            s = (s + (uint64_t)(((unsigned __int128)C[k] * A[i - k]) % mod)) % mod;
        }
        A[i] = s;
    }
    res = A[m];
    free(A);
    free(C);
    return res;
}

/* does the term m satisfy the definition? m odd, composite */
static bool A289337_ok(uint64_t m) {
    uint64_t ps[24];
    int ex[24];
    int cnt = 0;
    uint64_t x = m, p;
    int i;
    for (p = 3; p * p <= x; p += 2) {
        if (x % p == 0) {
            int e = 0;
            while (x % p == 0) { x /= p; e++; }
            ps[cnt] = p; ex[cnt] = e; cnt++;
        }
    }
    if (x > 1) { ps[cnt] = x; ex[cnt] = 1; cnt++; }
    if (cnt == 1 && ex[0] == 1) return false; /* prime */

    /* Carmichael? squarefree, composite, p-1 | m-1 */
    {
        bool carm = true;
        for (i = 0; i < cnt; i++) {
            if (ex[i] > 1 || (m - 1) % (ps[i] - 1) != 0) { carm = false; break; }
        }
        if (carm) return false;
    }

    /* necessary conditions mod each prime factor, largest first */
    for (i = cnt - 1; i >= 0; i--) {
        uint64_t q = ps[i];
        uint64_t r = m / q;
        uint64_t j1 = r - 1;
        uint64_t j2 = (m - 2) % (q - 1) + 1;
        uint64_t j = j1 < j2 ? j1 : j2;
        if (A289337_fub_mod(j, q) != 0) return false;
    }
    return A289337_fub_mod(m - 1, m) == 0;
}

seq_t a(idx_t n) {
    static uint64_t *terms = NULL;
    static idx_t have = 0, cap = 0;
    static uint64_t next = 3;
    while (have < n) {
        if (next % 2 == 1 && A289337_ok(next)) {
            if (have >= cap) {
                idx_t nc = cap ? cap * 2 : 64;
                uint64_t *nt = (uint64_t *)malloc(nc * sizeof(uint64_t));
                idx_t t;
                for (t = 0; t < have; t++) nt[t] = terms[t];
                if (terms) free(terms);
                terms = nt;
                cap = nc;
            }
            terms[have++] = next;
        }
        next += 2;
    }
    return (seq_t)terms[n - 1];
}
