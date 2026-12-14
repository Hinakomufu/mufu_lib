#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/graph/graph.hpp
#include <bits/stdc++.h>
#include "edge.hpp"
using namespace std;

template<typename T=long>
struct graph{
    int node_count;
    int edge_count=0;
    vector<vector<edge<T>>> next;
    vector<vector<edge<T>>> prev;
    vector<edge<T>> edges;
    explicit graph(int const n): node_count(n), next(n), prev(n){}

    void add_edge(int const u,int const v,T const w=T{1},bool const undirected=true){
        int const id=edge_count++;
        edges.emplace_back(u,v,w,id);
        next[u].emplace_back(u,v,w,id);
        prev[v].emplace_back(u,v,w,id);
        if(undirected){
            next[v].emplace_back(v,u,w,id);
            prev[u].emplace_back(v,u,w,id);
        }
    }

    void add_direct_edge(int const u,int const v,T const w=T{1}){ add_edge(u,v,w,false); }

    int edge_degree(int const u) const{ return static_cast<int>(next[u].size()); }

    int bfs(int const start,vector<int>&walk,vector<int>*parent=nullptr) const{
        if(start<0||start>=node_count) return -1;
        if(walk.size()!=node_count) return -1;
        if(walk[start]!=-1) return -1;
        if(parent!=nullptr&&parent->size()!=node_count)parent->assign(node_count,-1);
        int res=0;
        queue<int> que;
        que.push(start);
        walk[start]=0;
        while(!que.empty()){
            int const u=que.front();
            que.pop();
            for(auto const&e:next[u]){
                int const v=e.to;
                if(walk[v]!=-1) continue;
                walk[v]=walk[u]+1;
                if(parent!=nullptr)(*parent)[v]=u;
                res=max(res,walk[v]);
                que.push(v);
            }
        }
        return res;
    }

    void bfs_all(vector<int>&walk,vector<int>*parent=nullptr) const{
        if(walk.size()!=node_count)walk.assign(node_count,-1);
        if(parent!=nullptr)parent->assign(node_count,-1);
        for(int i=0;i<node_count;++i)bfs(i,walk,parent);
    }

    int dfs(int const start,vector<int>&walk,vector<int>*parent=nullptr) const{
        if(start<0||start>=node_count) return -1;
        if(walk.size()!=node_count) return -1;
        if(walk[start]!=-1) return -1;
        if(parent!=nullptr&&parent->size()!=node_count)parent->assign(node_count,-1);
        int res=0;
        vector<int> st;
        st.push_back(start);
        walk[start]=0;
        while(!st.empty()){
            int const u=st.back();
            st.pop_back();
            for(auto const&e:next[u]){
                int const v=e.to;
                if(walk[v]!=-1) continue;
                walk[v]=walk[u]+1;
                if(parent!=nullptr)(*parent)[v]=u;
                res=max(res,walk[v]);
                st.push_back(v);
            }
        }
        return res;
    }

    void dfs_all(vector<int>&walk,vector<int>*parent=nullptr) const{
        if(walk.size()!=node_count)walk.assign(node_count,-1);
        if(parent!=nullptr)parent->assign(node_count,-1);
        for(int i=0;i<node_count;++i)dfs(i,walk,parent);
    }

    int walk_count(vector<int> const&walk) const{
        int res=0;
        for(int i=0;i<node_count;++i)if(walk[i]!=-1) res++;
        return res;
    }

    vector<long> dijkstra_all(int const start,vector<int>*parent=nullptr) const{
        constexpr long INF=4e18;
        vector<long> dist(node_count,INF);
        if(start<0||start>=node_count) return dist;
        if(parent!=nullptr)parent->assign(node_count,-1);
        priority_queue<pair<long,int>,vector<pair<long,int>>,greater<>> pq;
        dist[start]=0;
        pq.push({0,start});
        while(!pq.empty()){
            auto [d,u]=pq.top();
            pq.pop();
            if(d>dist[u]) continue;
            for(auto const&e:next[u]){
                int const v=e.to;
                long const w=static_cast<long>(e.weight);
                if(dist[v]>d+w){
                    dist[v]=d+w;
                    if(parent!=nullptr)(*parent)[v]=u;
                    pq.push({dist[v],v});
                }
            }
        }
        return dist;
    }

    long dijkstra_one(int const start,int const goal,vector<int>*parent=nullptr) const{
        constexpr long INF=4e18;
        if(start<0||start>=node_count) return INF;
        if(goal<0||goal>=node_count) return INF;
        vector<long> dist(node_count,INF);
        if(parent!=nullptr)parent->assign(node_count,-1);
        priority_queue<pair<long,int>,vector<pair<long,int>>,greater<>> pq;
        dist[start]=0;
        pq.push({0,start});
        while(!pq.empty()){
            auto [d,u]=pq.top();
            pq.pop();
            if(d>dist[u]) continue;
            if(u==goal) return d;
            for(auto const&e:next[u]){
                int const v=e.to;
                long const w=static_cast<long>(e.weight);
                if(dist[v]>d+w){
                    dist[v]=d+w;
                    if(parent!=nullptr)(*parent)[v]=u;
                    pq.push({dist[v],v});
                }
            }
        }

        return INF;
    }

    vector<long> bfs01(int const start,vector<int>*parent=nullptr) const{
        constexpr long INF=4e18;
        vector<long> dist(node_count,INF);
        if(start<0||start>=node_count) return dist;
        if(parent!=nullptr)parent->assign(node_count,-1);
        deque<int> dq;
        dist[start]=0;
        dq.push_front(start);
        while(!dq.empty()){
            int const u=dq.front();
            dq.pop_front();
            for(auto const&e:next[u]){
                int const v=e.to;
                long const w=static_cast<long>(e.weight);
                if(dist[v]>dist[u]+w){
                    dist[v]=dist[u]+w;
                    if(parent!=nullptr)(*parent)[v]=u;
                    if(w==0)dq.push_front(v);
                    else dq.push_back(v);
                }
            }
        }
        return dist;
    }

    static vector<int> restore_path(int const start,int const goal,vector<int> const&parent){
        int const sz=static_cast<int>(parent.size());
        if(start<0||start>=sz) return {};
        if(goal<0||goal>=sz) return {};
        vector<int> res;
        int cur=goal;
        for(int i=0;i<sz&&cur!=-1;++i){
            res.push_back(cur);
            if(cur==start){
                reverse(res.begin(),res.end());
                return res;
            }
            cur=parent[cur];
        }
        return {};
    }

    vector<int> cycle_edges() const{
        vector<int> state(node_count,0);
        vector<int> parent(node_count,-1);
        vector<int> parent_edge(node_count,-1);
        for(int start=0;start<node_count;++start){
            if(state[start]!=0) continue;
            vector<pair<int,int>> st;
            state[start]=1;
            st.emplace_back(start,0);
            while(!st.empty()){
                int const u=st.back().first;
                int&i=st.back().second;
                if(i==static_cast<int>(next[u].size())){
                    state[u]=2;
                    st.pop_back();
                    continue;
                }
                auto const&e=next[u][i++];
                int const v=e.to;
                int const eid=e.id;
                if(eid==parent_edge[u]) continue;
                if(state[v]==0){
                    state[v]=1;
                    parent[v]=u;
                    parent_edge[v]=eid;
                    st.emplace_back(v,0);
                } else if(state[v]==1){
                    vector<int> res;
                    int cur=u;
                    while(cur!=v){
                        if(cur==-1) return {};
                        res.push_back(parent_edge[cur]);
                        cur=parent[cur];
                    }
                    reverse(res.begin(),res.end());
                    res.push_back(eid);
                    return res;
                }
            }
        }
        return {};
    }

    vector<int> restore_nodes_from_edges(vector<int> const&edges_vector) const{
        int const sz=static_cast<int>(edges_vector.size());
        if(sz==0) return {};
        for(int const eid:edges_vector)if(eid<0||eid>=edge_count) return {};
        auto const [a,b]=pair{
                edges[edges_vector[0]].from,
                edges[edges_vector[0]].to
                };
        if(sz==1){
            if(a==b) return {a,a};
            return {};
        }
        auto const&second=edges[edges_vector[1]];
        int start,cur;
        if(second.from==a||second.to==a){
            start=b;
            cur=a;
        } else if(second.from==b||second.to==b){
            start=a;
            cur=b;
        } else return {};

        vector<int> res;
        res.push_back(start);
        res.push_back(cur);
        for(int i=1;i<sz;++i){
            auto const&e=edges[edges_vector[i]];
            int nxt;
            if(e.from==cur) nxt=e.to;
            else if(e.to==cur) nxt=e.from;
            else return {};

            res.push_back(nxt);
            cur=nxt;
        }
        if(cur!=start) return {};
        return res;
    }

    vector<int> restore_edges_from_nodes(vector<int> const&nodes_vector) const{
        int const sz=static_cast<int>(nodes_vector.size());
        if(sz<2) return {};
        vector<int> res;
        res.reserve(sz-1);
        for(int i=0;i<sz-1;++i){
            int const u=nodes_vector[i];
            int const v=nodes_vector[i+1];
            if(u<0||u>=node_count) return {};
            if(v<0||v>=node_count) return {};
            int eid=-1;
            for(auto const&e:next[u]){
                if(e.to==v){
                    eid=e.id;
                    break;
                }
            }
            if(eid==-1) return {};
            res.push_back(eid);
        }
        return res;
    }

    void debug() const{
        for(int u=0;u<node_count;++u){
            for(auto const&e:next[u]){
                cout<<e.from<<" -> "<<e.to<<" : "<<e.weight<<" (id="<<e.id<<")\n";
            }
        }
    }
};


