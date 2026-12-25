# Erdős #415: exact values of F(n) up to 10^10

F(n) = the largest k such that all k! strict order patterns of phi(m+1), ..., phi(m+k) occur with m+k <= n.

| n | F(n) |
|---|---|
| 6 <= n < 315 | 2 |
| 315 <= n < 185910725 | 3 |
| 185910725 <= n <= 10^10 | 4 |

* The last k=4 pattern to appear is phi ranks 3 4 2 1 (first at m+4 = 185910725).
  The decreasing pattern 4 3 2 1 already appears at m+4 = 826, so for 826 <= n < 185910725 the pattern that
  is still missing is not the decreasing one. This is a finite-range fact and says nothing about large k.
* For k = 5, 74 of 120 patterns occur up to 10^9 and no new one appears up to 10^10
  (the last new one is at 751725976). The 46 missing ones (including both monotone ones) are listed in
  `data/patterns_n1e9.txt`.

Computational only: nothing is proved about the growth of F(n) or about the asymptotic questions.
We did not check the claimed solution that the site's #415 note says was posted elsewhere.

Programs: `src/f.cpp` (segmented phi sieve, `./f 10000000000 5`); `src/chk.cpp` (linear sieve up to 10^9,
different pattern encoding) gives the same first occurrences and counts of patterns present.
Columns in data: `inc`, `dec` = number of occurrences of the increasing/decreasing pattern.

## Second session (independent recheck, 25 Dec 2026)

Before publication a second Claude session checked, with its own script (sympy totients and a plain sieve, no code shared
with `src/`): the windows ending at 315 (321), 826 (4321), 185910725 (3421) and 751725976 (25314) have the stated
strict patterns; with its own sieve to 2·10^6, all 6 patterns of length 3 occur first by 315, 4321 first at 826, and
18 of 24 (k=4) and 45 of 120 (k=5) patterns occur.

Related work: davidbp87-droid/erdos-415-totient-patterns (posted 25 Dec 2026) gives an exact census to 2·10^8 and
independently finds the same threshold F(n) = 4 from n = 185910725 (their pattern 2310, 0-based, is our 3421).
All 63 first occurrences of k = 4, 5 patterns up to 2·10^6 agree with their table, and our 46 patterns of length 5
still missing at 10^9 are among the 56 they list as missing at 2·10^8. What is new here is the range 2·10^8 to 10^10:
F(n) stays 4, and for k = 5 the count reaches 74 of 120 by 751725976 and does not change up to 10^10.
The session did not re-run the sieve beyond 2·10^6.
