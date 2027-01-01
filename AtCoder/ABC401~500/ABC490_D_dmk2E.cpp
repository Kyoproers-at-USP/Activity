/*アルゴリズムと工夫点(Colored Passage Seals/CPU: 216 ms Memory: 9528 KB  Length: 2123 B)
拡張BFS で解く．
地点と通路を無向グラフとみなし，各頂点について通行シールの購入状態をビットで持たせる．
通行シールの購入状態が決まれば，通行可能な通路が決定されるため，
地点 N に到達するまでの最小時間を BFS で求めることができる．
最悪計算量は，O((N + M) * 2 ^ {8}) < 10 ^ 7 となり，高速．
*/
#include<iostream>
#include<vector>
#include<queue>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
#define P_COUNT 8
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

typedef pair<int, int> P; // (to, color)

struct Data{
    int city, state;

    Data(int city = 0, int state = 0):city(city), state(state){}
};

int n, m, y;

int main(){
    int i;

    scanf("%d%d%d", &n, &m, &y);
    vector<int> p(P_COUNT);
    rep(i, P_COUNT)scanf("%d", &p[i]);
    
    vector<vector<P> > adj(n);
    while(m--){
        int u, v, c;
        scanf("%d%d%d", &u, &v, &c);
        u--;v--;c--;

        adj[u].push_back(P(v, c));
        adj[v].push_back(P(u, c));
    }

    auto bfs = [&]() -> int{
        int i;

        const int INF = (int)(1e9) + 1;
        vector<int> state_to_cost(1 << P_COUNT, INF);
        state_to_cost[0] = 0;

        vector<vector<int> > dist(n, vector<int>(1 << P_COUNT, n));
        queue<Data> que;
        que.push(Data(/* city = */ 0, /* state = */ 0));
        dist[0][0] = 0;
        
        while(que.size()){
            Data now = que.front();
            que.pop();

            for(auto [to, color] : adj[now.city]){
                auto [_, nxt_state] = now;

                if(!((now.state >> color) & 1)){
                    nxt_state |= (1 << color);
                    if(state_to_cost[nxt_state] == INF)state_to_cost[nxt_state] = state_to_cost[now.state] + p[color];
                }

                if(
                    state_to_cost[nxt_state] <= y && 
                    dist[to][nxt_state] == n
                ){
                    dist[to][nxt_state] = dist[now.city][now.state] + 1;
                    que.push(Data(
                        /* city = */ to, 
                        /* state = */ nxt_state
                    ));
                }
            }
        }

        int ans = n;
        rep(i, 1 << P_COUNT)ans = min(ans, dist[n - 1][i]);
        return ans == n ? -1 : ans;
    };

    printf("%d\n", bfs());
    return 0;
}