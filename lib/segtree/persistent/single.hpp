#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/segtree/persistent/single.hpp
#include <bits/stdc++.h>
using namespace std;
inline long inf=1L<<60;

template<typename M>
struct segtree{ // persistent, single element monoid
    private:
        using T=typename M::T;

        struct node{
            T val;
            int l;
            int r;

            node(T val_=M::e(),int const l_=-1,int const r_=-1): val(val_), l(l_), r(r_){}
        };

        vector<node> nodes;
        vector<int> version;
        const int ver_len;
        int len;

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
            nodes.emplace_back(M::f(nodes[lc].val,nodes[rc].val),lc,rc);
            return sz;
        }

        T get_node(int const root,int const l,int const r,int const pos) const{
            if(l==r) return nodes[root].val;
            int const mid=(l+r)/2;
            if(pos<=mid)return get_node(nodes[root].l,l,mid,pos);
            return get_node(nodes[root].r,mid+1,r,pos);
        }

        struct version_proxy{
            segtree&st;
            int ver;

            version_proxy(segtree&st_,int const ver_): st(st_), ver(ver_){}

            void copy_all_from(int from){
                assert(0<=from&&from<st.ver_len);
                st.version[ver]=st.version[from];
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
                        st.version[ver]=st.copy_node(
                            st.version[ver],
                            st.version[from],
                            0,st.len-1,l,r
                        );
                    }
                    return *this;
                }
            };

            copy_proxy copy_range_from(int from){
                assert(0<=from&&from<st.ver_len);
                return copy_proxy(st,ver,from);
            }

            T operator()(int const l,int const r) const{
                if(l>r) return M::e();
                assert(0<=l&&r<st.len);
                return st.range_calc(st.version[ver],l,r);
            }

            T operator()(int const pos) const{
                assert(0<=pos&&pos<st.len);
                return st.get_node(st.version[ver],0,st.len-1,pos);
            }

            T get(int const pos) const{ return (*this)(pos); }
            T calc(int const l,int const r) const{ return (*this)(l,r); }

            struct update_proxy{
                segtree&st;
                int ver;
                int pos;

                update_proxy(segtree&st_,int const ver_,int const pos_): st(st_), ver(ver_), pos(pos_){}

                update_proxy&operator=(T value){
                    assert(0<=pos&&pos<st.len);
                    st.version[ver]=st.update_node(st.version[ver],0,st.len-1,pos,value);
                    return *this;
                }

                operator T() const{
                    assert(0<=pos&&pos<st.len);
                    return st.get_node(st.version[ver],0,st.len-1,pos);
                }

                update_proxy&operator+=(T delta){
                    *this=T(*this)+delta;
                    return *this;
                }

                update_proxy&operator-=(T delta){
                    *this=T(*this)-delta;
                    return *this;
                }

                update_proxy&operator++(){
                    *this=T(*this)+1;
                    return *this;
                }

                T operator++(int){
                    T old=*this;
                    ++(*this);
                    return old;
                }

                update_proxy&operator--(){
                    *this=T(*this)-1;
                    return *this;
                }

                T operator--(int){
                    T old=*this;
                    --(*this);
                    return old;
                }
            };

            update_proxy update(int pos){ return update_proxy(st,ver,pos); }

            T all() const{
                if(st.len==0) return M::e();
                return st.nodes[st.version[ver]].val;
            }

            T all_except(int const pos) const{
                assert(0<=pos&&pos<st.len);
                T left=(pos>0)?(*this)(0,pos-1):M::e();
                T right=(pos<st.len-1)?(*this)(pos+1,st.len-1):M::e();
                return M::f(left,right);
            }

            // find the smallest i, such that p<=i<len and cond(f(p,i))==true.
            // ...,p=false,...,i-1=false,[i=true],i+1,...
            // if not found, return len
            // if cond(f(p,p))==true, return p
            template<typename F>
            int find_right(int p,F cond) const{
                if(p<0||p>=st.len) return st.len;
                T sm=M::e();
                auto dfs=[&](auto&&self,int node,int L,int R)->int{
                    if(R<p) return st.len;
                    if(p<=L){
                        T nxt=M::f(sm,st.nodes[node].val);
                        if(!cond(nxt)){
                            sm=nxt;
                            return st.len;
                        }
                        if(L==R) return L;
                    }
                    if(L==R) return st.len;
                    int mid=(L+R)/2;
                    int res=self(self,st.nodes[node].l,L,mid);
                    if(res!=st.len) return res;
                    return self(self,st.nodes[node].r,mid+1,R);
                };
                return dfs(dfs,st.version[ver],0,st.len-1);
            }

            // find the largest i, such that 0<=i<=p and cond(f(i,p))==true.
            // ...,i-1,[i=true],i+1=false,...,p=false,...
            // if not found, return -1
            // if cond(f(p,p))==true, return p
            template<typename F>
            int find_left(int p,F cond) const{
                if(st.len==0||p<0) return -1;
                if(p>=st.len) p=st.len-1;
                T sm=M::e();
                auto dfs=[&](auto&&self,int node,int L,int R)->int{
                    if(p<L) return -1;
                    if(R<=p){
                        T nxt=M::f(st.nodes[node].val,sm);
                        if(!cond(nxt)){
                            sm=nxt;
                            return -1;
                        }
                        if(L==R) return L;
                    }
                    if(L==R) return -1;
                    int mid=(L+R)/2;
                    int const res=self(self,st.nodes[node].r,mid+1,R);
                    if(res!=-1) return res;
                    return self(self,st.nodes[node].l,L,mid);
                };
                return dfs(dfs,st.version[ver],0,st.len-1);
            }

            void debug() const{
                if(st.len==0){
                    cout<<'\n';
                    return;
                }
                auto dfs=[&](auto&&self,int node,int l,int r)->void{
                    if(l==r){
                        if(l) cout<<' ';
                        cout<<st.nodes[node].val;
                        return;
                    }
                    int mid=(l+r)/2;
                    self(self,st.nodes[node].l,l,mid);
                    self(self,st.nodes[node].r,mid+1,r);
                };
                dfs(dfs,st.version[ver],0,st.len-1);
                cout<<'\n';
            }
        };

        int copy_node(int dst,int src,int const l,int const r,int const ql,int const qr){
            if(r<ql||qr<l) return dst;
            if(ql<=l&&r<=qr) return src;
            int const mid=(l+r)/2;
            int lc=copy_node(nodes[dst].l,nodes[src].l,l,mid,ql,qr);
            int rc=copy_node(nodes[dst].r,nodes[src].r,mid+1,r,ql,qr);
            int const id=nodes.size();
            nodes.emplace_back(M::f(nodes[lc].val,nodes[rc].val),lc,rc);
            return id;
        }

        int update_node(int node,int const l,int const r,int const pos,T x){
            if(l==r){
                int const id=nodes.size();
                nodes.emplace_back(x);
                return id;
            }
            int const mid=(l+r)/2;
            int lc=nodes[node].l;
            int rc=nodes[node].r;
            if(pos<=mid)lc=update_node(lc,l,mid,pos,x);
            else rc=update_node(rc,mid+1,r,pos,x);
            int const id=nodes.size();
            nodes.emplace_back(M::f(nodes[lc].val,nodes[rc].val),lc,rc);
            return id;
        }

        T range_calc(int const root,int const l,int const r) const{
            if(len==0) return M::e();
            T ans=M::e();
            auto dfs=[&](auto&&self,int node,int L,int R)->void{
                if(R<l||r<L) return;
                if(l<=L&&R<=r){
                    ans=M::f(ans,nodes[node].val);
                    return;
                }
                int const mid=(L+R)/2;
                self(self,nodes[node].l,L,mid);
                self(self,nodes[node].r,mid+1,R);
            };
            dfs(dfs,root,0,len-1);
            return ans;
        }

    public:
        segtree(vector<T> const&a,int const ver): version(ver), ver_len(ver), len(a.size()){
            assert(ver>=0);
            if(len==0) return;
            nodes.reserve(1+2*len);
            int const initial_root=build(a,0,len-1);
            fill(version.begin(),version.end(),initial_root);
        }

        version_proxy ver(int x){
            assert(0<=x&&x<ver_len);
            return version_proxy(*this,x);
        }

        int seg_len() const{ return len; }
};


