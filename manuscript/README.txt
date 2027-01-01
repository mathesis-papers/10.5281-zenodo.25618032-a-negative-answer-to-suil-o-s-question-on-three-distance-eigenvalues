A diameter-two classification through order 100 extending Ma and Zhang's answer to Suil O's question on three distance eigenvalues
Haobo Ma and Wenlin Zhang, 2026. Revision 4. CC BY 4.0.

Build the paper with Tectonic 0.17.0
    tectonic note.tex
Alternatively, use a TeX installation with the packages in the preamble,
including xurl, and run pdflatex note.tex twice. The references are in
note.tex.

Cube deletions (Sections 2 to 5 and 7)
    python3 check.py
Use Python 3.8 or later. All 12 layers pass the checks of integrality,
capacity, moments, counting bounds and determinants for the symmetric
choices at 64, 128 and 256 and the second choice at 256. The uniform
estimates are proved in Section 4. Section 7 links the Lean declarations
for the second 256-dimensional choice and the general supporting lemmas.
SHA-256 of standard output with LF endings
1120a1241e2c741622baaa927496e9d3a682a9fe43df1cc2924188e87ae722c8

Diameter two through order 100 (Theorem 6)
    c++ -std=c++17 -O3 histograms.cpp -o histograms
    ./histograms
The program enumerates degree multiplicities for 3 <= n <= 100.
Of 4,355,885,152 histograms, 28 meet the moment conditions, 7 survive
the neighbour sums, 3 survive the clique test and 2 survive the edge
totals. The two rows per graph are given in Section 6, which proves
uniqueness up to isomorphism. The program also constructs both switches
of Suil O, Theorem 1.3, and checks their distances and spectra using
integer arithmetic. These finite checks make no assertion above order 100.
SHA-256 of standard output with LF endings
dabe89d358b48c7dfc9ac261416c2bf223ba2a9989e61ccaae185ab43b9a753b
