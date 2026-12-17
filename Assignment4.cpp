#include <iostream>
#include <string>
#include <ctime>
using namespace std;
const string FULL_NAME = "hoor zulfiqar";
const string ROLL = "F24-0679";
string PLACES[10] = {"Home of " + FULL_NAME, "Place 2", "Place 3", "Place 4", "Place 5",
                     "Place 6", "Place 7", "Place 8", "Place 9", "Place 10"};
string LOC[7] = {"Location 0", "Location 1", "Location 2", "Location 3", "Location 4", "Location 5", "Location 6"};
struct Road { int a, b; double km; };
Road ROADS[] = {{0,1,0}, {0,2,0}, {1,2,0}, {1,3,0}, {2,4,0}, {3,4,0}, {3,5,0}, {4,6,0}, {5,6,0}, {2,5,0}};
string COURSE[6] = {"Programming Fundamentals", "OOP", "Data Structures", "Algorithms", "Database Systems", "Software Engineering"};
const int RR = 79;
const int M = 11 + RR % 5;               // 15
const int START = RR % 7, DEST = (RR + 3) % 7;
const int E = sizeof(ROADS) / sizeof(ROADS[0]);

void banner() {
    time_t now = time(0); tm *t = localtime(&now);
    char d[20], c[20];
    strftime(d, 20, "%d-%m-%Y", t); strftime(c, 20, "%H:%M:%S", t);
    cout << "========================================================\n"
         << "DATA STRUCTURES AND ALGORITHMS\nASSIGNMENT 4\n"
         << "Student Name : " << FULL_NAME << "\nRoll Number  : " << ROLL
         << "\nDate         : " << d << "\nTime         : " << c
         << "\n========================================================\n";
}
string readLine(const string &msg) { string s; cout << msg; getline(cin, s); return s; }
int readInt(const string &msg) {
    string s = readLine(msg);
    if (!cin) return 0;
    if (s.empty() || s.size() > 4 || s.find_first_not_of("0123456789") != string::npos) return -1;
    return stoi(s);
}

int asciiSum(const string &k) { int s = 0; for (unsigned char c : k) s += c; return s; }
int hashKey(const string &k) { return (asciiSum(k) + RR) % M; }

struct HNode { string key; HNode *next; };
struct Chain {
    HNode *t[20] = {}; int count = 0;
    bool search(const string &k) {
        for (HNode *p = t[hashKey(k)]; p; p = p->next) if (p->key == k) return true;
        return false;
    }
    void insert(const string &k) {
        if (search(k)) { cout << "Duplicate key.\n"; return; }
        int i = hashKey(k);
        cout << "Insert \"" << k << "\": ASCII=" << asciiSum(k) << ", index=" << i;
        if (t[i]) cout << "  ** COLLISION **";
        cout << "\n";
        HNode **p = &t[i];
        while (*p) p = &(*p)->next;
        *p = new HNode{k, nullptr}; count++;
    }
    void remove(const string &k) {
        HNode **p = &t[hashKey(k)];
        while (*p && (*p)->key != k) p = &(*p)->next;
        if (!*p) { cout << "Key not found.\n"; return; }
        HNode *old = *p; *p = old->next; delete old; count--;
        cout << "Deleted.\n";
    }
    void display() {
        for (int i = 0; i < M; i++) {
            cout << i << ": ";
            for (HNode *p = t[i]; p; p = p->next) cout << "[" << p->key << "] -> ";
            cout << "NULL\n";
        }
        cout << "Load factor = " << count << "/" << M << " = " << (double)count / M << "\n";
    }
};
void chainingDemo() {
    Chain h;
    cout << "\nTable size = " << M << "\n";
    for (int i = 0; i < 10; i++) h.insert(PLACES[i]);
    h.display();
    int c;
    do {
        c = readInt("\n1.Search 2.Delete 3.Display 4.Insert 0.Back: ");
        if (c == 1) { string k = readLine("Key: "); cout << (h.search(k) ? "FOUND at index " + to_string(hashKey(k)) : string("NOT FOUND")) << "\n"; }
        else if (c == 2) { h.remove(readLine("Key: ")); h.display(); }
        else if (c == 3) h.display();
        else if (c == 4) h.insert(readLine("Key: "));
    } while (c != 0);
}
void probingDemo() {
    string t[20]; int collisions = 0;
    for (int n = 0; n < 10; n++) {
        int i = hashKey(PLACES[n]), home = i;
        while (!t[i].empty()) { collisions++; cout << "Collision at " << i << " for " << PLACES[n] << "\n"; i = (i + 1) % M; }
        t[i] = PLACES[n];
        cout << PLACES[n] << ": home=" << home << ", placed at " << i << "\n";
    }
    for (int i = 0; i < M; i++) cout << i << ": " << (t[i].empty() ? "(empty)" : t[i]) << "\n";
    cout << "Total collisions = " << collisions << "\n";
}
struct TNode { int key; TNode *l, *r; };
TNode *insert(TNode *n, int k) {
    if (!n) return new TNode{k, nullptr, nullptr};
    if (k < n->key) n->l = insert(n->l, k); else if (k > n->key) n->r = insert(n->r, k);
    return n;
}
TNode *removeKey(TNode *n, int k) {
    if (!n) return nullptr;
    if (k < n->key) n->l = removeKey(n->l, k);
    else if (k > n->key) n->r = removeKey(n->r, k);
    else if (n->l && n->r) {
        TNode *s = n->r; while (s->l) s = s->l;      
        n->key = s->key; n->r = removeKey(n->r, s->key);
    } else { TNode *c = n->l ? n->l : n->r; delete n; return c; }
    return n;
}
void inorder(TNode *n) { if (n) { inorder(n->l); cout << n->key << " "; inorder(n->r); } }
void preorder(TNode *n) { if (n) { cout << n->key << " "; preorder(n->l); preorder(n->r); } }
void postorder(TNode *n) { if (n) { postorder(n->l); postorder(n->r); cout << n->key << " "; } }
int height(TNode *n) {
    if (!n) return -1;
    int a = height(n->l), b = height(n->r);
    return 1 + (a > b ? a : b);
}
void printTree(TNode *n, int depth, const string &tag) {
    if (!n) return;
    cout << string(depth * 4, ' ') << tag << n->key << "\n";
    printTree(n->l, depth + 1, "L: "); printTree(n->r, depth + 1, "R: ");
}
bool search(TNode *n, int k) {
    while (n && n->key != k) n = k < n->key ? n->l : n->r;
    return n != nullptr;
}
void bstDemo() {
    int key[10]; TNode *root = nullptr;
    cout << "Keys: ";
    for (int i = 0; i < 10; i++) { key[i] = (RR + 13 * i) % 100; cout << key[i] << " "; }
    cout << "\n";
    for (int i = 0; i < 10; i++) root = insert(root, key[i]);
    printTree(root, 0, "Root: ");
    cout << "Inorder  : "; inorder(root);
    cout << "\nPreorder : "; preorder(root);
    cout << "\nPostorder: "; postorder(root);
    TNode *a = root; while (a->l) a = a->l;
    TNode *b = root; while (b->r) b = b->r;
    cout << "\nHeight = " << height(root) << "\nSmallest = " << a->key << ", Largest = " << b->key
         << "\nSearch key_5 (" << key[5] << "): " << (search(root, key[5]) ? "FOUND" : "NOT FOUND")
         << "\n\nDeleting root " << key[0] << "\n";
    root = removeKey(root, key[0]);
    printTree(root, 0, "Root: ");
    cout << "Inorder  : "; inorder(root); cout << "\n";
}


struct Edge { int to; double km; Edge *next; };
Edge *adj[7];
void addEdge(int a, int b, double km) {
    Edge **p = &adj[a];
    while (*p && LOC[(*p)->to] < LOC[b]) p = &(*p)->next;
    *p = new Edge{b, km, *p};
}
bool buildGraph() {
    for (int i = 0; i < E; i++) {
        if (ROADS[i].km <= 0) return false;
        addEdge(ROADS[i].a, ROADS[i].b, ROADS[i].km);
        addEdge(ROADS[i].b, ROADS[i].a, ROADS[i].km);
    }
    return true;
}
void dfs(int u, bool seen[]) {
    seen[u] = true; cout << LOC[u] << " (" << u << ")  ";
    for (Edge *e = adj[u]; e; e = e->next) if (!seen[e->to]) dfs(e->to, seen);
}
void graphDemo() {
    for (int i = 0; i < 7; i++) cout << i << " = " << LOC[i] << "\n";
    cout << "\nAdjacency list\n";
    for (int i = 0; i < 7; i++) {
        cout << i << " " << LOC[i] << " -> ";
        for (Edge *e = adj[i]; e; e = e->next) cout << "[" << LOC[e->to] << ", " << e->km << " km] ";
        cout << "\n";
    }
    int q[7], f = 0, r = 0; bool seen[7] = {};
    q[r++] = START; seen[START] = true;
    cout << "\nBFS from " << START << ": ";
    while (f < r) {
        int u = q[f++]; cout << LOC[u] << " (" << u << ")  ";
        for (Edge *e = adj[u]; e; e = e->next) if (!seen[e->to]) { seen[e->to] = true; q[r++] = e->to; }
    }
    bool seen2[7] = {};
    cout << "\nDFS from " << START << ": "; dfs(START, seen2); cout << "\n";
}
struct Item { double d; int v; };
struct MinHeap {
    Item a[200]; int n = 0;
    bool less(Item x, Item y) { return x.d < y.d || (x.d == y.d && x.v < y.v); }
    void swapItems(int i, int j) { Item t = a[i]; a[i] = a[j]; a[j] = t; }
    void insert(Item x) {
        int i = n++; a[i] = x;
        while (i > 0 && less(a[i], a[(i - 1) / 2])) { swapItems(i, (i - 1) / 2); i = (i - 1) / 2; }
    }
    Item extractMin() {
        Item top = a[0]; a[0] = a[--n];
        int i = 0;
        while (true) {
            int s = i, l = 2 * i + 1, r = l + 1;
            if (l < n && less(a[l], a[s])) s = l;
            if (r < n && less(a[r], a[s])) s = r;
            if (s == i) break;
            swapItems(i, s); i = s;
        }
        return top;
    }
    void display() {
        cout << "Heap (distance,vertex): ";
        for (int i = 0; i < n; i++) cout << "(" << a[i].d << "," << a[i].v << ") ";
        cout << (n ? "\n" : "empty\n");
    }
};
void printPath(int prev[], int v) {
    if (prev[v] != -1) { printPath(prev, prev[v]); cout << " -> "; }
    cout << LOC[v];
}
void dijkstraDemo() {
    double dist[7]; int prev[7], ops = 0;
    for (int i = 0; i < 7; i++) { dist[i] = 1e18; prev[i] = -1; }
    MinHeap h;
    auto report = [&](const string &what, Item x) {
        if (++ops <= 5) { cout << "Op " << ops << ": " << what << " (" << x.d << "," << x.v << ")\n"; h.display(); }
    };
    dist[START] = 0;
    h.insert({0, START}); report("insert", {0, START});
    while (h.n > 0) {
        Item x = h.extractMin(); report("extractMin", x);
        if (x.d > dist[x.v]) continue;            // stale entry
        for (Edge *e = adj[x.v]; e; e = e->next)
            if (x.d + e->km < dist[e->to]) {
                dist[e->to] = x.d + e->km; prev[e->to] = x.v;
                Item y = {dist[e->to], e->to};
                h.insert(y); report("insert", y);
            }
    }
    cout << "\nShortest distances from " << LOC[START] << "\n";
    for (int i = 0; i < 7; i++) cout << i << " " << LOC[i] << ": " << dist[i] << " km\n";
    cout << "\nPath to " << LOC[DEST] << ": "; printPath(prev, DEST);
    cout << "\nTotal distance = " << dist[DEST] << " km\n";
}
bool dep[6][6];
void topoSort() {
    int in[6] = {}, q[6], f = 0, r = 0;
    for (int i = 0; i < 6; i++) for (int j = 0; j < 6; j++) if (dep[i][j]) in[j]++;
    for (int i = 0; i < 6; i++) cout << "Indegree of " << COURSE[i] << " = " << in[i] << "\n";
    cout << "Zero indegree: ";
    for (int i = 0; i < 6; i++) if (in[i] == 0) { q[r++] = i; cout << COURSE[i] << "; "; }
    cout << "\n";
    while (f < r) {
        int u = q[f++];
        cout << "Process " << COURSE[u] << "\n";
        for (int v = 0; v < 6; v++)
            if (dep[u][v]) {
                cout << "  indegree of " << COURSE[v] << " -> " << --in[v] << "\n";
                if (in[v] == 0) q[r++] = v;
            }
    }
    if (f < 6) { cout << "CYCLE DETECTED: processed " << f << " of 6. No valid ordering.\n"; return; }
    cout << "Topological order: ";
    for (int i = 0; i < 6; i++) cout << COURSE[q[i]] << (i < 5 ? " -> " : "\n");
}
void topoDemo() {
    int d[][2] = {{0,1}, {1,2}, {2,3}, {2,4}, {4,5}, {3,5}, {1,5}};
    for (int i = 0; i < 6; i++) for (int j = 0; j < 6; j++) dep[i][j] = false;
    cout << "Dependencies\n";
    for (int i = 0; i < 7; i++) {
        dep[d[i][0]][d[i][1]] = true;
        cout << i + 1 << ". " << COURSE[d[i][0]] << " -> " << COURSE[d[i][1]] << "\n";
    }
    topoSort();
    int c = readInt("\nEdge number (1-7) to reverse: ");
    if (c < 1 || c > 7) { cout << "Invalid edge.\n"; return; }
    dep[d[c-1][1]][d[c-1][0]] = true;
    cout << "Added " << COURSE[d[c-1][1]] << " -> " << COURSE[d[c-1][0]] << "\n";
    topoSort();
}

int main() {
    banner();
    bool ready = buildGraph();
    int c;
    do {
        c = readInt("\n1.Chaining 2.Linear Probing 3.BST 4.Graph BFS/DFS 5.Dijkstra 6.Topological Sort 0.Exit\nChoice: ");
        if (c == 1) chainingDemo();
        else if (c == 2) probingDemo();
        else if (c == 3) bstDemo();
        else if ((c == 4 || c == 5) && !ready) cout << "Enter your Google Maps distances in ROADS first.\n";
        else if (c == 4) graphDemo();
        else if (c == 5) dijkstraDemo();
        else if (c == 6) topoDemo();
    } while (c != 0 && cin);
}
