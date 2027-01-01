#include <bits/stdc++.h>
using namespace std;
#include "../library/graph/max_flow.cpp"
#include "../library/graph/pseudoflow.cpp"
#include "flow_cases.hpp"
#ifdef WITH_ACL
#include <atcoder/maxflow>
#endif

using cap = long long;
using timer = chrono::steady_clock;

void require(bool ok, string_view message) {
    if (!ok) throw runtime_error(string(message));
}

template<class G>
void run(const flow_case& input, string_view solver = "dinic") {
    constexpr bool hpf = is_same_v<G, pseudoflow<cap>>;
    const int n = input.n, t = n - 1;
    const auto start = timer::now();
    G g = [&] {
        if constexpr (hpf) return G(n, 0, t);
        else return G(n);
    }();
    for (auto [u, v, c] : input.edges) g.add_edge(u, v, c);
    const auto built = timer::now();
    cap value;
    vector<bool> side;
    if constexpr (hpf) {
        tie(value, side) = g.solve();
    } else {
        if constexpr (is_same_v<G, max_flow<cap>>)
            value = solver == "fifo" ? g.push_relabel(0, t) :
                    solver == "hybrid" ? g.hybrid_flow(0, t) : g.flow(0, t);
        else value = g.flow(0, t);
        side = g.min_cut(0);
    }
    const auto done = timer::now();

    // 検証は計測外。実行可能な流れと同じ容量のカットがあれば最適性が確定する。
    require((int)side.size() == n && side[0] && !side[t], "bad partition");
    __int128 cut = 0;
    for (auto [u, v, c] : input.edges) if (side[u] && !side[v]) cut += c;
    require(cut == value, "bad cut capacity");
    require(input.expected < 0 || input.expected == value, "unexpected optimum");
    if constexpr (!hpf) {
        vector<__int128> net(n);
        for (int i = 0; i < (int)input.edges.size(); ++i) {
            auto [u, v, c] = input.edges[i];
            cap f;
            if constexpr (is_same_v<G, max_flow<cap>>) f = g.get_edge(i);
            else f = g.get_edge(i).flow;
            require(0 <= f && f <= c, "bad edge flow");
            net[u] -= f;
            net[v] += f;
        }
        net[0] += value;
        net[t] -= value;
        for (auto x : net) require(!x, "bad balance");
    }
    auto ns = [](auto d) { return chrono::duration_cast<chrono::nanoseconds>(d).count(); };
    cout << n << ' ' << input.edges.size() << ' ' << value << ' '
         << ns(built - start) << ' ' << ns(done - built) << '\n';
}

int main(int argc, char** argv) try {
    require(argc == 6, "case scale seed shuffle solver");
    int scale = stoi(argv[2]);
    require(1 <= scale && scale <= 8, "bad scale");
    auto input = generate(argv[1], scale, stoul(argv[3]), stoi(argv[4]));
    for (auto [u, v, c] : input.edges)
        require(0 <= u && u < input.n && 0 <= v && v < input.n && c >= 0, "bad edge");
    string solver = argv[5];
    if (solver == "dump") {
        cout << input.n << ' ' << input.edges.size() << '\n';
        for (auto [u, v, c] : input.edges) cout << u << ' ' << v << ' ' << c << '\n';
    } else if (solver == "dinic" || solver == "fifo" || solver == "hybrid")
        run<max_flow<cap>>(input, solver);
    else if (solver == "hpf") run<pseudoflow<cap>>(input);
#ifdef WITH_ACL
    else if (solver == "acl") run<atcoder::mf_graph<cap>>(input);
#endif
    else throw invalid_argument("unknown solver");
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
