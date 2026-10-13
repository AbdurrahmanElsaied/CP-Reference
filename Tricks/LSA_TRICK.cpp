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
const int N=1e6+5;
const int dx[8] = {1, 0, -1, 0, 1, 1, -1, -1}, dy[8] = {0, 1, 0, -1, -1, 1, -1, 1};
signed main() {
    Fast();
    int t=1;
    //cin >> t;
    while (t--){
        /*
        Logarithmic Subarray Aggregator (LSA Trick)
        
        */
      int n;cin >> n;
      int a[n];
      for(int i=0;i<n;i++)cin >> a[i];
      map<int,int>ans;
      vector<pair<int,int>> cur;
      for(int i=0;i<n;i++){
          vector<pair<int,int>> nxt;
          for(auto [g,cnt]:cur){
            int nw_gcd = gcd(g,a[i]);
            if(!nxt.empty() && nxt.back().first == nw_gcd) {
                nxt.back().second+=cnt;
            }
            else{
                nxt.push_back({nw_gcd,cnt}); 
            }
          }

          if(!nxt.empty() && nxt.back().first == a[i]){
            nxt.back().second+=1;
          }
          else{
            nxt.push_back({a[i] , 1});
          }
          cur = nxt;
          for(auto [x,cnt]:cur){
            ans[x]+=cnt;
          }   
      }
      int q;cin >> q;
      while(q--){
        int x;cin >> x;
        cout << ans[x] << '\n';
      }
    }
    
    return 0;
}

