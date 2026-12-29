struct edge_type{ int to; };
using graph = vector<vector<edge_type>>;

struct euler_tour_tree{
    int t = 0;
    vector<int> in, out, res;
    euler_tour_tree(graph &g){ init(g); }
    void dfs(int par, int now, graph &g){
        res[t] = now;
        in[now] = t++;
        for(auto &e:g[now]){
            if(e.to==par) continue;
            dfs(now, e.to, g);
        }
        res[t] = now;
        out[now] = t++;
    }
    void init(graph &g){
        int n = g.size();
        in.resize(n);
        out.resize(n);
        res.resize(2*n);
        dfs(-1, 0, g);
    }
};