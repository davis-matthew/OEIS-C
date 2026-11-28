/*
 * A296498  Decimal expansion of limiting power-ratio for A294541; see
 *          Comments.
 * https://oeis.org/A296498
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, cons
 * Formula:   a(n) = n-th digit of c = lim_{k->oo} A294541(k)/phi^k,
 *            phi=(1+sqrt(5))/2, where
 *            A294541(k)=A294541(k-1)+A294541(k-2)+b(k-1), A294541(0)=1,
 *            A294541(1)=2, b(0)=3, and b is the increasing complement of
 *            A294541. Computed in base-1e9 fixed point via A_k = A_{k-1}/phi
 *            + A_{k-2}/phi^2 + b(k-1)/phi^k
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define C296498_B 1000000000u

static uint8_t *c296498_dig = NULL;
static size_t c296498_have = 0;

static void c296498_mul(uint32_t *res, const uint32_t *x, const uint32_t *y, size_t K, size_t L) {
    uint64_t *tmp = (uint64_t *)calloc(2 * K + 2, sizeof(uint64_t));
    for (size_t i = 0; i < K; i++) {
        uint64_t carry = 0;
        for (size_t j = 0; j < K; j++) {
            uint64_t cur = tmp[i + j] + (uint64_t)x[i] * y[j] + carry;
            tmp[i + j] = cur % C296498_B;
            carry = cur / C296498_B;
        }
        tmp[i + K] = carry;
    }
    for (size_t k = 0; k < K; k++) res[k] = (uint32_t)tmp[k + L];
    free(tmp);
}

static void c296498_add(uint32_t *res, const uint32_t *x, const uint32_t *y, size_t K) {
    uint32_t carry = 0;
    for (size_t i = 0; i < K; i++) {
        uint32_t s = x[i] + y[i] + carry;
        if (s >= C296498_B) { s -= C296498_B; carry = 1; } else carry = 0;
        res[i] = s;
    }
}

static void c296498_smul(uint32_t *res, const uint32_t *x, uint32_t m, size_t K) {
    uint64_t carry = 0;
    for (size_t i = 0; i < K; i++) {
        uint64_t v = (uint64_t)x[i] * m + carry;
        res[i] = (uint32_t)(v % C296498_B);
        carry = v / C296498_B;
    }
}

static void c296498_compute(size_t M) {
    size_t L = (M + 30) / 9 + 2;
    size_t K = L + 1;
    size_t N = 5 * (M + 20) + 20;
    const uint64_t LIM = (uint64_t)1 << 20;

    uint32_t *inv = (uint32_t *)calloc(K, sizeof(uint32_t));
    uint32_t *sq = (uint32_t *)calloc(K, sizeof(uint32_t));
    uint32_t *s = (uint32_t *)calloc(K, sizeof(uint32_t));
    uint32_t *A0 = (uint32_t *)calloc(K, sizeof(uint32_t));
    uint32_t *A1 = (uint32_t *)calloc(K, sizeof(uint32_t));
    uint32_t *An = (uint32_t *)calloc(K, sizeof(uint32_t));
    uint32_t *W = (uint32_t *)calloc(K, sizeof(uint32_t));
    uint32_t *T = (uint32_t *)calloc(K, sizeof(uint32_t));
    uint32_t *U = (uint32_t *)calloc(K, sizeof(uint32_t));

    /* inv = 1/phi: largest x with x^2 + x <= 1, found limb by limb */
    for (size_t li = L; li > 0; li--) {
        size_t limb = li - 1;
        uint32_t lo = 0, hi = C296498_B - 1;
        while (lo < hi) {
            uint32_t mid = lo + (hi - lo + 1) / 2;
            inv[limb] = mid;
            c296498_mul(sq, inv, inv, K, L);
            c296498_add(s, sq, inv, K);
            /* compare s <= 1 */
            int le = 1;
            if (s[L] > 1) le = 0;
            else if (s[L] == 1) {
                for (size_t i = 0; i < L; i++) if (s[i]) { le = 0; break; }
            }
            if (le) lo = mid; else hi = mid - 1;
        }
        inv[limb] = lo;
    }

    uint8_t *mark = (uint8_t *)calloc((size_t)LIM + 2, 1);
    mark[1] = 1; mark[2] = 1;
    uint64_t pa0 = 1, pa1 = 2;
    int track = 1;
    uint64_t cand = 4;

    A0[L] = 1;
    c296498_smul(A1, inv, 2, K);
    memcpy(W, inv, K * sizeof(uint32_t));   /* phi^-1 */

    for (size_t n = 2; n <= N; n++) {
        while (cand <= LIM && mark[cand]) cand++;
        uint64_t b = cand;
        cand++;
        if (track) {
            uint64_t an = pa1 + pa0 + b;
            if (an > LIM) track = 0;
            else mark[an] = 1;
            pa0 = pa1; pa1 = an;
        }
        c296498_mul(T, inv, A0, K, L);
        c296498_add(T, T, A1, K);
        c296498_smul(U, W, (uint32_t)b, K);
        c296498_add(T, T, U, K);
        c296498_mul(An, inv, T, K, L);
        c296498_mul(U, W, inv, K, L);
        memcpy(W, U, K * sizeof(uint32_t));
        memcpy(A0, A1, K * sizeof(uint32_t));
        memcpy(A1, An, K * sizeof(uint32_t));
    }

    uint8_t *out = (uint8_t *)malloc(M);
    out[0] = (uint8_t)(A1[L] % 10);
    for (size_t k = 1; k < M; k++) {
        size_t limb = L - 1 - (k - 1) / 9;
        size_t d = (k - 1) % 9;
        uint32_t p = 1;
        for (size_t q = 0; q < 8 - d; q++) p *= 10;
        out[k] = (uint8_t)((A1[limb] / p) % 10);
    }

    free(inv); free(sq); free(s); free(A0); free(A1); free(An);
    free(W); free(T); free(U); free(mark);
    free(c296498_dig);
    c296498_dig = out;
    c296498_have = M;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if ((size_t)n > c296498_have) {
        size_t M = c296498_have * 2;
        if (M < (size_t)n + 10) M = (size_t)n + 10;
        if (M < 64) M = 64;
        c296498_compute(M);
    }
    return (seq_t)c296498_dig[n - 1];
}
