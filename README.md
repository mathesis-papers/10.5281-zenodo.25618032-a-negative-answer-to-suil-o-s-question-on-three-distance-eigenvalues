# A negative answer to Suil O's question on three distance eigenvalues

**Authors:** Haobo Ma, Wenlin Zhang

We answer Suil O's question (arXiv:2611.00126v1, §4, p. 10) negatively by deleting codewords from binary cubes. For every power of two d ≥ 64, we construct at least 2^(2^(d/2)) pairwise nonisomorphic connected bipartite graphs of diameter d with the same three distance eigenvalues including multiplicities, middle eigenvalue zero and exactly d+1 distinct transmissions. Their distance kernels are orthogonal to the all-ones vector, answering Eriksson's OP1. For OP3, halved cubes already give infinitely many primitive transmission-regular graphs at ratio c/n = 1/4. Deleting the entire code gives a family at c/n = 1/2, where −c is the negative distance eigenvalue and n the order.

- PDF: [frozen public file](paper.pdf)
- DOI: [https://doi.org/10.5281/zenodo.25618033](https://doi.org/10.5281/zenodo.25618033)
- Concept DOI: [https://doi.org/10.5281/zenodo.25618032](https://doi.org/10.5281/zenodo.25618032)
- License: CC-BY-4.0
- Version: 2
- Mathesis record: [suil-o-2026-nonregular-distance-spectrum](https://mathesis-omega-research.apps.chrono-ai.fun/papers/suil-o-2026-nonregular-distance-spectrum?version=2)

## How to cite

Haobo Ma, Wenlin Zhang (2026). A negative answer to Suil O's question on three distance eigenvalues. Mathesis, version 2. https://doi.org/10.5281/zenodo.25618033

## Statement progress

| Statement | Formalization status | Source | Verification basis |
|---|---|---|---|
| Theorem (s1) | preparing | [Lean source](https://github.com/the-omega-institute/trureturing/blob/806bbaa02ba8a926d25aee810c677646f47e5e3d/D5/S3/Combinatorics/SpectralGraph/SuilODistanceSpectrum/Refutation.lean) | No public receipt |
| Lemma (s2) | preparing | [Lean source](https://github.com/the-omega-institute/trureturing/blob/806bbaa02ba8a926d25aee810c677646f47e5e3d/D5/S3/Combinatorics/SpectralGraph/SuilODistanceSpectrum/Refutation.lean) | No public receipt |
| Lemma (s3) | preparing | [Lean source](https://github.com/the-omega-institute/trureturing/blob/806bbaa02ba8a926d25aee810c677646f47e5e3d/D5/S3/Combinatorics/SpectralGraph/SuilODistanceSpectrum/Refutation.lean) | No public receipt |
| Corollary (s4) | preparing | [Lean source](https://github.com/the-omega-institute/trureturing/blob/806bbaa02ba8a926d25aee810c677646f47e5e3d/D5/S3/Combinatorics/SpectralGraph/SuilODistanceSpectrum/Refutation.lean) | No public receipt |
| Corollary (s5) | preparing | [Lean source](https://github.com/the-omega-institute/trureturing/blob/806bbaa02ba8a926d25aee810c677646f47e5e3d/D5/S3/Combinatorics/SpectralGraph/SuilODistanceSpectrum/Refutation.lean) | No public receipt |

## Prove a result from this paper

For a ready paper-owned target, read its statement, mathematical value and source in `lean/targets.json`, then the exact proposition in `lean/targets/TARGET_ID/Target.lean`. In GitHub's browser editor, edit `lean/proofs/TARGET_ID/Solution.lean` and optional helpers under `lean/proofs/TARGET_ID/Modules/`, then open one target per pull request. Read the **Mathesis paper proof** check on that revision. This route needs no local Rust or Lean build, NyxID API token or shared-request registration. See [CONTRIBUTING.md](CONTRIBUTING.md) for the proof declaration, optional local setup and other contribution routes.

Mathesis aggregates paper targets and existing shared requests in one task pool and leaderboard, preserving original proof evidence and existing credit eligibility. Original paper authors and proof contributors remain separate; `formalization/nodes.json` retains the projected statement evidence and attribution. If this repository has no ready paper-owned target, follow the target's linked action in the Mathesis task pool.
