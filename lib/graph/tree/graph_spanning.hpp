#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/graph/tree/graph_spanning.hpp
#include "../graph.hpp"
#include "tree.hpp"

using namespace std;

template<typename T=long>
struct spanning_info{
    private:
        vector<int> tree_to_graph; // tree_eid -> graph_eid
        vector<int> graph_to_tree; // graph_eid -> tree_eid
        T total_weight{};
    public:
        tree_hld<T> tree;

        explicit spanning_info(int n,int root,int const m):graph_to_tree(m,-1),tree(n,root){}

        int graph_edge_id(int const tree_eid) const{
            assert(0<=tree_eid&&tree_eid<static_cast<int>(tree_to_graph.size()));
            return tree_to_graph[tree_eid];
        }

        int tree_edge_id(int const graph_eid) const{
            assert(0<=graph_eid&&graph_eid<static_cast<int>(graph_to_tree.size()));
            return graph_to_tree[graph_eid];
        }

        bool contains(int const graph_eid) const{ return tree_edge_id(graph_eid)!=-1; }

        void add_edge(int const u,int const v,T const&w,int const graph_eid){
            assert(0<=graph_eid&&graph_eid<static_cast<int>(graph_to_tree.size()));
            assert(graph_to_tree[graph_eid]==-1);
            int const tree_eid=tree.edge_size();
            tree.add_edge(u,v,w);
            tree_to_graph.push_back(graph_eid);
            graph_to_tree[graph_eid]=tree_eid;
            total_weight+=w;
        }

        T weight_sum() const{return total_weight;}
        int edge_size() const{return static_cast<int>(tree_to_graph.size());}
};

template<typename T=long>
struct graph_spanning{
    const graph<T>&gr;

    explicit graph_spanning(graph<T> const&g): gr(g){}

    spanning_info<T> dfs_tree_info(int const root=0) const{
        assert(0<=root&&root<gr.node_count);
        spanning_info res(gr.node_count,root,gr.edge_count);
        vector<bool> visited(gr.node_count,false);
        vector<pair<int,int>> st;
        visited[root]=true;
        st.emplace_back(root,0);
        while(!st.empty()){
            auto&[u,idx]=st.back();
            if(idx==static_cast<int>(gr.next[u].size())){
                st.pop_back();
                continue;
            }
            auto const&e=gr.next[u][idx++];
            int const v=e.to;
            if(visited[v])continue;
            visited[v]=true;
            res.add_edge(u,v,e.weight,e.id);
            st.emplace_back(v,0);
        }
        return res;
    }

    spanning_info<T> bfs_tree_info(int const root=0) const{
        assert(0<=root&&root<gr.node_count);
        spanning_info res(gr.node_count,root,gr.edge_count);
        vector<bool> visited(gr.node_count,false);
        queue<int> q;
        q.push(root);
        visited[root]=true;
        while(!q.empty()){
            int const u=q.front();
            q.pop();
            for(auto const&e:gr.next[u]){
                int const v=e.to;
                if(visited[v])continue;
                visited[v]=true;
                res.add_edge(u,v,e.weight,e.id);
                q.push(v);
            }
        }
        return res;
    }
};


