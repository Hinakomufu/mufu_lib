#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/graph/functional/functional(direct).hpp
#include <bits/stdc++.h>
#include "../graph.hpp"
using namespace std;

template<class T>
struct node_proxy;

template<class T>
struct cycle_proxy;

template<class T=long>
struct functional_graph:graph<T>{
    private:
        bool analyzed=false;
        vector<int> cycle_id;
        vector<int> cycle_pos;
        vector<int> dist_to_cycle;
        vector<int> cycle_ent;
        vector<int> cycle_len;
        vector<vector<int>> cycle_node;
        vector<int> cycle_represent;
        int cycle_cnt=0;

        static constexpr int LOG=63;
        vector<vector<int>> doubling;
        vector<vector<T>> doubling_cost;
        bool doubling_built=false;

        template<class U>
        friend struct node_proxy;
        template<class U>
        friend struct cycle_proxy;

        void analyze_cycles(){
            cycle_id.assign(this->node_count,-1);
            cycle_pos.assign(this->node_count,-1);
            dist_to_cycle.assign(this->node_count,-1);
            cycle_ent.assign(this->node_count,-1);
            cycle_len.clear();
            cycle_node.clear();
            cycle_represent.clear();
            cycle_cnt=0;
            for(int i=0;i<this->node_count;i++)
                assert(this->next[i].size()==1);
            vector<int> state(this->node_count,0);
            for(int start=0;start<this->node_count;start++){
                if(state[start]!=0) continue;
                int u=start;
                while(state[u]==0){
                    state[u]=1;
                    u=this->next[u][0].to;
                }
                if(state[u]==1){
                    vector<int> cyc;
                    int v=u;
                    int pos=0;
                    do{
                        cyc.push_back(v);
                        cycle_id[v]=cycle_cnt;
                        cycle_pos[v]=pos++;
                        dist_to_cycle[v]=0;
                        cycle_ent[v]=v;
                        state[v]=2;
                        v=this->next[v][0].to;
                    } while(v!=u);
                    int const L=static_cast<int>(cyc.size());
                    cycle_len.push_back(L);
                    cycle_node.push_back(cyc);
                    cycle_represent.push_back(cyc[0]);
                    cycle_cnt++;
                }
                queue<int> q;
                q.push(u);
                while(!q.empty()){
                    int const x=q.front();
                    q.pop();
                    for(auto const&e:this->prev[x]){
                        int const y=e.from;
                        if(state[y]==2) continue;
                        dist_to_cycle[y]=dist_to_cycle[x]+1;
                        cycle_id[y]=cycle_id[x];
                        cycle_pos[y]=-1;
                        cycle_ent[y]=cycle_ent[x];
                        state[y]=2;
                        q.push(y);
                    }
                }
            }
            analyzed=true;
        }

        using graph<T>::add_edge;

        void build_doubling(){
            doubling.assign(LOG,vector<int>(this->node_count,-1));
            doubling_cost.assign(LOG,vector<T>(this->node_count,T{}));
            for(int u=0;u<this->node_count;u++){
                assert(this->next[u].size()==1);
                doubling[0][u]=this->next[u][0].to;
                doubling_cost[0][u]=this->next[u][0].weight;
            }
            for(int k=1;k<LOG;k++){
                for(int u=0;u<this->node_count;u++){
                    int const mid=doubling[k-1][u];
                    doubling[k][u]=doubling[k-1][mid];
                    doubling_cost[k][u]=doubling_cost[k-1][u]+doubling_cost[k-1][mid];
                }
            }
            doubling_built=true;
        }

        int cycle_representative(int const cid){
            if(!analyzed) analyze_cycles();
            assert(0<=cid&&cid<cycle_cnt);
            return cycle_represent[cid];
        }

        int get_cycle_id(int const u){
            assert(0<=u&&u<this->node_count);
            if(!analyzed) analyze_cycles();
            return cycle_id[u];
        }

        int cycle_entry(int const u){
            assert(0<=u&&u<this->node_count);
            if(!analyzed) analyze_cycles();
            return cycle_ent[u];
        }

        vector<int> cycle_nodes_by_node(int const u,bool const sorted=false){
            assert(0<=u&&u<this->node_count);
            if(!analyzed) analyze_cycles();
            int const cid=cycle_id[u];
            if(cid==-1) return {};
            vector<int> res=cycle_node[cid];
            if(sorted) sort(res.begin(),res.end());
            return res;
        }

        vector<int> cycle_nodes_by_cycle_id(int const cid,bool const sorted=false){
            if(!analyzed) analyze_cycles();
            assert(0<=cid&&cid<cycle_cnt);
            return cycle_nodes_by_node(cycle_represent[cid],sorted);
        }

        int cycle_node_by_pos(int const cid,int const pos){
            if(!analyzed) analyze_cycles();
            assert(0<=cid&&cid<cycle_cnt);
            assert(0<=pos&&pos<cycle_len[cid]);
            return cycle_node[cid][pos];
        }

        int cycle_size_by_node(int const u){
            assert(0<=u&&u<this->node_count);
            if(!analyzed) analyze_cycles();
            int const cid=cycle_id[u];
            if(cid==-1) return -1;
            return cycle_len[cid];
        }

        int cycle_size_by_cycle_id(int const cid){
            if(!analyzed) analyze_cycles();
            assert(0<=cid&&cid<cycle_cnt);
            return cycle_len[cid];
        }

        bool same_component(int const u,int const v){
            assert(0<=u&&u<this->node_count);
            assert(0<=v&&v<this->node_count);
            if(!analyzed) analyze_cycles();
            return cycle_id[u]==cycle_id[v];
        }

        bool same_cycle(int const u,int const v){ return same_component(u,v)&&cycle_pos[u]!=-1&&cycle_pos[v]!=-1; }

        vector<int> reachable_nodes(int const u,bool const sorted=false){
            assert(0<=u&&u<this->node_count);
            if(!analyzed) analyze_cycles();
            vector<int> res;
            int x=u;
            while(x!=cycle_ent[u]){
                res.push_back(x);
                x=this->next[x][0].to;
            }
            int const cid=cycle_id[u];
            queue<int> q;
            bool found=false;
            for(int v:cycle_node[cid]){
                if(v==u) found=true;
                if(found) res.push_back(v);
                else q.push(v);
            }
            while(!q.empty()){
                res.push_back(q.front());
                q.pop();
            }
            if(sorted) sort(res.begin(),res.end());
            return res;
        }

        int reachable_count(int const u){
            assert(0<=u&&u<this->node_count);
            if(!analyzed) analyze_cycles();
            return dist_to_cycle[u]+cycle_len[cycle_id[u]];
        }

        bool reachable(int const u,int const v){
            assert(0<=u&&u<this->node_count);
            assert(0<=v&&v<this->node_count);
            if(!analyzed) analyze_cycles();
            if(cycle_id[u]!=cycle_id[v]) return false;
            if(cycle_pos[u]!=-1&&cycle_pos[v]!=-1) return true;
            if(cycle_pos[u]==-1&&cycle_pos[v]!=-1) return true;
            int x=u;
            while(x!=cycle_ent[u]){
                if(x==v) return true;
                x=this->next[x][0].to;
            }
            return false;
        }

        int distance(int const u,int const v){
            assert(0<=u&&u<this->node_count);
            assert(0<=v&&v<this->node_count);
            if(!analyzed) analyze_cycles();
            if(cycle_id[u]==cycle_id[v]){
                int const cid=cycle_id[u];
                int const L=cycle_len[cid];
                if(cycle_pos[u]==-1&&cycle_pos[v]==-1){
                    int x=u;
                    int d=0;
                    while(x!=cycle_ent[u]){
                        if(x==v) return d;
                        x=this->next[x][0].to;
                        d++;
                    }
                    return -1;
                }
                if(cycle_pos[u]==-1&&cycle_pos[v]!=-1){
                    int const entry=cycle_ent[u];
                    int const du=dist_to_cycle[u];
                    int const dv=(cycle_pos[v]-cycle_pos[entry]+L)%L;
                    return du+dv;
                }
                if(cycle_pos[u]!=-1&&cycle_pos[v]!=-1){ return (cycle_pos[v]-cycle_pos[u]+L)%L; }
            }
            return -1;
        }

        int distance_to_cycle(int const u){
            assert(0<=u&&u<this->node_count);
            if(!analyzed) analyze_cycles();
            return dist_to_cycle[u];
        }

        vector<int> restore_path(int const u,int const v){
            assert(0<=u&&u<this->node_count);
            assert(0<=v&&v<this->node_count);
            if(!analyzed) analyze_cycles();
            if(!reachable(u,v)) return {};
            vector<int> path;
            if(cycle_pos[u]!=-1&&cycle_pos[v]!=-1){
                const vector<int>&cyc=cycle_node[cycle_id[u]];
                int const L=static_cast<int>(cyc.size());
                int const pos_u=cycle_pos[u];
                int const pos_v=cycle_pos[v];
                path.push_back(u);
                for(int k=1;k<=(pos_v-pos_u+L)%L;k++){
                    int const idx=(pos_u+k)%L;
                    path.push_back(cyc[idx]);
                }
                return path;
            }
            if(cycle_pos[u]==-1&&cycle_pos[v]==-1){
                int x=u;
                while(true){
                    path.push_back(x);
                    if(x==v) return path;
                    x=this->next[x][0].to;
                }
            }
            if(cycle_pos[u]==-1&&cycle_pos[v]!=-1){
                int x=u;
                while(x!=cycle_ent[u]){
                    path.push_back(x);
                    x=this->next[x][0].to;
                }
                path.push_back(x);
                const vector<int>&cyc=cycle_node[cycle_id[u]];
                int const L=static_cast<int>(cyc.size());
                int const pos_entry=cycle_pos[x];
                int const pos_v=cycle_pos[v];
                for(int k=1;k<=(pos_v-pos_entry+L)%L;k++){
                    int const idx=(pos_entry+k)%L;
                    path.push_back(cyc[idx]);
                }
                return path;
            }
            return {};
        }

        int jump(int u,long k){
            assert(0<=u&&u<this->node_count);
            assert(k>=0);
            if(k==0) return u;
            if(!doubling_built) build_doubling();
            for(int b=0;k>0;b++,k>>=1){
                if(k&1){
                    assert(b<LOG);
                    u=doubling[b][u];
                }
            }
            return u;
        }

        T jump_cost(int u,long k){
            assert(0<=u&&u<this->node_count);
            assert(k>=0);
            if(k==0) return u;
            if(!doubling_built) build_doubling();
            T res{};
            for(int b=0;k>0;b++,k>>=1){
                if(k&1){
                    assert(b<LOG);
                    res+=doubling_cost[b][u];
                    u=doubling[b][u];
                }
            }
            return res;
        }

    public:
        explicit functional_graph(int const n)
            : graph<T>(n),
              cycle_id(n,-1),
              cycle_pos(n,-1),
              dist_to_cycle(n,-1),
              cycle_ent(n,-1){}

        node_proxy<T> node(int u);

        cycle_proxy<T> cycle(int cid);

        void add_direct_edge(int const u,int const v,T const w=T{1}){
            assert(0<=u&&u<this->node_count);
            assert(0<=v&&v<this->node_count);
            assert(this->next[u].empty());
            graph<T>::add_direct_edge(u,v,w);
            analyzed=false;
            doubling_built=false;
        }

        int cycle_count(){
            if(!analyzed) analyze_cycles();
            return cycle_cnt;
        }
};

template<class T>
struct node_proxy{
    functional_graph<T>&g;
    int u;
    node_proxy(functional_graph<T>&g_,int const u_): g(g_), u(u_){}
    explicit operator int() const{ return u; }
    int cycle_id() const{ return g.get_cycle_id(u); }
    cycle_proxy<T> cycle() const{ return g.cycle(g.get_cycle_id(u)); }
    int cycle_entry() const{ return g.cycle_entry(u); }
    node_proxy<T> cycle_entry_node() const{ return g.node(g.cycle_entry(u)); }
    int cycle_size() const{ return g.cycle_size_by_node(u); }
    int distance_to_cycle() const{ return g.distance_to_cycle(u); }
    vector<int> cycle_nodes(bool const sorted=false) const{ return g.cycle_nodes_by_node(u,sorted); }
    int reachable_count() const{ return g.reachable_count(u); }
    vector<int> reachable_nodes(bool const sorted=false) const{ return g.reachable_nodes(u,sorted); }
    bool same_component(int const v) const{ return g.same_component(u,v); }
    bool same_cycle(int const v) const{ return g.same_cycle(u,v); }
    bool reachable(int const v) const{ return g.reachable(u,v); }
    int distance(int const v) const{ return g.distance(u,v); }
    vector<int> restore_path(int const v) const{ return g.restore_path(u,v); }
    int jump(long k) const{ return g.jump(u,k); }
    node_proxy<T> jump_node(long k) const{ return g.node(g.jump(u,k)); }
    T jump_cost(long k) const{ return g.jump_cost(u,k); }
};

template<class T>
struct cycle_proxy{
    functional_graph<T>&g;
    int cid;
    cycle_proxy(functional_graph<T>&g_,int const cid_): g(g_), cid(cid_){}
    int id() const{ return cid; }
    vector<int> nodes(bool const sorted=false) const{ return g.cycle_nodes_by_cycle_id(cid,sorted); }
    int size() const{ return g.cycle_size_by_cycle_id(cid); }
    node_proxy<T> representative() const{ return g.node(g.cycle_representative(cid)); }
    node_proxy<T> operator[](int const pos) const{ return g.node(g.cycle_node_by_pos(cid,pos)); }
};

template<class T>
node_proxy<T> functional_graph<T>::node(int const u){
    assert(0<=u&&u<this->node_count);
    return node_proxy<T>(*this,u);
}

template<class T>
cycle_proxy<T> functional_graph<T>::cycle(int const cid){
    assert(0<=cid&&cid<cycle_count());
    return cycle_proxy<T>(*this,cid);
}


