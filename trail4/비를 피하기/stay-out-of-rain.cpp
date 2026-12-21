#include <iostream>
#include <queue>
#include <utility>


using namespace std;

int n, h, m;
int grid[100][100];
int ans[100][100]={0};
int visited[100][100]={0};
int dx[4]= {0,1,0,-1};
int dy[4]= {1,0,-1,0};
int step[100][100];
int InRange(int x, int y){
    return (x<n && x>=0 && y>=0 &&y<n);
}

queue<pair<int,int>> q;

void push(int x, int y, int s){
    step[x][y]= s;
    visited[x][y]=true;
    q.push({x,y});
}

void bfs(){
        while(!q.empty()){
        int x= q.front().first;
        int y= q.front().second;
        q.pop();
        
        for(int i=0;i<4;i++){
            
            int nx= x+dx[i];
            int ny= y+dy[i];

            if(!InRange(nx,ny)) continue;
            if(visited[nx][ny]) continue;
           
            //벽
            if(grid[nx][ny]==1) continue;
            //한번도 못본 사람발견
            push(nx,ny, step[x][y]+1);
            if(grid[nx][ny]==2 && ans[nx][ny]==0) {
                ans[nx][ny]=step[nx][ny];
            }
            
        }

    }

}
 
int main() {
    cin >> n >> h >> m;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }

    // put all shelters into queue 쉘터가 파동 시작점들.
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if(grid[i][j]== 3)
            {
            push(i,j,0); // put shelter cord in queue
        }}
    }

    bfs();
// 만약 원래 그리드 2 인데, 미니멀이 0으로 되어있다면. 
// 그건 못간거니까 -1처리
//해서 미니멀 출력.
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if(grid[i][j]== 2 && ans[i][j]==0) cout << -1 << " " ;
            else cout <<  ans[i][j]<< " " ;
         
        }
        cout << "\n";
        }
    



    return 0;
}
