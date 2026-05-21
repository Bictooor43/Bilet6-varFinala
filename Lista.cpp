#include "Lista.h"

using namespace std;

Lista operator+(const Lista& L1, const Lista& L2) {
    Lista rez;
    const Nod * p1 = L1.prim;
    const Nod * p2 = L2.prim;
    while(p1 && p2) {
        if(p1 -> info <= p2 -> info) {
            rez.adauga(p1 -> info);
            p1 = p1 -> urm;
        }
        else {
            rez.adauga(p2 -> info);
            p2 = p2 -> urm;
        }
    }
    while(p1) {rez.adauga(p1 -> info); p1 = p1 -> urm;}
    while(p2) {rez.adauga(p2 -> info); p2 = p2 -> urm;}

    return rez;
}

istream& operator>>(istream& is, Lista& L1) {
    int n, x; is >> n;
    for(int i = 1; i <= n; ++i) {
        is >> x;
        L1.adauga(x);
    }
    return is;
}

ostream& operator<<(ostream& os, const Lista& L1) {
    const Nod * p = L1.prim;
    while(p) {
        os << p -> info;
        if(p -> urm) os << " -> ";
        p = p -> urm;
    }
    return os;
}