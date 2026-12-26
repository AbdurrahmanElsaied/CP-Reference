#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using namespace std;
template<class T> using ordered_set = tree<T, null_type, std::less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;
#define ll long long
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
#define fix(x, m) (((x) % (m) + (m)) % (m))
void Fast(){    ios::sync_with_stdio(false);  cin.tie(0);cout.tie(0);}
const int MOD = 1e9+7;
const int N=2e5+5;
const int lg = 30;
const int dx[8] = {1, 0, -1, 0, 1, 1, -1, -1}, dy[8] = {0, 1, 0, -1, -1, 1, -1, 1};
int n,q;
int anc[lg][N] , lvl[N];
int maxi[N];
vector<int> adj[N];
void Build(int node,int par){
    lvl[node] = lvl[par]+1;
    anc[0][node]=par;
    for(int i=1;i<lg;i++){
        int p =anc[i-1][node];
        anc[i][node] = anc[i-1][p];
    }
    for(auto it:adj[node]){
        if(it!=par){
            Build(it,node);
            maxi[node] = max(maxi[node],maxi[it]);
        }
    }
}
int kthAncestor(int node,int k){
    for(int i=lg-1;i>=0;i--){
        if(k >> i & 1){
            node = anc[i][node];
        }
    }
    return node;
}
int LCA(int u,int v){
    if(lvl[u] < lvl[v])swap(u,v);
    u = kthAncestor(u,lvl[u]-lvl[v]);
    if(u == v)return u;
    for(int i=lg-1;i>=0;i--){
        if(anc[i][u] != anc[i][v]){
            u = anc[i][u] , v = anc[i][v];
        }
    }
    return anc[0][u];
}
int dist(int u,int v){
    int lc = LCA(u,v);
    return lvl[u] + lvl[v] - 2 * lvl[lc];
}
int main() {
    Fast();
    cin >>n;
    cin >> q;
    for(int i=1;i<n;i++){
        int u,v;cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    Build(1,1);
    while(q--){
        int k;cin >> k;
        vector<int> a(k);
        for(auto &it:a)cin >>it;
        int l = 0,m=0;
        for(auto it:a){
            if( m < lvl[it]){
                l = it;
                m = lvl[it];
            }
        }
        string ans="YES";
        for(auto it:a){
            if(LCA(l,it) == l)continue;
            int lc = LCA(l,it);
            if(lvl[it] - lvl[lc] <= 1 )continue;
            ans="NO";
        }
        cout << ans << '\n';
    }
    // Calulate frq of every path and then check or binary search
    return 0;
}
