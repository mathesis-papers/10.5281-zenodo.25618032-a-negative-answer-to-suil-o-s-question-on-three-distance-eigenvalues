// Integer verification for the diameter-two restriction of
// Suil O, arXiv:2611.00126v1, section 4, p. 10.
// c++ -std=c++17 -O3 histograms.cpp -o histograms && ./histograms
//
// Let a connected simple graph of diameter two have unequal transmissions.
// Suppose its distance matrix D has exactly three distinct eigenvalues
// rho > 0, 0 and -c < 0. Perron simplicity and the nonzero determinant
// of a principal triple (twice the product of its three distances)
// force the negative multiplicity r >= 2. Trace gives rho = rc and then
// tr(D^3)/tr(D^2) = (r-1)c, so c is a rational algebraic integer.
// D^2+cD has positive entries and rank one. Its diagonal entry at degree
// k is z=4(n-1)-3k. All products z_i*z_j are integer squares.
// Thus D^2+cD = delta*t*t' with squarefree
// delta common to all vertices. Here t is a positive integer vector.
// For u=D1 and T=sum(t), use Dt=rho*t to recover rho from t'u/T,
// then c from sum(z)/rho-rho since tr(D^2)=rho*(rho+c). Summing
// all entries of D^2+cD gives sum(u_i^2)+c*sum(u_i)=delta*T^2.
// Unequal transmissions mean at least two degrees, since u=2(n-1)-k.
// Every histogram in a squarefree group is counted before filtering.
// All arithmetic fits signed 64 bits: n<=100, t<20, u<200, z<400,
// T<2000, rho<200 and the total histogram count is below 5 billion.
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <cstdint>
#include <iostream>
#include <map>
#include <vector>
using I = std::int64_t;
struct Type { I k, t, u, z, count; };
I visited = 0, passed = 0;
using Rows = std::vector<std::vector<I>>;
using Classes = std::vector<Type>;
I local = 0, clique = 0;
std::vector<I> orders;

void check(bool ok) {
    if (!ok) throw std::logic_error("Unexpected graph parameters");
}

// D=2J-2I-A. A vertex of type i has k neighbors. Their t-values
// must sum to 2T-(rho+2)t_i. Try every count vector independently
// at a vertex, allowing vertices of the same degree to differ.
void neighbors(const Classes& w, size_t i, size_t j, I k, I sum,
               std::vector<I>& row, Rows& options) {
    if (j == w.size()) {
        if (k == 0 && sum == 0) options.push_back(row);
        return;
    }
    for (I q=0; q<=k && q<=w[j].count-(i==j); ++q) {
        row[j]=q;
        neighbors(w,i,j+1,k-q,sum-q*w[j].t,row,options);
    }
}

// For two nonadjacent degree-k vertices x,y the corresponding t's
// coincide, so (e_x-e_y)'(D^2+cD)(e_x-e_y)=0. The squared distance
// of the rows of D is therefore 4c. Their own columns contribute 8.
// Each remaining disagreement costs 1 and is a nonneighbor of one
// endpoint, giving 4c <= 8+2(n-2-k). Larger k forces a clique.
void feasible(const Classes& v,I n,I rho,I c,I T) {
    Classes w;
    for (auto x:v) if (x.count) w.push_back(x);
    size_t s=w.size();
    std::vector<Rows> options(s);
    for (size_t i=0; i<s; ++i) {
        std::vector<I> row(s);
        neighbors(w,i,0,w[i].k,2*T-(rho+2)*w[i].t,row,options[i]);
        if (options[i].empty()) return;
    }
    ++local;
    std::cout << "n=" << n << " c=" << c << " degrees";
    for (auto x:w) std::cout << " " << x.k << "x" << x.count;
    for (size_t i=0; i<s; ++i) {
        if (w[i].k<=n+2-2*c) continue;
        Rows keep;
        for (auto &r:options[i]) if (r[i]==w[i].count-1) keep.push_back(r);
        if (keep.empty()) { std::cout << " excluded by clique bound\n"; return; }
        options[i]=keep;
    }
    ++clique;
    // For each ordered pair of classes count the edges between them
    // from both sides. At 46 the 24 vertices of degree 35 each have
    // four neighbors of degree 11, yet those six vertices have only
    // 66 incident edge ends in total (at most 48 to degree 35).
    for (size_t i=s; i-- > 0;) for (size_t j=0; j<s; ++j) if (i!=j) {
        I lower=n, upper=0;
        for (auto &r:options[i]) lower=std::min(lower,r[j]);
        for (auto &r:options[j]) upper=std::max(upper,r[i]);
        if (w[i].count*lower>w[j].count*upper) {
            std::cout << " excluded by edge totals " << w[i].count*lower
                      << " > " << w[j].count*upper << "\n";
            return;
        }
    }
    orders.push_back(n);
    std::cout << " rho=" << rho << " neighbor rows";
    for (auto &rows:options) {
        check(rows.size()==1);
        std::cout << " [";
        for (I q:rows.front()) std::cout << " " << q;
        std::cout << " ]";
    }
    std::cout << "\n";
}

// Existence. Start from a 6 by 6 grid with rook adjacency, or from
// the pairs in an 11-set with intersection adjacency. Reverse edges
// between the first row (respectively the pairs through 0) and its
// complement. Compute distances by shortest paths. Check the matrix
// polynomial and traces: Perron simplicity is also guaranteed by the
// trace and trace of the square for the indicated roots.
void example(int n,I rho,I c) {
    std::vector<std::pair<int,int>> labels;
    if (n==36) {
        for (int a=0;a<6;++a) for (int b=0;b<6;++b) labels.emplace_back(a,b);
    } else {
        for (int a=0;a<11;++a) for (int b=a+1;b<11;++b) labels.emplace_back(a,b);
    }
    check(int(labels.size())==n);
    Rows D(n,std::vector<I>(n,1000));
    for (int i=0;i<n;++i) for (int j=0;j<n;++j) {
        auto [a,b]=labels[i];
        auto [p,q]=labels[j];
        bool edge=(a==p || b==q || (n==55 && (a==q || b==p)));
        if ((a==0)!=(p==0)) edge=!edge;
        if (edge) D[i][j]=1;
        if (i==j) D[i][j]=0;
    }
    for (int k=0;k<n;++k) for (int i=0;i<n;++i) for (int j=0;j<n;++j)
        D[i][j]=std::min(D[i][j],D[i][k]+D[k][j]);
    I diameter=0, trace2=0;
    Rows S(n,std::vector<I>(n));
    std::vector<I> u(n);
    for (int i=0;i<n;++i) for (int j=0;j<n;++j) {
        diameter=std::max(diameter,D[i][j]);
        u[i]+=D[i][j];
        for (int k=0;k<n;++k) S[i][j]+=D[i][k]*D[k][j];
        if (i==j) trace2+=S[i][i];
    }
    check(diameter==2 && *std::min_element(u.begin(),u.end())<*std::max_element(u.begin(),u.end()));
    check(trace2==rho*(rho+c) && rho%c==0 && rho/c<n-1);
    for (int i=0;i<n;++i) for (int j=0;j<n;++j) {
        I cube=0;
        for (int k=0;k<n;++k) cube+=S[i][k]*D[k][j];
        check(cube==(rho-c)*S[i][j]+rho*c*D[i][j]);
    }
    std::cout << "G" << n << " has multiplicities 1, " << n-1-rho/c
              << ", " << rho/c << " at " << rho << ", 0, " << -c << "\n";
}

void enumerate(std::vector<Type>& v, I d, I n, int i, I left,
               I T, I Z, I U, I V, I W, int used) {
    auto &x = v[i];
    if (i > 0) {
        for (I a = 0; a <= left; ++a) {
            x.count = a;
            enumerate(v,d,n,i-1,left-a,T+a*x.t,Z+a*x.z,U+a*x.u,
                      V+a*x.u*x.u,W+a*x.t*x.u,used+(a>0));
        }
        return;
    }
    visited += 1;
    if (used + (left>0) < 2) return;
    x.count = left;
    T += left*x.t;
    W += left*x.t*x.u;
    if (W%T) return;
    I rho = W/T;
    Z += left*x.z;
    if (Z%rho) return;
    I c = Z/rho-rho;
    if (c<=0 || rho%c || rho/c<2 || rho/c>n-2) return;
    U += left*x.u;
    V += left*x.u*x.u;
    if (V+c*U != d*T*T) return;
    ++passed;
    feasible(v,n,rho,c,T);
}
int main() {
    for (I n=3; n<=100; ++n) {
        std::map<I,std::vector<Type>> groups;
        for (I k=1; k<n; ++k) {
            I z=4*(n-1)-3*k, d=z, t=1;
            for (I p=2; p*p<=d; ++p)
                while (d%(p*p)==0) { d/=p*p; t*=p; }
            groups[d].push_back({k,t,2*(n-1)-k,z,0});
        }
        for (auto& [d,v]:groups)
            enumerate(v,d,n,int(v.size())-1,n,0,0,0,0,0,0);
    }
    std::cout << visited << " histograms, " << passed << " satisfying the moments\n";
    std::cout << local << " after neighbor sums, " << clique << " after the clique bound, "
              << orders.size() << " after edge totals\n";
    check(orders==std::vector<I>{36,55});
    example(36,54,6);
    example(55,81,9);
}

// Why there is only one isomorphism class for each surviving row.
// Let H denote the higher degree class and L the other one. In order
// 36 (55) the rows give |H|=6 (10), H complete, and each vertex in L
// has a=5 (8) neighbors in H and b=9 (16) in L. For distinct vertices
// of degrees k,l with adjacency indicator e, expand the off-diagonal
// entry of D^2+cD with D=2J-2I-A. Their number of common neighbors is
//   delta*t_i*t_j - 4(n-2) + 2(k+l) - 2c + (c-4)e.
// Thus for HH, HL, LL respectively these numbers are
//   n=36: 24, 10+2e, 6+2e      n=55: 36, 16+5e, 10+5e.
//
// Reverse just the H-L adjacencies. The resulting graph is regular
// of degree 10 (18). Two H vertices gain |L|-2*25 (|L|-2*36) common
// neighbors, and two L vertices gain |H|-2a. For an H-L pair the old
// common counts within the two parts were a-e and m-(a-e), where m
// is the old total. The new total is |H|-1-(a-e)+b-(m-(a-e)).
// Consequently adjacent pairs have 4 (9) common neighbors, and
// nonadjacent pairs have 2 (4).
//
// At 36 group the low vertices by their unique high neighbor. Each
// five-element group is complete: every member has four neighbors
// there by the common count with its high neighbor. With any other
// high vertex the count of two includes its own high neighbor, hence
// there is one neighbor in each other group. These matchings agree:
// the ends of a matching edge have four common neighbors, necessarily
// one in each remaining group. Label one group 1 to 5, then copy
// labels along its matchings. Exactly equal labels match across
// groups. Label each high vertex 0 in its own group. The graph is
// the rook graph on six groups and six labels, with H a line.
//
// At 55 a low vertex sees two high vertices. Each high pair has nine
// common neighbors of which eight are high, so each pair labels one
// low vertex. The low vertex ij has nine common neighbors with i:
// high vertex j and all eight other low pairs containing i. Applying
// this to j accounts for its remaining eight low neighbors. Adding
// an extra symbol 0 and representing high vertex i as the pair 0i
// identifies adjacency with intersection in the pairs of eleven
// symbols. Thus H is a star in the triangular graph T(11).
//
// Reversing the H-L adjacencies back gives precisely the two examples
// of O, pp. 2-3. Orders above 100 are outside this finite calculation.
