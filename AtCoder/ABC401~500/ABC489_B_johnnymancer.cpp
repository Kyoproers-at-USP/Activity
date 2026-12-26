// AtCoder template
#include <iostream>
#include <string>
#include <vector>
using namespace std;

#define rep(i,n) for(int i = 0 ; i < (int)(n) ; i++)

int main(){
int n , m;
cin >> n >> m;
vector<int> a(m);
vector<int> b(m);
vector<vector<int>> match_list(n,vector<int>(n,false));

int ans=0;
rep(i,m){
    int list_a,list_b;
    cin >> list_a >> list_b;
    list_a--;
    list_b--;
    if(match_list.at(list_a).at(list_b)==false){
        match_list.at(list_a).at(list_b)=true;
        match_list.at(list_b).at(list_a)=true;
        ans++;
    }
}
cout << ans << endl;

}
