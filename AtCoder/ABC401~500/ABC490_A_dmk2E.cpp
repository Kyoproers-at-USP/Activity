/*アルゴリズムと工夫点(/CPU:  ms Memory:  KB  Length:  B)

*/
#include<iostream>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int a, b, x, y;

int main(){
    scanf("%d%d%d%d", &a, &b, &x, &y);
    printf("%d\n", a * x + b * y);
    return 0;
}