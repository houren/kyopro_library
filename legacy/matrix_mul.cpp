template <typename T>
vector<vector<T>> matrix_mul(vector<vector<T>> v1, vector<vector<T>> v2, T e){
    assert(v1[0].size()==v2.size());
    int N = v1.size(), M = v2[0].size(), L = v2.size();
    vector<vector<T>> res(N,vector<T>(M,e));
    rep(i,N) rep(j,M) rep(k,L) res[i][j] += v1[i][k] * v2[k][j];
    return res;
}
