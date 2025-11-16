struct SuffixTree {
    struct node {
        int l=0, r=0, par=-1, link=-1,isleaf=-1; // [l,r)
        map<char, int> next;
        node(int l=0, int r=0,int par=-1,int isleaf=-1) : l(l),r(r),par(par),isleaf(isleaf) {
            next.clear();
        }
    };
    int e=1,last=1,i=0,tot=1;
    string s="";
    vector<int> J;
    vector<node> t;
    SuffixTree() : J(2),t(2) {}

    inline int getr(int id) { return t[id].isleaf != -1 ? e : t[id].r; }
    inline int getlen(int id) { return getr(id) - t[id].l; }
    void addchar(char c) {
        J.push_back(0); s += c; 
        if (sz(s)==1) {
            t[0].next[s[0]] = 1;
            t[1] = node(0,1,0,0);
            J[1] = 0; tot = 1; e = 1; last = 1;
            return;
        }
        i++;
        int pre = last; 
        for (int j = J[i]+1; j <= i; ++j) { 
            int cur = pre; J[i+1] = j; int g = 0;
            if (t[cur].isleaf == -1 && t[cur].link != -1) { 
                cur = t[cur].link;
            } else {
                if (cur) g = getlen(cur), cur = t[cur].par; 
                if (cur) cur = t[cur].link; 
                if (!cur) g = i-j;
                while (g > 0) g -= getlen(cur = t[cur].next[s[i-g]]);            
            }
            if ((!g && t[cur].next[s[i]]) || (g && s[getr(cur)+g] == s[i])) {
                if (!g) t[pre].link = cur, pre = cur;
                J[i+1] = j-1; break;
            }
            if (g) {
                int fa = t[cur].par;
                t.push_back(node(t[cur].l,getr(cur)+g,fa)); tot++;
                t[fa].next[s[t[tot].l]] = tot;
                t[tot].next[s[getr(cur)+g]] = cur;
                t[cur].l = getr(cur)+g;
                t[cur].par = tot;
                cur = tot;
            }
            t[pre].link = cur;
            pre = cur;
            t.push_back(node(i,i+1,cur,j)); tot++;
            last = tot;
            t[cur].next[s[i]] = tot; 
        }
        e++;
    }
};