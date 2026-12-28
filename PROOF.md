# Upper bounds from a thirteen-letter buffer

Let $L_n$ be the LCS length of two independent length-$n$ words over a uniform alphabet of size $q$, and $\gamma_q=\lim E L_n/n$. The exact upper bounds and strictly outward decimals appear in RESULTS.md. Every row is unrefereed.

Use Xu, [Upper bounds for random common subsequences from local letter repetitions](https://github.com/kryptonite309/lcs-block-bounds/blob/4b9028cb584df88da88f737da1a1ac43468fd8d2/block-bounds.pdf), Theorem 5.1, Lemma 7.1 and equations (17) through (25), with the full range of thresholds in (19). The target word alone determines the partition. Extend lookahead from twelve to thirteen letters, keeping the maximum paid block length eight. Set $\lambda=L/32$.

| q | L | law family | local inequalities |
|---|---:|---|---:|
| 28 to 30 | $3q+54$ | all 5,295 canonical patterns of lengths 1 to 8 | 5,862,983 |
| 31 to 33 | $3q+54$ | 2,605 patterns, separately priced for each q | 2,419,783 |
| 34 to 36 | 153 | same 2,605 laws as q=33 | 2,419,783 |
| 37 to 44 | 174 | same 1,555 laws as q=40 | 1,075,783 |

The two smaller sets include all patterns through length seven, the 105 pair partitions of length eight, and all length-eight patterns with at least five or at least six distinct letters, respectively. There is no scaling of law weights between alphabets. The local test depends on L and the equality pattern only. Sharing laws at the same L therefore works for all these alphabets. Each alphabet still has its own continuation probabilities, potentials, actions, rate and proof checks. The 31 to 33 comparison holds the laws and L fixed across the buffer change. The result does not isolate the effect of lookahead from the changed numerical iteration.

## Local hypothesis of the cited theorem

For each candidate block $w$ of length $k$, index its law by binary strings $b$. Bit zero of a file index is the first position. For each binary vector $c$, write $B_i,C_i$ for the first $i$ bit sums of $b,c$ respectively. Include the zero prefix. Define
$$h=\max_i(B_i-C_i),\quad g=h+C_k-B_k,\quad
a=|\{w_i:1\le i\le k,\ B_{i-1}-C_i=h\}|.$$
The braces denote distinct letters. For each integer $e$ from 0 to $C_k$, check
$$\sum_{b:g\ge e}m_b(32a-L\mathbf1_{h>0})\le0.$$
Here $m_b$ are nonnegative integers with positive sum $M$. Define $N=\sum_b m_bB_k$. This is exactly the block test multiplied by 32, with $\lambda=L/32$. Theorem 5.1 then bounds the expected score against a **fixed** target partition by $\lambda n/q+\sum N/M$ over blocks. This is why looking ahead in the target is valid. The other random word is independent. No independence between the chosen blocks is required.

check.cpp scans the difference of prefix sums to identify the active indices. Subtract the next c bit first, mark an index when the difference equals the running maximum, then add the b bit. When a new maximum is reached all older marks must be discarded. Grouping contributions by g and taking reverse sums checks every threshold e. independent.cpp instead stores explicit prefix sums, computes the maximum first and then tests every position and every applicable threshold directly.

## Global certificate

Put $S=10^{14}$ and let $R$ denote the rate numerator in the table. Canonicalize by naming letters in order of first occurrence, beginning at zero. There are 27,644,437 words at length thirteen and 5,034,585 shorter words including the empty word. All are realizable since $q\ge13$. If a shorter word u has d letters, append each old letter with probability $1/q$ and a fresh label with probability $(q-d)/q$. Construct integer potentials V of shorter words in descending length by rounding the expected next V upward. For each full word $w=uv$ choose a nonempty prefix u of length $j\le8$ with a supplied law. Require
$$SN\le M(V(w)+jR-V([v])).$$
Brackets mean canonicalization. This is the only condition on the full potentials besides their finite range.

Start empty. Read a new uniform target letter whenever the buffer is short. Whenever full, pay the prefix cost, delete it and rename the suffix. The quantity
$$ S\,\text{accumulated cost} - R\,\text{number deleted} + V(\text{current buffer}) $$
has nonpositive conditional drift at each operation. Every read exposes a new independent target letter. There are at most $2n$ operations before the last full buffer is processed. Hence the expected cost through that time is at most $nR/S+(V(\varnothing)-\min V)/S$. Finishing with singletons costs at most twelve. Apply the fixed-target inequality and divide by n. This gives $\gamma_q\le\lambda/q+R/S$. The endpoint check uses rational numbers. Strict decimals are rounded outward.

## Generating the integer certificate

For each supplied prefix set $P=\lceil SN/M\rceil$. Canonical names are consecutive integers starting at zero. In the law files each name is an ASCII digit. Inside a full buffer a name can exceed nine. The second checker encodes names as successive byte values beginning with ASCII 48. Every law file is included. No optimizer participates in replay.

Start with zero full-buffer potentials and $r=\lfloor S/6\rfloor$. Repeat 52 times. First fill the shorter potentials by the ceiling recursion. In parallel compute

$$U(w)=\min_{w=uv}\{P(u)+V([v])-|u|r\}.$$

During discovery only, assign an absent action price $20S$. Let $A$ be U on the lexicographically last word. Set $V(w)=U(w)-A$ on the full level and add $\operatorname{trunc}(A/7)$ to r. Each recorded iteration lists its zero-based index, old r, A, and the minimum and maximum of U minus the old V. All reads for U access the shorter levels. Translation and step size affect discovery only.

After filling the shorter levels afresh, choose at each w the first available action minimizing $\lceil(P(u)+V([v])-V(w))/|u|\rceil$. Use the greatest such minimum or zero, whichever is larger, for R. Check every read inequality and every chosen action directly. This proves the displayed cross-product since $MP\ge SN$. No convergence claim is needed.

Local law mass is capped at $2^{47}$ by the generator and below $2^{48}$ by the second verifier. Coefficient magnitudes are at most 256. Full potentials are bounded by $100S$ in absolute value and shorter averages preserve this bound. All sums over at most 44 continuations fit signed 64 bits. Products with S or law mass use signed 128 bits where necessary. The generator checks every alphabet using its actual q, never just the label on a reused file.

The first checker emits signed 64-bit little-endian V and one action byte for each canonical full word in lexicographic order. The 248,799,933-byte file is temporary. The independent checker enumerates words recursively and computes suffix addresses using $F(t,d)=d F(t-1,d)+F(t-1,d+1)$, $F(0,d)=1$. Each skipped old label accounts for $F(t-1,d)$ continuations. It reconstructs shorter potentials and uses the exact numerator and denominator of the selected law. Only equality of the generated table hash and success of the two scans together constitute the replay.

## Comparing the certificates to Xu’s general formula

We compare with the entire admissible family in Theorem 1.3, equation (8). This comparison establishes a gap to the cited formula. Priority over unrelated methods is outside its scope. Write u = 1/(1+λ), z = u(1-u)^d and b = z(1-(d+1)u)/(1-z). For d ≤ λ, b is nonnegative and at most u, since z ≤ u and 1-(d+1)u ≤ 1-z. The geometric weights sum to at most one, so the right side is at least λ/q, which suffices from λ = 16 on.

On each half-open cell [L,R) of length 1/1000 in [1,16), include all d through floor(L). The minimum right side at fixed λ uses all admissible d. The function z = λ^d/(1+λ)^(d+1) is nonincreasing for λ ≥ d. Bound z/(1-z) above at L and the other nonnegative factor of b above at R. Bound the two positive summands below by L/q and 1/(1+R). Taking the minimum of these rational lower bounds and 12/q, then rounding down to seven places, gives the comparison floor in the log. This is a lower bound on a family of upper estimates, not a lower bound on the LCS constant.


The comparison code rounds positive contributions down and the subtracted contributions up on a grid with denominator $10^{15}$ before the final seven-place floor. For 31 to 33 we additionally compare against the exact earlier rates, with the same L.

## Negative tests

The q=31 test changes the singleton mass at bit zero by one. The cleared inequality changes from −10 to +22. Both checkers reject it and five malformed or infeasible inputs. For the all-zero full word, forcing action eight selects a missing law. The second checker must reject this action and separately reject R reduced by one.

At zero-based row 15,477,511 the word 0121333110230 chooses length one. Its V is −48,934,748,972,520. The canonical suffix has four existing labels and the new label has multiplicity 27. None of the five canonical extensions equals the mutated row. With its suffix average unchanged, decreasing V by one moves the cross-product slack from 28,221,854,744,576 to −6,962,517,344,256. The separate control program reconstructs this arithmetic and requires rejection of the actual changed file.
