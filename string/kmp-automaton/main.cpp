struct KMP {
  string t;
  vector<int> f;
  int s = 0; // #matches
  KMP(string &t) : t(t), f(sz(t)+1) {
    for (int i = 1, j = f[i];i < sz(t); ++i) {
      while (j && t[i] != t[j]) j = f[j];
      j = f[i+1] = t[i] == t[j] ? j + 1 : 0;
    }
  } 
  void add(char c) {
    while (s && c != t[s]) s = f[s];
    if (c == t[s]) s++;
  }
};