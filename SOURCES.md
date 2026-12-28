# Sources and provenance

- Xu, [Upper bounds for random common subsequences from local letter repetitions](https://github.com/kryptonite309/lcs-block-bounds/blob/4b9028cb584df88da88f737da1a1ac43468fd8d2/block-bounds.pdf). Theorem 1.3, equation (8), Theorem 5.1 and Lemma 7.1. PDF SHA-256 ff067529a984bfd82a338fee8c03114743717d7143a23654ef8768db364cddf3.
- [Earlier twelve-letter certificate for 31 to 33](https://github.com/SonnyChecksIn/chvatal-sankoff-31b-buffer12-q31-33/tree/a6ab59ea5e03638c7e485626f1fb32a2a2d210a2). The three local-law files are reused. The earlier potential files are unnecessary. Their three rate numerators at scale 10^14 were 17088292952869, 16816478970678 and 16552876673496, respectively.
- [Catalogue page](https://github.com/teorth/optimizationproblems/blob/main/constants/31b.md) and [auxiliary table proposal](https://github.com/teorth/optimizationproblems/pull/1618).

New laws for 28, 29, 30 and 40 were found separately by minimizing the mean bit count over the linear inequalities of (19) with unit total mass. Numerical discovery used a dual simplex solver, rounding at 2^45 and adding a common nonnegative integer to the entries as needed. Only the supplied integers enter the proof. The included replay is independent of any optimizer or its stopping rule.
