# Adversarial review notes (#940)

- **Convention risk:** 1 as cube-full, positive summands, at most three
  (not exactly three). Matches Beyer de Ryke's convention; stated in README.
  If 0 were allowed as a summand the representable set would be unchanged
  (0 adds nothing beyond at-most-three positive). If 1 were excluded the
  counts would differ; we follow the literature convention.
- **Generation risk:** missing cube-full numbers from the exponent recursion.
  Mitigated: verifier regenerates the set independently and factor-checks
  every value; counts 129/307/713/1645 at decades.
- **Counting risk:** bitset shift off-by-one. Mitigated by direct triple
  enumeration (504,076,392 triples) with identical counts and bitset hash,
  and Python recomputation to $10^6$.
- **Overclaim risk:** proportion 0.916 at $10^8$ is not extrapolated; the
  density-zero question is stated open and Beyer de Ryke's positive lower
  density of the complement is cited, so no tension is hidden.
