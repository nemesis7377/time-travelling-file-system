#include "bits/stdc++.h"
using namespace std;
void __print(int x) {cerr << x;}
void __print(long x) {cerr << x;}
void __print(long long x) {cerr << x;}
void __print(unsigned x) {cerr << x;}
void __print(unsigned long x) {cerr << x;}
void __print(unsigned long long x) {cerr << x;}
void __print(float x) {cerr << x;}
void __print(double x) {cerr << x;}
void __print(long double x) {cerr << x;}
void __print(char x) {cerr << '\'' << x << '\'';}
void __print(const char *x) {cerr << '\"' << x << '\"';}
void __print(const string &x) {cerr << '\"' << x << '\"';}
void __print(bool x) {cerr << (x ? "true" : "false");}
template<typename T, typename V>
void __print(const pair<T, V> &x) {cerr << '{'; __print(x.first); cerr << ','; __print(x.second); cerr << '}';}
template<typename T>
void __print(const T &x) {int f = 0; cerr << '{'; for (auto &i: x) cerr << (f++ ? "," : ""), __print(i); cerr << "}";}
void _print() {cerr << "]\n";}
template <typename T, typename... V>
void _print(T t, V... v) {__print(t); if (sizeof...(v)) cerr << ", "; _print(v...);}
template <typename T, typename V>
void mdebug(map<T,vector<V>>m){
    for(auto x:m){
        cerr << x.F << " : [ " ;
        for(auto c:x.S)
            cerr << c << " ";
        cerr << "]"<<endl ;
    }
}
#define debug(x...) cerr << "[" << #x << "] = ["; _print(x)
//#ifndef ONLINE_JUDGE
//#ifndef LOCAL
#define debug(x...) cerr << "[" << #x << "] = ["; _print(x)
//#else
//#define debug(x...)
//#endif
//#pragma GCC optimize "trapv"
#define int long long 
#define ld long double 
#define ff first
#define ss second
#define endl '\n' 
const int mod=1e9+7;
const int MX=1e9;
const int SIZE=1e5+7;
int ops=1;

struct TreeNode{
    int version_id; string content,message;
    time_t created_timestamp,snapshot_timestamp;
    TreeNode* parent;
    vector<TreeNode*>children;
    TreeNode(int id, string txt="", string msg="", TreeNode* par=nullptr){
        version_id=id;
        content=txt;
        message=msg;
        created_timestamp=time(nullptr);
        snapshot_timestamp=0;
        parent=par;
    }
};

struct HashMap{
    vector<vector<pair<int,TreeNode*>>>table;
    HashMap(){
        table.resize(SIZE);
    }
    void put(int key, TreeNode* val){
        for(auto &[key1,val1]:table[key%SIZE]){
            if(key1==key){
                val1=val;
                return;
            }
        }
        table[key%SIZE].push_back({key,val});
    }
    TreeNode* get(int key){
        for(auto &[key1,val1]:table[key%SIZE]){
            if(key1==key){
                return val1;
            }
        }
    }
};

struct File{
    TreeNode* root;
    TreeNode* active_version;
    HashMap version_map;
    int total_versions;
    int modified;
    File(string name){
        root=new TreeNode(0,"","initial snapshot",nullptr);
        root->snapshot_timestamp=time(0);
        active_version=root;
        version_map.put(0,root);
        total_versions=1;
        modified=0;
    }
};

struct HashMapString{
    vector<vector<pair<string,File*>>>table;
    HashMapString(){
        table.resize(SIZE);
    }
    int hash_f(string s){
        int p=31,h=0,ind=1;
        for(int i=0;i<s.size();i++){
            h+=((s[i]-'a'+1+SIZE)*ind);
            h%=SIZE;
            ind*=p;
            ind%=SIZE;
        }
        return h;
    }
    void put(string keystr, File* val){
        int key=hash_f(keystr);
        for(auto &[key1,val1]:table[key]){
            if(key1==keystr){
                val1=val;
                return;
            }
        }
        table[key%SIZE].push_back({keystr,val});
    }
    File* get(string keystr){
        int key=hash_f(keystr);
        for(auto &[key1,val1]:table[key]){
            if(key1==keystr){
                return val1;
            }
        }
        return nullptr;
    }
};

struct MapStringInt{
    vector<vector<pair<string,int>>>table;
    MapStringInt(){
        table.resize(SIZE);
    }
    int hash_f(string s){
        int p=31,h=0,ind=1;
        for(int i=0;i<s.size();i++){
            h+=((s[i]-'a'+1+SIZE)*ind);
            h%=SIZE;
            ind*=p;
            ind%=SIZE;
        }
        return h;
    }
    void put(string keystr, int val){
        int key=hash_f(keystr);
        for(auto &[key1,val1]:table[key]){
            if(key1==keystr){
                val1=val;
                return;
            }
        }
        table[key%SIZE].push_back({keystr,val});
    }
    int get(string keystr){
        int key=hash_f(keystr);
        for(auto &[key1,val1]:table[key]){
            if(key1==keystr){
                return val1;
            }
        }
        return -1;
    }
    vector<pair<int,string>>maparr(){
        vector<pair<int,string>>ans;
        for(auto x:table){
            for(auto y:x){
                ans.push_back({y.ss,y.ff});
            }
        }
        sort(ans.begin(),ans.end());
        reverse(ans.begin(),ans.end());
        return ans;
    }
};

struct Heap{
    vector<pair<int,string>> heap;
    void trickleup(int idx){
        while(idx){
            int par=(idx-1)/2;
            if(heap[idx].ff>heap[par].ff){
                swap(heap[idx],heap[par]);
                idx=par;
            } 
            else{
                break;
            }
        }
    }
    void trickledown(int idx){
        int n=heap.size();
        while(true){
            int l=idx*2+1;
            int r=idx*2+2;
            int large=idx;
            if(l<n&&heap[l].ff>heap[large].ff){
                large=l;
            }
            if(r<n&&heap[r].ff>heap[large].ff){
                large=r;
            }
            if(large!=idx){
                swap(heap[large],heap[idx]);
                idx=large;
            }
            else{
                break;
            }
        }
    }
    void push(pair<int,string>x){
        heap.push_back(x);
        trickleup(heap.size()-1);
    }
    void pop(){
        if(!heap.size()){
            return;
        }
        heap[0]=heap.back();
        heap.pop_back();
        trickledown(0);
    }
    pair<int,string>top(){
        return heap[0];
    }
    bool is_empty(){
        return (heap.size()==0);
    }
    vector<pair<int,string>>heaparr(){
        return heap;
    }
};

struct FileMangager{
    HashMapString files;
    Heap recentheap,biggestheap;
    void fileupdates(string filename){
        File* f=files.get(filename);
        f->modified=ops++;
        recentheap.push({f->modified,filename});
        biggestheap.push({f->total_versions,filename});
    }
    void create(string filename){
        File* f=new File(filename);
        files.put(filename,f);
        cout << "file " << filename << " created" << endl;
        fileupdates(filename);
    }
    void read(string filename){
        File* f=files.get(filename);
        auto ver=f->active_version;
        cout << ver->content << endl;
    }
    void insert(string filename, string content){
        File* f=files.get(filename);
        auto ver=f->active_version;
        if(ver->snapshot_timestamp){ 
            auto node_new=new TreeNode(f->total_versions,ver->content+content,"",ver);
            ver->children.push_back(node_new);
            f->active_version=node_new;
            f->version_map.put(node_new->version_id,node_new);
            f->total_versions++;
        }
        else{
            ver->content+=content;
        }
        fileupdates(filename);
    }
    void update(string filename, string content){
        File* f=files.get(filename);
        auto ver=f->active_version;
        if(ver->snapshot_timestamp){
            auto node_new=new TreeNode(f->total_versions,content,"",ver);
            ver->children.push_back(node_new);
            f->active_version=node_new;
            f->version_map.put(node_new->version_id,node_new);
            f->total_versions++;
        } 
        else{
            ver->content=content;
        }
        fileupdates(filename);
    }
    void snapshot(string filename, string msg){
        File* f=files.get(filename);
        auto ver=f->active_version;
        ver->snapshot_timestamp=time(0);
        ver->message=msg;
        fileupdates(filename);
    }
    void rollback(string filename, int versionID=-1){
        File* f=files.get(filename);
        // auto ver=f->active_version;
        if(versionID==-1){
            f->active_version=f->active_version->parent;
        } 
        else{
            auto node=f->version_map.get(versionID);
            f->active_version=node;
        }
        fileupdates(filename);
    }
    void history(string filename){
        File* f=files.get(filename);
        auto ver=f->active_version;
        vector<TreeNode*>ss;
        while(ver){
            if(ver->snapshot_timestamp!=0){
                ss.push_back(ver);
            }
            ver=ver->parent;
        }
        reverse(ss.begin(),ss.end());
        for(auto x:ss){
            cout << "id: " << x->version_id << " | time: " << ctime(&x->snapshot_timestamp) << " |message: " << x->message << endl;
        }
    }
    void recentfiles(int num){
        vector<pair<int,string>>v=recentheap.heaparr();
        MapStringInt best;
        for(auto [val,key]:v){
            int mx=best.get(key);
            mx=max(mx,val);
            best.put(key,mx);
        }
        vector<pair<int,string>>arr=best.maparr();
        for(int i=0;i<min((int)arr.size(),num);i++){
            cout << arr[i].ss << endl;
        }
    }
    void biggesttrees(int num){
        vector<pair<int,string>>v=biggestheap.heaparr();
        MapStringInt best;
        for(auto [val,key]:v){
            int mx=best.get(key);
            mx=max(mx,val);
            best.put(key,mx);
        }
        vector<pair<int,string>>arr=best.maparr();
        for(int i=0;i<min((int)arr.size(),num);i++){
            cout << arr[i].ss << " (" << arr[i].ff << " versions)"<<  endl;
        }
    }
};

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    FileMangager fm;
    string query;
    while(cin>>query){
        if(query=="CREATE"){
            string filename;cin>>filename;
            fm.create(filename);
        }
        else if(query=="READ"){
            string filename;cin>>filename;
            fm.read(filename);
        }
        else if(query=="INSERT"){
            string filename,content;cin>>filename;
            getline(cin,content); 
            content.erase(0,1);
            fm.insert(filename,content);
        }
        else if(query=="UPDATE"){
            string filename,content;cin>>filename;
            getline(cin,content); 
            content.erase(0,1);
            fm.update(filename,content);
        }
        else if(query=="SNAPSHOT"){
            string filename,msg;cin>>filename;
            getline(cin,msg);
            msg.erase(0,1);
            fm.snapshot(filename,msg);
        }
        else if(query=="ROLLBACK"){
            string filename,id;cin>>filename;
            getline(cin,id);
            if(id.empty()){
                fm.rollback(filename);
            }
            else{
                fm.rollback(filename,stoi(id));
            }
        }
        else if(query=="HISTORY"){
            string filename;cin>>filename;
            fm.history(filename);
        }
        else if(query=="RECENT_FILES"){
            int num;cin>>num;
            fm.recentfiles(num);
        }
        else if(query=="BIGGEST_TREES"){
            int num;cin>>num;
            fm.biggesttrees(num);
        }
    }
    return 0;
}