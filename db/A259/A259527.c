/*
 * A259527  a(n) gives the number of sequences n = b_1 < b_2 < ... < b_t =
 *          A006255(n) such that b_1*b_2*...*b_t is a perfect square.
 * https://oeis.org/A259527
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2^(m-n-1-r), where m = A006255(n) and r = GF(2)-rank of
 *            the parity vectors of n+1..m-1 (a(n)=1 if n is a square); found
 *            by search
 * Range:     u8 n <= 22, u16 n <= 36, u32 n <= 66, u64 n <= 112,
 *            u128 n <= 210, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static int A259527_reduce_vec(uint64_t *v, uint64_t **basis, int W) {
    int w = W - 1;
    while (w >= 0) {
        if (!v[w]) { w--; continue; }
        int b = 63 - __builtin_clzll(v[w]);
        int h = w * 64 + b;
        if (!basis[h]) return h;
        {
            uint64_t *bv = basis[h];
            int i;
            for (i = 0; i <= w; i++) v[i] ^= bv[i];
        }
    }
    return -1;
}

static void A259527_set_vec(uint64_t x, const uint32_t *spf, const int *pidx, uint64_t *v, int W) {
    memset(v, 0, (size_t)W * sizeof(uint64_t));
    while (x > 1) {
        uint32_t p = spf[x];
        int e = 0;
        while (x % p == 0) { x /= p; e++; }
        if (e & 1) {
            int k = pidx[p];
            v[k >> 6] ^= (uint64_t)1 << (k & 63);
        }
    }
}

seq_t a(idx_t n_idx) {
    uint64_t n = (uint64_t)n_idx;
    uint64_t L, i, j, m, found = 0;
    uint32_t *spf;
    int *pidx;
    int P = 0, W, used = 0;
    uint64_t *vn, *vm, *t, *pool;
    uint64_t **basis;
    bool zero = true;
    int k;
    seq_t r = 1;
    uint64_t e, c;

    if (n <= 1) return (seq_t)1;
    L = 4 * n + 16;

    spf = (uint32_t *)calloc((size_t)(L + 1), sizeof(uint32_t));
    pidx = (int *)calloc((size_t)(L + 1), sizeof(int));
    for (i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            pidx[i] = P++;
            for (j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    W = (P + 63) / 64;

    vn = (uint64_t *)malloc((size_t)W * sizeof(uint64_t));
    vm = (uint64_t *)malloc((size_t)W * sizeof(uint64_t));
    t = (uint64_t *)malloc((size_t)W * sizeof(uint64_t));
    pool = (uint64_t *)malloc((size_t)P * (size_t)W * sizeof(uint64_t));
    basis = (uint64_t **)calloc((size_t)P, sizeof(uint64_t *));

    A259527_set_vec(n, spf, pidx, vn, W);
    for (k = 0; k < W; k++) if (vn[k]) { zero = false; break; }

    if (!zero) {
        for (m = n + 1; m <= L; m++) {
            int h;
            A259527_set_vec(m, spf, pidx, vm, W);
            for (k = 0; k < W; k++) t[k] = vn[k] ^ vm[k];
            if (A259527_reduce_vec(t, basis, W) < 0) { found = m; break; }
            h = A259527_reduce_vec(vm, basis, W);
            if (h >= 0) {
                uint64_t *slot = pool + (size_t)used * (size_t)W;
                memcpy(slot, vm, (size_t)W * sizeof(uint64_t));
                basis[h] = slot;
                used++;
            }
        }
    }

    free(spf); free(pidx); free(vn); free(vm); free(t); free(pool); free(basis);

    if (zero || found == 0) return (seq_t)1;
    c = found - n - 1;
    e = c - (uint64_t)used;
    for (; e > 0; e--) r = r * 2;
    return r;
}
