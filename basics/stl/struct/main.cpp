struct Node {
    int val, x, y;
    Node(int val, int x, int y) : val(val), x(x), y(y) {} // init values
    bool operator<(const Node& other) const { // define <
        if (val == other.val) return x < other.x;
        return val < other.val;
    }
} na, nb;  // == Node na,nb;
vector<Node> A;
A.push_back({3, 4, 5}); // fast init

#define pii pair<int, int>  
pii a = {1, 3};
auto [x, y] = a;