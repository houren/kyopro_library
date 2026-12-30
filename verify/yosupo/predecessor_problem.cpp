// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/predecessor_problem
#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/binary_indexed_tree.cpp"

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int n, q;
    string s;
    cin >> n >> q >> s;
    vector<int> present(n);
    for(int i = 0; i < n; ++i) present[i] = s[i] - '0';
    binary_indexed_tree fw(present);
    while(q--){
        int type, k;
        cin >> type >> k;
        if(type <= 1){
            int value = 1 - type;
            if(value != present[k]){
                fw.add(k, value - present[k]);
                present[k] = value;
            }
        }else if(type == 2){
            cout << present[k] << '\n';
        }else if(type == 3){
            int pos = fw.lower_bound(fw.sum(k) + 1);
            cout << (pos == n ? -1 : pos) << '\n';
        }else{
            int rank = fw.sum(k + 1);
            cout << (rank == 0 ? -1 : fw.lower_bound(rank)) << '\n';
        }
    }
}
