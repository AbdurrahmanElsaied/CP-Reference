#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using namespace std;
template<class T> using ordered_set = tree<T, null_type, std::less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;
#define int long long
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
void Fast(){    ios::sync_with_stdio(false);  cin.tie(0);cout.tie(0);}
const int MOD = 1e9+7;
const int N=2e5+5;
const int dx[8] = {1, 0, -1, 0, 1, 1, -1, -1}, dy[8] = {0, 1, 0, -1, -1, 1, -1, 1};
int tin[N] , tout[N], order[N] ;
vector<int> adj[N];
int timer ;
vector<pair<int,int>> nodes;
void dfs(int u,int p){
    timer++;
    tin[u] = timer;
    nodes.push_back({u,0});
    for(auto it:adj[u]){
        if(it != p ){
            dfs(it,p);
        }
    }
    tout[u] = timer-1;
}
bool isAnc(int u, int v) { return tin[u] <= tin[v] && tout[v] <= tout[u]; }
int32_t main() {
    Fast();
    int n,q;cin >> n >> q;
    int ans[n+1]={};
    for(int i=1;i<=n;i++){
        int x;cin >> x;
        ans[i]=x;
    }
    for(int i=0;i<n-1;i++){
        int u,v;cin >> u >> v;
        adj[v].push_back(u);
        adj[u].push_back(v);
    }
    dfs(1,1);
    cout << nodes.size()<<endl;
    for(int i=0;i<n;i++){
        nodes[i].second = ans[nodes[i].first];
    }
    for(auto it:nodes){
        cout << it.first << ' ' << it.second << endl;
    }

    
    return 0;
}
