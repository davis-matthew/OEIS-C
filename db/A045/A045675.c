/*
 * A045675  Number of 2n-bead balanced binary necklaces which are not
 *          equivalent to their reverse, complement or reversed complement.
 * https://oeis.org/A045675
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003239(n) - A128014(n) - A000013(n) - A011782(n) +
 *            2*A045674(n), a(0) = 0; A045674(n) = Sum_{h|n} (number of
 *            primitive 2h-bead antiperiodic necklaces with a reflection
 *            symmetry), computed by counting reflection-symmetric
 *            antiperiodic strings with Moebius inversion over odd divisors
 * Range:     u8 n <= 7, u16 n <= 11, u32 n <= 20, u64 n <= 36, u128 n <= 69,
 *            big any n
 * Validated: full, pass, 101 terms through n = 100 (2026-11-26)
 * Helpers:   binomial, mem, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/totient_u64.h"
#include "../utils/mem.h"
#include "../utils/binomial.h"

static int a003239_fixed(void)
{
	seq_t x = 1;
	int i;
	for (i = 0; i < 300; i++) x = (seq_t)(x * 2);
	return x == 0;
}

static seq_t A003239_a(idx_t n)
{
	if (n == 0) return 1;

	if (!a003239_fixed()) {
		seq_t c = 1, sum = 0;
		idx_t k;
		for (k = 1; k <= n; k++) {
			c = c * 2 * (seq_t)(2 * k - 1);
			c = c / (seq_t)k;
			if (n % k == 0)
				sum += c * (seq_t)totient_u64((uint64_t)(n / k));
		}
		return sum / ((seq_t)n * 2);
	}

	if (n > 200) return 0;

	{
		idx_t rows = 2 * n;
		seq_t *Pq = mem_new(seq_t, (size_t)(rows + 1));
		uint64_t *Pr = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(rows + 1));
		seq_t Q = 0;
		uint64_t R = 0;
		idx_t m, j;
		for (j = 0; j <= rows; j++) { Pq[j] = 0; Pr[j] = 0; }
		Pq[0] = (seq_t)(1 / n);
		Pr[0] = 1 % n;
		for (m = 1; m < rows; m++) {
			for (j = m; j >= 1; j--) {
				uint64_t r = Pr[j] + Pr[j - 1];
				seq_t q = Pq[j] + Pq[j - 1];
				if (r >= n) { r -= n; q += 1; }
				Pq[j] = q;
				Pr[j] = r;
			}
			if (m % 2 == 1) {
				idx_t d = (m + 1) / 2;
				if (n % d == 0) {
					uint64_t ph = totient_u64((uint64_t)(n / d));
					seq_t q = Pq[d];
					uint64_t rr = Pr[d] * ph;
					q *= (seq_t)ph;
					q += (seq_t)(rr / n);
					Q += q;
					R += rr % n;
				}
			}
		}
		Q += (seq_t)(R / n);
		mem_free(Pq);
		free(Pr);
		return Q;
	}
}

static seq_t A128014_a(idx_t n)
{
	idx_t k = n >> 1;
	return binomial(k << 1, k);
}

static seq_t A000013_a(idx_t n)
{
	uint64_t N, d, rsum;
	seq_t total;

	if (n == 0)
		return (seq_t)1;

	N = 2 * (uint64_t)n;
	total = 0;
	rsum = 0;

	for (d = 1; d <= (uint64_t)n; d++) {
		uint64_t c, m, i, r;
		seq_t q;
		if ((uint64_t)n % d != 0)
			continue;
		c = totient_u64(2 * d);
		m = (uint64_t)n / d;
		q = (seq_t)(c / N);
		r = c % N;
		for (i = 0; i < m; i++) {
			q += q;
			r <<= 1;
			if (r >= N) {
				r -= N;
				q += 1;
			}
		}
		total += q;
		rsum += r;
	}
	total += (seq_t)(rsum / N);
	return total;
}

static seq_t A011782_a(idx_t n)
{
	seq_t value = (seq_t)1;
	idx_t i;
	if (n == 0) return (seq_t)1;
	for (i = 1; i < n; ++i) value = value * (seq_t)2;
	return value;
}

/* Moebius function of a small integer */
static int a045675_mu(int m)
{
	int r = 1, p;
	for (p = 2; p * p <= m; p++) {
		if (m % p == 0) {
			m /= p;
			if (m % p == 0) return 0;
			r = -r;
		}
	}
	if (m > 1) r = -r;
	return r;
}

/* number of strings w of length 2d with w[i+d] = 1 - w[i] and w[s-i] = w[i] (indices mod 2d) */
static seq_t a045675_F(int s, int d)
{
	int L = 2 * d, i, c = 0, k;
	int *col = (int *)malloc(sizeof(int) * (size_t)L);
	int *stk = (int *)malloc(sizeof(int) * (size_t)L);
	int ok = 1;
	seq_t r = 1;
	for (i = 0; i < L; i++) col[i] = -1;
	for (i = 0; i < L && ok; i++) {
		int sp;
		if (col[i] >= 0) continue;
		c++;
		col[i] = 0;
		sp = 0;
		stk[sp++] = i;
		while (sp > 0 && ok) {
			int u = stk[--sp];
			int v1 = (u + d) % L;
			int v2 = ((s - u) % L + L) % L;
			if (col[v1] < 0) { col[v1] = 1 - col[u]; stk[sp++] = v1; }
			else if (col[v1] != 1 - col[u]) ok = 0;
			if (col[v2] < 0) { col[v2] = col[u]; stk[sp++] = v2; }
			else if (col[v2] != col[u]) ok = 0;
		}
	}
	free(col);
	free(stk);
	if (!ok) return 0;
	for (k = 0; k < c; k++) r = r * 2;
	return r;
}

static seq_t a045675_x(int n)
{
	seq_t x = 0;
	int h;
	for (h = 1; h <= n; h++) {
		seq_t pos = 0, neg = 0;
		int s;
		if (n % h != 0) continue;
		for (s = 0; s < 2 * h; s++) {
			int d;
			for (d = 1; d <= h; d++) {
				int m, mu;
				if (h % d != 0) continue;
				m = h / d;
				if (m % 2 == 0) continue;
				mu = a045675_mu(m);
				if (mu == 0) continue;
				if (mu > 0) pos += a045675_F(s % (2 * d), d);
				else neg += a045675_F(s % (2 * d), d);
			}
		}
		x += (pos - neg) / (seq_t)(2 * h);
	}
	return x;
}

seq_t a(idx_t n)
{
	seq_t res, sub;
	if (n == 0) return (seq_t)0;
	res = A003239_a(n) + (seq_t)2 * a045675_x((int)n);
	sub = A128014_a(n) + A000013_a(n) + A011782_a(n);
	return res - sub;
}
