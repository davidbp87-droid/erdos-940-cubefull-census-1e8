# Erdős Problem #940 (r = 3) — exact representability census up to 10^8

**Outcome: partial finite result. The density-zero question remains open;
no prize claim.**

## Problem

For $r\ge3$, call $n$ $r$-powerful (here: cube-full for $r=3$) if
$p\mid n\Rightarrow p^r\mid n$. Erdős #940 asks (i) whether infinitely many
integers are not a sum of at most $r$ $r$-powerful numbers, and (ii) whether
the representable integers have natural density $0$ (erdosproblems.com/940,
listed open when checked 2026-12-24). For $r=3$, Beyer de Ryke
(arXiv:2609.35772, 2026) proved a density deficit: the non-representable
integers have positive lower density, settling (i) for $r=3$; (ii) remains
open. This package is the $r=3$ finite census: positive summands, $1$ counts
as cube-full, "at most three" includes one- and two-term sums.

## Result (exact, computed 2026-12-24)

| threshold $T$ | cube-full $\le T$ | representable $\le T$ | non-representable | proportion representable |
|---:|---:|---:|---:|---:|
| 10^5 | 129 | 78,481 | 21,519 | 0.784810 |
| 10^6 | 307 | 847,375 | 152,625 | 0.847375 |
| 10^7 | 713 | 8,881,821 | 1,118,179 | 0.888182 |
| 10^8 | 1,645 | 91,629,415 | 8,370,585 | 0.916294 |

The longest run of consecutive non-representable integers up to $10^8$ has
length **7**, attained at $[1908,1914]$ (already within $10^5$; no longer run
occurs up to $10^8$). The complete list of the 1,645 positive cube-full
integers $\le10^8$ is `data/cube_full_list.txt`.

## Prior state checked 2026-12-24

- erdosproblems.com/940: open (density zero). Beyer de Ryke's 2026 density
  deficit and a December 2026 UNVERIFIED submission (reviewed 2026-12-23,
  analytic gap claims near primes, enumeration only to $10^6$, not rerun by
  its reviewer) do not contain a representability census to $10^8$.
- OEIS A036966 lists cube-full numbers; we found no OEIS/Zenodo/DataCite
  census of representable counts as sums of at most three cube-full numbers
  to $10^8$. Absence of a found census is not proof none exists.

## Method and verification

- `src/census940.c`: pair-sum bitset $P=F+F$ ($F$ = cube-full list), triple
  bitset $\bigvee_{f\in F}(P\ll f)$, representable $=F\cup P\cup$ triple.
  FNV-1a hash of the result bitset: `1d33997251c5ee13`.
- `src/census940_triples.c`: independent direct enumeration of all
  504,076,392 unordered triples $f_1\le f_2\le f_3$ with sum $\le10^8$
  (plus singles/pairs); identical counts, longest run and FNV hash.
- `verify.py` (Python stdlib only): regenerates the exact cube-full set
  $\le10^8$ by prime-exponent recursion, factor-checks every listed value,
  and recomputes representable counts and the longest run up to $10^6$ with
  big-int bitmask shifts. Completeness to $10^8$ rests on the two agreeing
  C programs.
- `negative_controls.py`: three mutated-data controls must fail; unmutated
  must pass.
- Reproduce: `gcc -O3 -o census940 src/census940.c && ./census940`, similarly
  `census940_triples.c`; then `python3 verify.py && python3 negative_controls.py`.

## Caveats

The proportion representable is still rising at $10^8$ (0.916); this finite
census does not estimate the limiting density and does not address (ii).
Not peer reviewed. AI disclosure and authorship: see `SUBMISSION.md`.
