#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/geometry/line_fraction(ax%2Bby%3Dc).hpp
#include <bits/stdc++.h>
#include "line(ax+by=c).hpp"
#include "../number_type/fraction.hpp"
using namespace std;

template<class T>
struct line_fraction:line<T>{
    public:
        using base_line=line<T>; // ax+by=c , y =(-a/b)x+(c/b)
        using Fr=fraction<T>;

        line_fraction() : base_line(){}
        line_fraction(T const a,T const b,T const c): base_line(a,b,c){}
        line_fraction(pair<T,T> const&p1,pair<T,T> const&p2): base_line(p1,p2){}

        static line_fraction perpendicular_bisector(T const&x1,T const&y1,T const&x2,T const&y2){
            T const dx=x2-x1;
            T const dy=y2-y1;
            T const a=T(2)*dx;
            T const b=T(2)*dy;
            T const c=dx*(x1+x2)+dy*(y1+y2);
            return line_fraction(a,b,c);
        }

        Fr slope() const{
            if(this->b==T(0)) return numeric_limits<Fr>::infinity();
            return Fr(-this->a,this->b);
        }

        Fr intercept_y() const{
            if(this->b==T(0)) return numeric_limits<Fr>::infinity();
            return Fr(this->c,this->b);
        }

        Fr intercept_x() const{
            if(this->b==T(0)) return numeric_limits<Fr>::infinity();
            return Fr(this->c,this->a);
        }

        Fr y_val(Fr const&x) const{
            if(this->b==T(0)) return numeric_limits<Fr>::infinity();
            return Fr(this->c-this->a*x,this->b);
        }

        Fr intersect_x(const line_fraction&other) const{
            T const d=this->a*other.b-this->b*other.a;
            if(d==T(0)) return numeric_limits<Fr>::infinity();
            return Fr(this->c*other.b-this->b*other.c,d);
        }

        Fr intersect_y(const line_fraction&other) const{
            T const d=this->a*other.b-this->b*other.a;
            if(d==T(0)) return numeric_limits<Fr>::infinity();
            return Fr(this->a*other.c-this->c*other.a,d);
        }

        Fr calc_area_under_line(Fr const&fr_l,Fr const&fr_r) const{
            assert(this->b!=T(0));
            if(fr_l>fr_r) return Fr(0);
            return slope()*(fr_r*fr_r-fr_l*fr_l)/2
                   +intercept_y()*(fr_r-fr_l);
        }

        T count_lattice_on_line(Fr const&fr_l,Fr const&fr_r,
                                bool const l_open=false,bool const r_open=false) const{
            T const l=fr_l.ceil(l_open);
            T const r=fr_r.floor(r_open);
            if(l>r)return T(0);
            if(this->b==T(0)){
                Fr const x(this->c,this->a);
                if((l_open?fr_l<x:fr_l<=x)&&(r_open?x<fr_r:x<=fr_r))return numeric_limits<T>::max();
                return T(0);
            }
            T const g=gcd(this->a,this->b);
            if(this->c%g!=T(0)) return T(0);
            T const a2=this->a/g;
            T const b2=this->b/g;
            T const c2=this->c/g;

            auto modinv=[&](T const A,T const M){
                auto eg=[&](auto&&self,T const a,T b)->pair<T,T>{
                    if(b==T(0)) return {T(1),T(0)};
                    auto [x1, y1]=self(self,b,a%b);
                    return {y1,x1-(a/b)*y1};
                };
                auto [x0, y0]=eg(eg,A,M);
                x0%=M;
                if(x0<T(0)) x0+=M;
                return x0;
            };

            T x0=0;
            if(b2!=T(1)){
                T const inv=modinv(a2,b2);
                x0=(c2*inv)%b2;
                if(x0<T(0)) x0+=b2;
            }
            T const d=b2;
            T const k_min=(l<=x0?T(0):(l-x0+d-1)/d);
            T const k_max=(r<x0?T(-1):(r-x0)/d);
            if(k_min>k_max) return 0;
            return k_max-k_min+T(1);
        }

        T count_lattice_under_line(Fr fr_l,Fr fr_r,
                                   bool l_open=false,bool r_open=false,
                                   bool const line_open=false) const{ // floor_sum

            T const l=fr_l.ceil(l_open);
            T const r=fr_r.floor(r_open);
            if(l>r) return T(0);
            assert(this->b!=T(0));
            function<T(T,T)> div_floor=[&](T const p,T const q){
                if(q<T(0))return div_floor(-p,-q);
                if(p>=T(0)) return p/q;
                return -((-p+q-T(1))/q);
            };
            function<T(T,T)> mod_floor=[&](T const p,T const q){
                if(q<T(0)) return mod_floor(p,-q);
                T m=p%q;
                if(m<T(0)) m+=q;
                return m;
            };

            function<T(T,T,T,T)> floor_sum=
                    [&](T const x,T A,T B,T C)->T{
                if(B==T(0)) return T(0);
                if(B<T(0)) return floor_sum(x,-A,-B,-C);
                if(A<T(0)) return -floor_sum(x,-A,B,B-T(1)-C);
                if(A==T(0)) return (x+T(1))*div_floor(C,B);

                T res=T(0);
                if(A>=B){
                    res+=x*(x+T(1))*div_floor(A,B)/2;
                    A=mod_floor(A,B);
                }
                if(C>=B||C<T(0)){
                    res+=(x+T(1))*div_floor(C,B);
                    C=mod_floor(C,B);
                }
                T const y=div_floor(A*x+C,B);
                T const z=mod_floor(A*x+C,B);
                if(y!=T(0)) res+=y+floor_sum(y-T(1),B,A,z);
                return res;
            };
            T val=T(0);
            if(l<=r) val+=floor_sum(r,-(this->a),this->b,this->c);
            if(l>T(0)) val-=floor_sum(l-T(1),-(this->a),this->b,this->c);
            if(line_open){
                if(this->b>T(0)){
                    if(intercept_x()<=fr_r){
                        fr_r=intercept_x();
                        r_open=true;
                    }
                } else{
                    if(fr_l<=intercept_x()){
                        fr_l=intercept_x();
                        l_open=true;
                    }
                } // y>0 only
                if(fr_l<=fr_r)val-=count_lattice_on_line(fr_l,fr_r,l_open,r_open);
            }
            return val;
        }

        T count_lattice_under_line(T l,T r) const{
            return count_lattice_under_line(Fr(l),Fr(r),false,false,true);
        }
};


