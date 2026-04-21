#include <iostream>
#include <algorithm>
using namespace std;

static const int MONTH_DAYS_COMMON[13] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

struct Date {
    int _year;
    int _month;
    int _day;

    static bool is_leap(int y){
        return (y%400==0) || (y%4==0 && y%100!=0);
    }
    static int days_in_month(int y,int m){
        if(m==2) return MONTH_DAYS_COMMON[2] + (is_leap(y)?1:0);
        return MONTH_DAYS_COMMON[m];
    }
    static bool valid(int y,int m,int d){
        if(y<1 || m<1 || m>12) return false;
        int dim = days_in_month(y,m);
        return d>=1 && d<=dim;
    }

    Date():_year(1900),_month(1),_day(1){}
    Date(int y,int m,int d){
        if(valid(y,m,d)){ _year=y; _month=m; _day=d; }
        else { _year=1900; _month=1; _day=1; }
    }

    // Convert to days since 0001-01-01 (1-based day count)
    long long to_serial() const {
        // Use a straightforward accumulation; range is small
        long long days = 0;
        for(int y=1;y<_year;++y){
            days += 365 + (is_leap(y)?1:0);
        }
        for(int m=1;m<_month;++m){
            days += days_in_month(_year,m);
        }
        days += _day;
        return days;
    }
    static Date from_serial(long long serial){
        // serial >= 1
        int y = 1;
        while(true){
            int ydays = 365 + (is_leap(y)?1:0);
            if(serial > ydays){ serial -= ydays; ++y; }
            else break;
        }
        int m = 1;
        while(true){
            int mdays = days_in_month(y,m);
            if(serial > mdays){ serial -= mdays; ++m; }
            else break;
        }
        int d = (int)serial;
        return Date(y,m,d);
    }

    // ++/--
    Date& operator++(){ // prefix
        long long s = to_serial();
        *this = from_serial(s+1);
        return *this;
    }
    Date operator++(int){ // postfix
        Date tmp=*this; ++(*this); return tmp;
    }
    Date& operator--(){ // prefix
        long long s = to_serial();
        *this = from_serial(max(1LL,s-1));
        return *this;
    }
    Date operator--(int){ Date tmp=*this; --(*this); return tmp; }

    // add/sub days
    Date operator+(long long days) const {
        long long s = to_serial();
        long long ns = s + days;
        if(ns < 1) ns = 1; // clamp
        return from_serial(ns);
    }
    Date operator-(long long days) const {
        long long s = to_serial();
        long long ns = s - days;
        if(ns < 1) ns = 1;
        return from_serial(ns);
    }

    // difference in days abs
    long long operator-(const Date& other) const {
        long long a = to_serial();
        long long b = other.to_serial();
        long long diff = a-b;
        if(diff<0) diff = -diff;
        return diff;
    }

    bool operator<(const Date& o) const{
        if(_year!=o._year) return _year<o._year;
        if(_month!=o._month) return _month<o._month;
        return _day<o._day;
    }

    void out() const{
        cout<<_year<<"-"<<_month<<"-"<<_day<<"\n";
    }
};

ostream& operator<<(ostream& os, const Date& d){
    os<<d._year<<"-"<<d._month<<"-"<<d._day; return os;
}

void Test(){
    int op; if(!(cin>>op)) return;
    int yy,mm,dd;
    if(op==1 || op==0){
        Date d0;
        Date d1(2000,2,29);
        Date d2(1900,2,29);
        cout<<d0<<"\n";
        cout<<d1<<"\n";
        cout<<d2<<"\n";
    }
    if(op==2 || op==0){
        cin>>yy>>mm>>dd;
        Date d0(yy,mm,dd);
        for(int i=0;i<5;++i) cout<<++d0<<"\n";
        for(int i=0;i<5;++i) cout<<d0++<<"\n";
        for(int i=0;i<5;++i) cout<<d0--<<"\n";
        for(int i=0;i<2;++i) cout<<--d0<<"\n";
        cout<<d0<<"\n";
    }
    if(op==3 || op==0){
        cin>>yy>>mm>>dd;
        Date d0(yy,mm,dd);
        cout<<(d0+100)<<"\n";
        cout<<(d0-1000)<<"\n";
    }
    if(op==4 || op==0){
        cin>>yy>>mm>>dd;
        Date d0(yy,mm,dd);
        Date d1(2020,12,21);
        cout<<(d0<d1)<<"\n";
    }
    if(op==5 || op==0){
        cin>>yy>>mm>>dd;
        Date d0(yy,mm,dd);
        Date d1(1912,6,23);
        cout<<(d0 - d1)<<"\n";
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Test();
    return 0;
}
