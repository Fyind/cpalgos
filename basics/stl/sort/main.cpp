sort(A+1, A+n+1);  // sort for array in [1,n] from small to big
sort(A.begin()+1, A.end()); // for vector
sort(A.begin(), A.end(), greater<>()); // from big to small

bool cmp(int a, int b) { return a > b; } 
sort(A.begin(), A.end(), cmp); // use cmp

sort(A.begin(), A.end()); // for struct if < is defined