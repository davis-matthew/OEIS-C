/*
 * A139211  Partial sums of A003325.
 * https://oeis.org/A139211
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{k=1..n} A003325(k), where A003325 lists the numbers
 *            that are the sum of 2 positive cubes (computed by search, sort
 *            and dedupe)
 * Range:     u8 n <= 7, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static int A139211_cmp(const void *p, const void *q) {
	uint64_t x = *(const uint64_t *)p, y = *(const uint64_t *)q;
	return (x > y) - (x < y);
}

static uint64_t *A139211_tab = NULL;
static idx_t A139211_cnt = 0;

static void A139211_build(uint64_t X) {
	uint64_t B = 1, i, j, cap = 0, cnt = 0;
	uint64_t *v;
	while ((B + 1) * (B + 1) * (B + 1) < X) B++;
	for (i = 1; i <= B; i++) {
		uint64_t i3 = i * i * i;
		if (2 * i3 > X) break;
		for (j = i; j <= B; j++) {
			if (i3 + j * j * j > X) break;
			cap++;
		}
	}
	v = (uint64_t *)malloc((cap + 1) * sizeof(uint64_t));
	for (i = 1; i <= B; i++) {
		uint64_t i3 = i * i * i;
		if (2 * i3 > X) break;
		for (j = i; j <= B; j++) {
			uint64_t s = i3 + j * j * j;
			if (s > X) break;
			v[cnt++] = s;
		}
	}
	qsort(v, (size_t)cnt, sizeof(uint64_t), A139211_cmp);
	{
		uint64_t u = 0;
		for (i = 0; i < cnt; i++)
			if (u == 0 || v[i] != v[u - 1]) v[u++] = v[i];
		cnt = u;
	}
	free(A139211_tab);
	A139211_tab = v;
	A139211_cnt = (idx_t)cnt;
}

seq_t a(idx_t n) {
	seq_t s = 0;
	idx_t k;
	if (n == 0) return 0;
	if (n > A139211_cnt) {
		uint64_t X = 1024;
		while (X < (uint64_t)n * 16) X *= 2;
		for (;;) {
			A139211_build(X);
			if (A139211_cnt >= n) break;
			X *= 4;
		}
	}
	for (k = 0; k < n; k++) s += (seq_t)A139211_tab[k];
	return s;
}
