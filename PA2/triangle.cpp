#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
    Point(int x = 0, int y = 0) : x(x), y(y) {}
};

// 计算叉积 (o->a) × (o->b)
int cross(const Point& o, const Point& a, const Point& b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

// 判断顶点是否为reflex顶点（内角≥π）
bool is_reflex(const Point& prev, const Point& curr, const Point& next) {
    return cross(prev, curr, next) < 0;
}

vector<vector<Point>> triangulate_monotone_polygon(const vector<Point>& polygon) {
    int n = polygon.size();
    vector<vector<Point>> triangles;
    
    // 找到x坐标最小和最大的顶点来确定两条链
    int leftmost = 0, rightmost = 0;
    for (int i = 1; i < n; i++) {
        if (polygon[i].x < polygon[leftmost].x) leftmost = i;
        if (polygon[i].x > polygon[rightmost].x) rightmost = i;
    }
    
    // 将多边形顶点按x坐标排序（实际上需要保持链的顺序）
    // 对于x-单调多边形，我们可以从leftmost到rightmost分为两条链
    
    // 创建两条链：上链和下链
    vector<int> upper_chain, lower_chain;
    
    // 从leftmost到rightmost（顺时针）是上链
    int i = leftmost;
    while (i != rightmost) {
        upper_chain.push_back(i);
        i = (i + 1) % n;
    }
    upper_chain.push_back(rightmost);
    
    // 从leftmost到rightmost（逆时针）是下链  
    i = leftmost;
    while (i != rightmost) {
        lower_chain.push_back(i);
        i = (i - 1 + n) % n;
    }
    lower_chain.push_back(rightmost);
    reverse(lower_chain.begin(), lower_chain.end());
    
    // 合并两条链，按x坐标排序
    vector<int> sorted_vertices;
    int u = 0, l = 0;
    while (u < upper_chain.size() && l < lower_chain.size()) {
        if (polygon[upper_chain[u]].x < polygon[lower_chain[l]].x) {
            sorted_vertices.push_back(upper_chain[u++]);
        } else if (polygon[upper_chain[u]].x > polygon[lower_chain[l]].x) {
            sorted_vertices.push_back(lower_chain[l++]);
        } else {
            // x坐标相等，按y坐标排序
            if (polygon[upper_chain[u]].y > polygon[lower_chain[l]].y) {
                sorted_vertices.push_back(upper_chain[u++]);
            } else {
                sorted_vertices.push_back(lower_chain[l++]);
            }
        }
    }
    while (u < upper_chain.size()) sorted_vertices.push_back(upper_chain[u++]);
    while (l < lower_chain.size()) sorted_vertices.push_back(lower_chain[l++]);
    
    // 三角剖分算法
    stack<int> st;
    st.push(sorted_vertices[0]);
    st.push(sorted_vertices[1]);
    
    for (int i = 2; i < n - 1; i++) {
        int current = sorted_vertices[i];
        int top = st.top();
        st.pop();
        
        // 判断current和top是否在同一条链上
        bool same_chain = false;
        for (int idx : upper_chain) {
            if (idx == current) {
                for (int jdx : upper_chain) {
                    if (jdx == top) {
                        same_chain = true;
                        break;
                    }
                }
                break;
            }
        }
        if (!same_chain) {
            for (int idx : lower_chain) {
                if (idx == current) {
                    for (int jdx : lower_chain) {
                        if (jdx == top) {
                            same_chain = true;
                            break;
                        }
                    }
                    break;
                }
            }
        }
        
        if (!same_chain) {
            // 情况1：不同链
            while (!st.empty()) {
                int popped = st.top();
                st.pop();
                triangles.push_back({polygon[popped], polygon[top], polygon[current]});
            }
            st.push(top);
            st.push(current);
        } else {
            // 情况2：同一条链
            if (st.empty()) {
                st.push(top);
                st.push(current);
                continue;
            }
            
            int second_top = st.top();
            Point prev = polygon[second_top];
            Point curr = polygon[top];
            Point next = polygon[current];
            
            if (is_reflex(prev, curr, next)) {
                // 情况2(a)：reflex顶点
                st.push(top);
                st.push(current);
            } else {
                // 情况2(b)：非reflex顶点
                while (!st.empty()) {
                    int popped = top;
                    st.pop();
                    if (st.empty()) break;
                    
                    top = st.top();
                    st.pop();
                    
                    triangles.push_back({polygon[top], polygon[popped], polygon[current]});
                    
                    if (st.empty()) {
                        st.push(top);
                        break;
                    }
                    
                    second_top = st.top();
                    prev = polygon[second_top];
                    curr = polygon[top];
                    next = polygon[current];
                    
                    if (is_reflex(prev, curr, next)) {
                        st.push(top);
                        break;
                    }
                }
                st.push(current);
            }
        }
    }
    
    // 处理最后一个顶点
    if (!st.empty()) {
        int current = sorted_vertices[n - 1];
        while (st.size() > 1) {
            int top = st.top();
            st.pop();
            int second_top = st.top();
            triangles.push_back({polygon[second_top], polygon[top], polygon[current]});
        }
    }
    
    return triangles;
}

int main() {
    int n;
    cin >> n;
    
    vector<Point> polygon;
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        polygon.push_back(Point(x, y));
    }
    
    vector<vector<Point>> triangles = triangulate_monotone_polygon(polygon);
    
    // 输出三角形
    for (const auto& triangle : triangles) {
        for (const auto& p : triangle) {
            cout << p.x << " " << p.y << " ";
        }
        cout << endl;
    }
    
    return 0;
}