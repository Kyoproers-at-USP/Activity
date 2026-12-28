/*アルゴリズムと工夫点(Advent Calendar/CPU: 1 ms Memory: 3752 KB  Length: 277 B)
24 - D が解となる．
*/
#include<iostream>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
#define MAX_D 24
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int d;

int main(){
    scanf("%d", &d);
    printf("%d\n", MAX_D - d);
    return 0;
}