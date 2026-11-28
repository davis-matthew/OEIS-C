/*
 * A207322  a(n) = Sum{k=0..n} (-1)^k*A002893(k).
 * https://oeis.org/A207322
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} (-1)^k*A002893(k) with the k=0 term omitted
 *            (a(0)=0, a(1)=-3, matching the listed data), where A002893(k) =
 *            Sum_{j=0..k} binomial(k,j)^2*binomial(2j,j); for k>60 uses
 *            (k+1)^2*A(k+1) = (10k^2+10k+3)*A(k) - 9k^2*A(k-1)
 * Range:     i8 n <= 3, i16 n <= 6, i32 n <= 11, i64 n <= 21, i128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A002893_binom(idx_t n, idx_t k) {
	if (k > n) return 0;
	if (k == 0) return 1;
	if (k > n - k) k = n - k;
	seq_t result = 1;
	for (idx_t i = 1; i <= k; i++) {
		result = result * (seq_t)(n - i + 1) / (seq_t)i;
	}
	return result;
}

static seq_t A002893_direct(idx_t n) {
	seq_t sum = 0;
	for (idx_t k = 0; k <= n; k++) {
		seq_t b = A002893_binom(n, k);
		seq_t c = A002893_binom(2 * k, k);
		sum = sum + b * b * c;
	}
	return sum;
}

seq_t a(idx_t n) {
	const idx_t K0 = 60;
	seq_t total = 0;
	seq_t prev = 0, cur = 0;
	for (idx_t k = 1; k <= n; k++) {
		seq_t v;
		if (k <= K0) {
			v = A002893_direct(k);
			if (k == K0) {
				prev = A002893_direct(k - 1);
			}
		} else {
			seq_t m = (seq_t)(k - 1);
			seq_t num = (10 * m * m + 10 * m + 3) * cur - 9 * m * m * prev;
			v = num / (seq_t)(k * k);
			/* recurrence index: cur = A(k-1), prev = A(k-2) */
		}
		if (k >= K0) {
			prev = cur;
			cur = v;
			if (k == K0) {
				prev = A002893_direct(k - 1);
			}
		}
		if (k & 1) total = total - v;
		else total = total + v;
	}
	return total;
}
