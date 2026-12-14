#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/graph/tree/graph_spanning_kruskal.hpp
#include "graph_spanning.hpp"
#include "../unionfind/unionfind.hpp"

template<typename T=long>
struct graph_spanning_kruskal{
    const graph<T>&gr;
    explicit graph_spanning_kruskal(graph<T> const&g): gr(g){}

    spanning_info<T> minimum_tree_info() const{
        spanning_info<T> res(gr.node_count,0,gr.edge_count);
        vector<edge<T>> edges=gr.edges;
        sort(edges.begin(),edges.end());
        unionfind<> uf(gr.node_count);
        for(auto const&e:edges){
            if(!uf.unite(e.from,e.to)) continue;
            res.add_edge(e.from,e.to,e.weight,e.id);
        }
        return res;
    }

    spanning_info<T> maximum_tree_info() const{
        spanning_info<T> res(gr.node_count,0,gr.edge_count);
        vector<edge<T>> edges=gr.edges;
        sort(edges.rbegin(),edges.rend());
        unionfind<> uf(gr.node_count);
        for(auto const&e:edges){
            if(!uf.unite(e.from,e.to)) continue;
            res.add_edge(e.from,e.to,e.weight,e.id);
        }
        return res;
    }
};


