// AtCoder template
#include <iostream>
#include <string>
#include <vector>
using namespace std;

#define rep(i,n) for(int i = 0 ; i < (int)(n) ; i++)

int main(){
    int n;
    cin >> n;
    vector<int> taka_ring(n);
    vector<int> aoki_ring(n);

    rep(i,n){
        cin >> taka_ring.at(i) ;
    }
    rep(i,n){
        cin >> aoki_ring.at(i) ;
    }

    int match_max = 0;
    rep(i,n){
        int match_num=0;
        rep(j,n){
            if(taka_ring.at(j) == aoki_ring.at((i+j)%n)){
                match_num++;
            }
        }
        if(match_max < match_num){
            match_max=match_num;
        }
    }
    cout << match_max << endl;
}
