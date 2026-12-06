/*アルゴリズムと工夫点(Melonpan/CPU: 17 ms Memory: 5828 KB  Length: 1758 B)
幅優先探索 (Breadth-First Search, BFS) で解く．
メロンパンのマス目一つ一つを頂点とし，
互いに辺を共有している2マスそれぞれを表す頂点間に辺を張ったグラフを考える．
一番左上の頂点を始点とした時の，各頂点に到達するまでに訪れた頂点の個数の最小値を求めればよい．
これは BFS で解ける．
ただし頂点間の移動を行う時，訪れた番号の偶奇に依存した条件を満たすかは毎回判定すること．
最悪計算量は，O(N ^ 2) < 10 ^ 7 となり，高速．
※ BFS の要領で順次頂点を訪れた時，その時点でその頂点での最小回数が求まっているために，
※ 再度訪問済みの頂点を訪れる必要はないという性質があるため，BFS が有効となる
*/
#include<iostream>
#include<vector>
#include<queue>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

typedef pair<int, int> P;

int n;

bool canMove(int nxt_y, int nxt_x, int nxt_val, int prev_val){
    return (nxt_y + nxt_x) % 2 == 0 ? nxt_val > prev_val : nxt_val < prev_val;
}

int main(){
    int i, j;
    
    scanf("%d", &n);
    vector<vector<int> > a(n, vector<int>(n));
    rep(i, n)rep(j, n)scanf("%d", &a[i][j]);

    const int INF = n * n + 1;
    const int dy[] = {-1, 0, 1, 0}, MAX_D = 4;
    const int dx[] = {0, 1, 0, -1};
    vector<vector<int> > dist(n, vector<int>(n, INF));
    auto bfs = [&]() -> void{
        int i;
        queue<P> que;
        
        dist[0][0] = 1;
        que.push(P(0, 0));
        while(que.size()){
            auto [y, x] = que.front();que.pop();

            rep(i, MAX_D){
                int nxt_y = y + dy[i];
                int nxt_x = x + dx[i];

                if(
                    0 <= nxt_y && nxt_y < n &&
                    0 <= nxt_x && nxt_x < n &&
                    canMove(
                        /* nxt_y = */ nxt_y, 
                        /* nxt_x = */ nxt_x, 
                        /* nxt_val = */ a[nxt_y][nxt_x], 
                        /* prev_val = */ a[y][x]
                    ) && dist[nxt_y][nxt_x] > dist[y][x] + 1
                ){
                    dist[nxt_y][nxt_x] = dist[y][x] + 1;
                    que.push(P(nxt_y, nxt_x));
                }
            }
        }
    };
    bfs();

    const int NIL = -1;
    printf("%d\n", dist[n - 1][n - 1] == INF ? NIL : dist[n - 1][n - 1]);
    return 0;
}