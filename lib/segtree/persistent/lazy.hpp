#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/segtree/persistent/lazy.hpp
#include <bits/stdc++.h>
using namespace std;

template<typename M>
struct segtree{ // persistent, lazy operation
    private:
        using T=typename M::T;
        using F=typename M::F;

        struct node{
            T val;
            F lazy;
            int l;
            int r;

            node(T val_=M::e(),F lazy_=M::id(),int const l_=-1,int const r_=-1): val(val_), lazy(lazy_), l(l_), r(r_){}
        };

        vector<node> nodes;
        vector<int> version;
        const int ver_len;
        int len;
        int initial_root;

        int build(vector<T> const&a,int const l,int const r){
            if(l==r){
                int const sz=nodes.size();
                nodes.emplace_back(a[l]);
                return sz;
            }
            int const mid=(l+r)/2;
            int lc=build(a,l,mid);
            int rc=build(a,mid+1,r);
            int const sz=nodes.size();
            nodes.emplace_back(M::f(nodes[lc].val,nodes[rc].val),M::id(),lc,rc);
            return sz;
        }

        T get_node(int const root,int const l,int const r,int const pos,F const&lazy) const{
            if(l==r) return M::ap(lazy,nodes[root].val);
            int const mid=(l+r)/2;
            F const next_lazy=M::cmp(nodes[root].lazy,lazy);
            if(pos<=mid)return get_node(nodes[root].l,l,mid,pos,next_lazy);
            return get_node(nodes[root].r,mid+1,r,pos,next_lazy);
        }

        int apply_node(int node,F const&f){
            int const id=nodes.size();
            nodes.emplace_back(M::ap(f,nodes[node].val),M::cmp(nodes[node].lazy,f),
                               nodes[node].l,nodes[node].r);
            return id;
        }

        struct version_proxy{
            segtree&st;
            int ver;

            version_proxy(segtree&st_,int const ver_): st(st_), ver(ver_){}

            version_proxy&reset(){
                st.version[ver]=st.initial_root;
                return *this;
            }

            struct copy_proxy{
                segtree&st;
                int ver;
                int from;

                copy_proxy(segtree&st_,int const ver_,int const from_): st(st_), ver(ver_), from(from_){}

                copy_proxy&operator()(int const l,int const r){
                    assert(0<=from&&from<st.ver_len);
                    assert(l>r||(0<=l&&r<st.len));
                    if(l<=r){
                        st.version[ver]=st.copy_node(st.version[ver],st.version[from],0,st.len-1,l,r);
                    }
                    return *this;
                }
            };

            copy_proxy copy_range_from(int from){
                assert(0<=from&&from<st.ver_len);
                return copy_proxy(st,ver,from);
            }

            version_proxy&copy_all_from(int from){
                assert(0<=from&&from<st.ver_len);
                st.version[ver]=st.version[from];
                return *this;
            }

            T get(int const pos) const{
                assert(0<=pos&&pos<st.len);
                return st.get_node(st.version[ver],0,st.len-1,pos,M::id());
            }

            T operator()(int const pos) const{ return get(pos); }

            T calc(int const l,int const r) const{
                if(l>r) return M::e();
                assert(0<=l&&r<st.len);
                return st.range_calc(st.version[ver],l,r);
            }

            T operator()(int const l,int const r) const{ return calc(l,r); }

            T all() const{
                if(st.len==0) return M::e();
                return st.nodes[st.version[ver]].val;
            }

            struct update_proxy{
                segtree&st;
                int ver;
                int l,r;

                update_proxy(segtree&st_,int const ver_,int const l_,int const r_)
                    : st(st_), ver(ver_), l(l_), r(r_){}

                template<class...Args>
                update_proxy&operator()(Args&&...args){
                    if(l>r) return *this;
                    F f{std::forward<Args>(args)...};
                    st.version[ver]=st.update_node(st.version[ver],0,st.len-1,l,r,f);
                    return *this;
                }
            };

            update_proxy update_range(int const l,int const r){
                assert(l>r||(0<=l&&r<st.len));
                return update_proxy(st,ver,l,r);
            }

            void debug(function<string(const T&)> proj) const{
                for(int i=0;i<st.len;i++){
                    cout<<proj(get(i));
                    cout<<(i+1==st.len?"\n":" ");
                }
                if(st.len==0) cout<<'\n';
            }

            void debug(string const&member) const{
                for(int i=0;i<st.len;i++){
                    cout<<M::debug(get(i),member);
                    cout<<(i+1==st.len?"\n":" ");
                }
                if(st.len==0) cout<<'\n';
            }
        };

        int copy_node(int dst,int src,int const l,int const r,int const ql,int const qr){
            if(r<ql||qr<l) return dst;
            if(ql<=l&&r<=qr) return src;
            int const mid=(l+r)/2;
            int dlc=nodes[dst].l;
            int drc=nodes[dst].r;
            if(nodes[dst].lazy!=M::id()){
                dlc=apply_node(dlc,nodes[dst].lazy);
                drc=apply_node(drc,nodes[dst].lazy);
            }
            int slc=nodes[src].l;
            int src_r=nodes[src].r;
            if(nodes[src].lazy!=M::id()){
                slc=apply_node(slc,nodes[src].lazy);
                src_r=apply_node(src_r,nodes[src].lazy);
            }
            int new_lc=copy_node(dlc,slc,l,mid,ql,qr);
            int new_rc=copy_node(drc,src_r,mid+1,r,ql,qr);
            int const sz=nodes.size();
            nodes.emplace_back(M::f(nodes[new_lc].val,nodes[new_rc].val),M::id(),new_lc,new_rc);
            return sz;
        }

        int update_node(int node,int const l,int const r,int const ql,int const qr,F const&f){
            if(r<ql||qr<l){ return node; }
            if(ql<=l&&r<=qr){ return apply_node(node,f); }
            int const mid=(l+r)/2;
            int lc=nodes[node].l;
            int rc=nodes[node].r;
            if(nodes[node].lazy!=M::id()){
                lc=apply_node(lc,nodes[node].lazy);
                rc=apply_node(rc,nodes[node].lazy);
            }
            int const new_lc=update_node(lc,l,mid,ql,qr,f);
            int const new_rc=update_node(rc,mid+1,r,ql,qr,f);
            int const id=nodes.size();
            nodes.emplace_back(M::f(nodes[new_lc].val,nodes[new_rc].val),M::id(),new_lc,new_rc);
            return id;
        }

        T range_calc(int const root,int const l,int const r) const{
            auto dfs=[&](auto&&self,int node,int L,int R,F const&lazy)->T{
                if(R<l||r<L) return M::e();
                if(l<=L&&R<=r)return M::ap(lazy,nodes[node].val);
                int const mid=(L+R)/2;
                F const next_lazy=M::cmp(nodes[node].lazy,lazy);
                return M::f(self(self,nodes[node].l,L,mid,next_lazy),self(self,nodes[node].r,mid+1,R,next_lazy));
            };

            return dfs(dfs,root,0,len-1,M::id());
        }

    public:
        segtree(vector<T> const&a,int const ver): version(ver), ver_len(ver), len(a.size()), initial_root(-1){
            assert(ver>=1);
            if(len==0) return;
            nodes.reserve(1+2*len);
            initial_root=build(a,0,len-1);
            fill(version.begin(),version.end(),initial_root);
        }

        version_proxy ver(int x){
            assert(0<=x&&x<ver_len);
            return version_proxy(*this,x);
        }

        int seg_len() const{ return len; }
};

/*
    for debug (xxxxx->component of T):
    s.debug([](const T& t){return to_string(static_cast<long>(t.xxxxx));});
*/


