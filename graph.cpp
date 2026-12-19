#include <iostream>
#include <vector>
#include <queue>
using namespace std;

const int N = 100005;

int n, m, s; // số lượng đỉnh - số lượng cạnh - đỉnh bắt đầu để thực hiện BFS
vector<int> adj[N];   // danh sách kề
bool visited[N];
int dist[N];          // dist[v] = số cạnh ít nhất từ s đến v, -1 nếu không tới được

// Đã viết sẵn: nhập đồ thị
void input() {
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);   // vô hướng nên thêm cả 2 chiều
    }
    cin >> s;
}

// Đã viết sẵn: xóa trạng thái "đã thăm" để dùng lại cho thuật toán khác
void resetVisited() {
    for (int i = 1; i <= n; i++) visited[i] = false;
}

// TODO 1: DFS đệ quy
// Gợi ý: (1) đánh dấu u đã thăm, (2) in u,
//        (3) với mỗi đỉnh kề v của u mà chưa thăm thì gọi dfs(v)
void dfs(int u) {
    visited[u] = true;
    
    cout << u << ' ';

    for(int v : adj[u]){
        if(!visited[v]){
            dfs(v);
        }
    }
}

// TODO 2: đếm thành phần liên thông + in thứ tự DFS
// Gợi ý: duyệt i từ 1 đến n; nếu i chưa thăm thì đây là một thành phần mới:
//        tăng biến đếm rồi gọi dfs(i). Trả về số thành phần.
int countComponents() {
    int count = 0;

    for(int i = 1; i <= n; i++){
        if(!visited[i]){
            count++;
            dfs(i); 
        }
    }

    return count;
}

// TODO 3: BFS từ đỉnh start, vừa in thứ tự duyệt vừa tính dist[]
// Gợi ý: (1) khởi tạo dist[i] = -1 cho mọi i,
//        (2) dist[start] = 0, push start vào queue, đánh dấu đã thăm,
//        (3) while queue chưa rỗng: lấy đỉnh u ở đầu ra, in u,
//            với mỗi đỉnh kề v chưa thăm: đánh dấu đã thăm NGAY,
//            dist[v] = dist[u] + 1, rồi push v vào queue.
void bfs(int start) {
    for(int i = 1; i <= n; i++){
        dist[i] = -1;
    }

    queue<int> q;
    
    dist[start] = 0;
    visited[start] = true;
    q.push(start);

    while(!q.empty()){
        int u = q.front();
        q.pop();

        cout << u << ' ';

        for(int v : adj[u]){
            if(!visited[v]){
                visited[v] = true;
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
}

int main() {
    input();

    // --- Phần DFS ---
    resetVisited();
    cout << "DFS order: ";
    int cc = countComponents();
    cout << '\n';
    cout << "So thanh phan lien thong: " << cc << '\n';

    // --- Phần BFS ---
    resetVisited();
    cout << "BFS order tu " << s << ": ";
    bfs(s);
    cout << '\n';

    cout << "dist: ";
    for (int i = 1; i <= n; i++) cout << dist[i] << ' ';
    cout << '\n';

    return 0;
}