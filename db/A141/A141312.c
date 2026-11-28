/*
 * A141312  Inverse Euler transform of A003480.
 * https://oeis.org/A141312
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   inverse Euler transform of A003480 (b(0)=1, b(1)=2, b(2)=7, b(n)
 *            = 4*b(n-1) - 2*b(n-2)): with Q_m(x) = Prod_{k=1..m}
 *            (1-x^k)^(-a(k)), a(n) = b(n) - [x^n] Q_{n-1}(x), a(0) = 1
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 20, u64 n <= 39, u128 n <= 75,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static bool A141312_is_small_prime(size_t p)
{
	if (p < 2) return false;
	for (size_t d = 2; d * d <= p; d++)
		if (p % d == 0) return false;
	return true;
}

/* C(A+j-1, j) computed by cancelling j! against the consecutive factors,
   so no division of a wrapped product is ever needed */
static seq_t A141312_multichoose_slow(seq_t A, size_t j)
{
	seq_t *t = mem_new(seq_t, j);
	for (size_t i = 0; i < j; i++)
		t[i] = A + (seq_t)i;
	for (size_t p = 2; p <= j; p++) {
		if (!A141312_is_small_prime(p)) continue;
		size_t e = 0;
		for (size_t q = p; q <= j; q *= p) {
			e += j / q;
			if (q > j / p) break;
		}
		for (size_t i = 0; i < j && e > 0; i++) {
			while (e > 0 && t[i] % (seq_t)p == (seq_t)0) {
				t[i] /= (seq_t)p;
				e--;
			}
		}
	}
	seq_t r = (seq_t)1;
	for (size_t i = 0; i < j; i++)
		r *= t[i];
	mem_free(t);
	return r;
}

seq_t a(idx_t n)
{
	if (n == 0) return (seq_t)1;
	size_t N = (size_t)n;
	seq_t *b = mem_new(seq_t, N + 1);
	seq_t *Q = mem_new(seq_t, N + 1);
	seq_t *mc = mem_new(seq_t, N + 1);

	b[0] = (seq_t)1;
	if (N >= 1) b[1] = (seq_t)2;
	if (N >= 2) b[2] = (seq_t)7;
	for (size_t i = 3; i <= N; i++)
		b[i] = (seq_t)4 * b[i - 1] - (seq_t)2 * b[i - 2];

	Q[0] = (seq_t)1;
	for (size_t m = 1; m < N; m++) {
		seq_t A = b[m] - Q[m];
		size_t L = N / m;
		mc[0] = (seq_t)1;
		bool ovf = false;
		for (size_t j = 1; j <= L; j++) {
			if (!ovf) {
				seq_t x = mc[j - 1];
				seq_t y = A + (seq_t)(j - 1);
				seq_t pr = x * y;
				if (y != (seq_t)0 && pr / y != x)
					ovf = true;
				else
					mc[j] = pr / (seq_t)j;
			}
			if (ovf)
				mc[j] = A141312_multichoose_slow(A, j);
		}
		for (size_t k = N; k >= m; k--) {
			seq_t s = (seq_t)0;
			for (size_t j = 1; j * m <= k; j++)
				s += mc[j] * Q[k - j * m];
			Q[k] += s;
			if (k == m) break;
		}
	}

	seq_t result = b[N] - Q[N];
	mem_free(b);
	mem_free(Q);
	mem_free(mc);
	return result;
}
