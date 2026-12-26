/*アルゴリズムと工夫点(Christmas Wish Exchange/CPU: 132 ms Memory: 42228 KB  Length: 3354 B)
強連結成分分解 で解く．
A_{i} -> i の有向辺を張ったグラフを考える．
プレゼントを渡す人は，その人が希望するプレゼントを受け取る必要があるため，
希望するプレゼントを受け取れる集団は，このグラフ上で2人以上の強連結成分となっている．
そのような成分を構成する人数の合計が解となる．
最悪計算量は，O(N) < 10 ^ 7 となり，高速．
*/
#include<iostream>
#include<vector>
#include<queue>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

typedef class StronglyConnectedComponents{
    int node_count;
    bool initialized;
    vector<vector<int> > adj, rev_adj, scc_arr;

    vector<int> getPostOrder(){
        vector<bool> vis(this -> node_count, false);
        
        int postorder_ids_i = this -> node_count - 1;
        vector<int> postorder_ids(this -> node_count);
        auto dfs = [&](auto& func, int now_node) -> void{
            vis[now_node] = true;

            for(int nxt_node : adj[now_node]){
                if(!vis[nxt_node])func(
                    /* func = */ func, 
                    /* now_node = */ nxt_node
                );
            }

            postorder_ids[postorder_ids_i] = now_node;
            postorder_ids_i--;
        };

        for(int node_id = 0;node_id < this -> node_count;node_id++)
            if(vis[node_id] == false)dfs(
                /* func = */ dfs, 
                /* now_node = */ node_id
            );
        
        return postorder_ids;
    }

public:
    StronglyConnectedComponents(int node_count = 0): node_count(node_count){
        this -> initialized = false;
        this -> adj = vector<vector<int> >(this -> node_count);
        this -> rev_adj = vector<vector<int> >(this -> node_count);
    }

    void addEdge(int node1_id, int node2_id){
        assert(0 <= node1_id && node1_id < this -> node_count);
        assert(0 <= node2_id && node2_id < this -> node_count);

        this -> adj[node1_id].push_back(node2_id);
        this -> rev_adj[node2_id].push_back(node1_id);

        this -> initialized = false;
    }

    vector<vector<int> >& getScc(){
        if(!this -> initialized){
            vector<vector<int> >().swap(this -> scc_arr);

            vector<bool> vis(this -> node_count, false);
            auto bfs = [&](int now_node) -> vector<int>{
                queue<int> que;
                vector<int> target_scc;

                vis[now_node] = true;
                que.push(now_node);
                target_scc.push_back(now_node);
                while(que.size()){
                    now_node = que.front();que.pop();

                    for(int nxt_node : this -> rev_adj[now_node])if(vis[nxt_node] == false){
                        vis[nxt_node] = true;
                        que.push(nxt_node);

                        target_scc.push_back(nxt_node);
                    }
                }

                
                return target_scc;
            };
            for(int node_id : this -> getPostOrder())
                if(vis[node_id] == false)this -> scc_arr.push_back(bfs(/* now_node = */ node_id));

            this -> initialized = true;
        }

        return this -> scc_arr;
    }
}SCC;

int n;

int main(){
    int i;

    scanf("%d", &n);
    SCC scc(/* node_count =  */ n);
    rep(i, n){
        int a;
        scanf("%d", &a);
        a--;

        scc.addEdge(/* node1_id = */ a, /* node2_id = */ i);
    }

    int ans = 0;
    for(auto& st : scc.getScc())ans += st.size() > 1 ? st.size() : 0;
    printf("%d\n", ans);
    return 0;
}