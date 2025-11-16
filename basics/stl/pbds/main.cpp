#include <bits/extc++.h>
using namespace __gnu_pbds;

tree<pii,null_type,less<pii>,rb_tree_tag,tree_order_statistics_node_update> tr;
pii //type to store
null_type //no map
less<pii> //form small to big
rb_tree_tag //red black tree
tree_order_statistics_node_update // update method
tr.insert({x,y}); // insert
tr.erase({x,y}); // erase
tr.order_of_key({x,y}); // get rank
tr.find_by_order(x); // kth smallest value
tr.join(b); // merge b to r
tr.split(v,b); // split for tr: <= v b: > v 
tr.lower_bound(x); 
tr.upper_bound(x); 

// support for multiple value
tree<ll, null_type, less<ll>, rb_tree_tag, tree_order_statistics_node_update> bbt;
int sz;
#define ins(k) (bbt.insert((k<<20)+(++sz)))
#define del(k) (bbt.erase(bbt.lower_bound(k<<20)))
#define rk(k) (bbt.order_of_key(k<<20)+1)
#define kth(k) ((*bbt.find_by_order(k-1))>>20)
#define lower(k) ((*--bbt.lower_bound(k<<20))>>20)
#define upper(k) ((*bbt.upper_bound((k<<20)+n))>>20)

// hash table
gp_hash_table<int,bool> h;
