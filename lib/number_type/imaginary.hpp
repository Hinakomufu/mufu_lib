#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/number_type/imaginary.hpp
#include <bits/stdc++.h>
using namespace std;

inline long double inf=1L<<60;
inline long double eps=1.0L/(1L<<20);
inline long double pi=acosl(-1.0);
inline long double torad(long double const deg){ return static_cast<long double>(deg)*pi/180; }
inline long double todeg(long double const ang){ return ang*180/pi; }

template<class T>
struct imaginary{
    public:
        T real;
        T imag;
        imaginary(T const r=T(0),T const i=T(0)): real(r), imag(i){}

        imaginary conjugate() const{ return imaginary(real,-imag); }
        T norm() const{ return real*real+imag*imag; }
        long double abs() const{ return hypotl(static_cast<long double>(real),static_cast<long double>(imag)); }
        long double arg() const{ return atan2l(static_cast<long double>(imag),static_cast<long double>(real)); }

        imaginary inv() const{
            T const d=norm();
            assert(d!=T(0));
            return imaginary(real/d,-imag/d);
        }

        friend ostream&operator<<(ostream&os,const imaginary&z){
            os<<z.real;
            if(z.imag>=T(0)) os<<"+";
            os<<z.imag<<"i";
            return os;
        }

        friend istream&operator>>(istream&is,imaginary&z){
            T r,i;
            if(is>>r>>i) z=imaginary(r,i);
            return is;
        }

        template<class U>
        static imaginary exp_i(U const x){
            return imaginary(
                static_cast<T>(cosl(static_cast<long double>(x))),
                static_cast<T>(sinl(static_cast<long double>(x)))
            );
        }

        imaginary operator+(const imaginary&z) const{ return imaginary(real+z.real,imag+z.imag); }
        imaginary operator-(const imaginary&z) const{ return imaginary(real-z.real,imag-z.imag); }

        imaginary operator*(const imaginary&z) const{
            return imaginary(real*z.real-imag*z.imag,real*z.imag+imag*z.real);
        }

        imaginary operator/(const imaginary&z) const{
            T const d=z.norm();
            assert(d!=T(0));
            return imaginary((real*z.real+imag*z.imag)/d,(imag*z.real-real*z.imag)/d);
        }

        imaginary operator-() const{ return imaginary(-real,-imag); }

        imaginary&operator+=(const imaginary&z){
            *this=*this+z;
            return *this;
        }

        imaginary&operator-=(const imaginary&z){
            *this=*this-z;
            return *this;
        }

        imaginary&operator*=(const imaginary&z){
            *this=*this*z;
            return *this;
        }

        imaginary&operator/=(const imaginary&z){
            *this=*this/z;
            return *this;
        }

        bool operator==(const imaginary&z) const{ return real==z.real&&imag==z.imag; }
        bool operator!=(const imaginary&z) const{ return !(*this==z); }

        bool is_close(const imaginary&z) const{
            return hypotl(static_cast<long double>(real-z.real),static_cast<long double>(imag-z.imag))<=eps;
        }

        bool is_abs_close(const imaginary& z) const{return fabsl(abs()-z.abs())<=eps;}

        template<class Int,enable_if_t<is_integral_v<Int>,int> =0>
        imaginary operator+(Int const x) const{ return imaginary(real+T(x),imag); }

        template<class Int,enable_if_t<is_integral_v<Int>,int> =0>
        imaginary operator-(Int const x) const{ return imaginary(real-T(x),imag); }

        template<class Int,enable_if_t<is_integral_v<Int>,int> =0>
        imaginary operator*(Int const x) const{ return imaginary(real*T(x),imag*T(x)); }

        template<class Int,enable_if_t<is_integral_v<Int>,int> =0>
        imaginary operator/(Int const x) const{
            assert(x!=0);
            return imaginary(real/T(x),imag/T(x));
        }

        template<class Int,enable_if_t<is_integral_v<Int>,int> =0>
        friend imaginary operator+(Int const x,const imaginary&z){ return imaginary(T(x))+z; }

        template<class Int,enable_if_t<is_integral_v<Int>,int> =0>
        friend imaginary operator-(Int const x,const imaginary&z){ return imaginary(T(x))-z; }

        template<class Int,enable_if_t<is_integral_v<Int>,int> =0>
        friend imaginary operator*(Int const x,const imaginary&z){ return z*x; }

        template<class Int,enable_if_t<is_integral_v<Int>,int> =0>
        friend imaginary operator/(Int const x,const imaginary&z){ return imaginary(T(x))/z; }

        imaginary operator+(T const x) const{ return imaginary(real+x,imag); }
        imaginary operator-(T const x) const{ return imaginary(real-x,imag); }
        imaginary operator*(T const x) const{ return imaginary(real*x,imag*x); }

        imaginary operator/(T const x) const{
            assert(x!=T(0));
            return imaginary(real/x,imag/x);
        }

        friend imaginary operator+(T const x,const imaginary&z){ return imaginary(x)+z; }
        friend imaginary operator-(T const x,const imaginary&z){ return imaginary(x)-z; }
        friend imaginary operator*(T const x,const imaginary&z){ return z*x; }
        friend imaginary operator/(T const x,const imaginary&z){ return imaginary(x)/z; }

        imaginary&operator+=(T const x){
            real+=x;
            return *this;
        }

        imaginary&operator-=(T const x){
            real-=x;
            return *this;
        }

        imaginary&operator*=(T const x){
            real*=x;
            imag*=x;
            return *this;
        }

        imaginary&operator/=(T const x){
            assert(x!=T(0));
            real/=x;
            imag/=x;
            return *this;
        }

        imaginary rotate(long double const radian) const{ return *this*imaginary<T>::exp_i(radian); }
        imaginary rotate_deg(long double const degree) const{ return rotate(torad(degree)); }

        struct cmp_real{
            bool operator()(const imaginary&a,const imaginary&b) const{
                if(a.real!=b.real)return a.real<b.real;
                return a.imag<b.imag;
            }
        };

        struct cmp_abs{
            bool operator()(const imaginary&a,const imaginary&b) const{
                if(a.norm()!=b.norm())return a.norm()<b.norm();
                if(a.real!=b.real)return a.real<b.real;
                return a.imag<b.imag;
            }
        };

        void debug() const{ cout<<real<<' '<<imag<<'\n'; }
};

template<class T>
inline constexpr imaginary<T> I(T(0),T(1));


