/*
 * A174667  Triangle read by rows: T(n, k) = A154692(n, k) - A154692(n, 0) +
 *          1.
 * https://oeis.org/A174667
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, less
 * Formula:   T(n,k) = (2^(n-k)*3^k + 2^k*3^(n-k))*C(n,k) - (2^n + 3^n) + 1,
 *            read by rows; a(n) = T(row, k)
 * Range:     u8 n <= 11, u16 n <= 37, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t T174667_binom(idx_t n, idx_t k) {
    if (k > n - k) k = n - k;
    seq_t res = (seq_t)1;
    for (idx_t i = (idx_t)1; i <= k; i++) {
        res = res * (seq_t)(n - k + i) / (seq_t)i;
    }
    return res;
}

static seq_t T174667_pow(seq_t base, idx_t e) {
    seq_t res = (seq_t)1;
    for (idx_t i = (idx_t)0; i < e; i++) res *= base;
    return res;
}

seq_t a(idx_t n) {
    idx_t r = (idx_t)0;
    while ((r + (idx_t)1) * (r + (idx_t)2) / (idx_t)2 <= n) r++;
    idx_t k = n - r * (r + (idx_t)1) / (idx_t)2;

    seq_t bin = T174667_binom(r, k);
    seq_t t1 = T174667_pow((seq_t)2, r - k) * T174667_pow((seq_t)3, k);
    seq_t t2 = T174667_pow((seq_t)2, k) * T174667_pow((seq_t)3, r - k);
    seq_t val = (t1 + t2) * bin;
    seq_t base = T174667_pow((seq_t)2, r) + T174667_pow((seq_t)3, r);
    return val - base + (seq_t)1;
}
