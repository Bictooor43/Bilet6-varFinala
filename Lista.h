#ifndef BILET6_LISTA_H
#define BILET6_LISTA_H

#include <iostream>

using namespace std;

class Nod {
    public:
        int info;
        Nod* urm;
        explicit Nod(const int info = 0, Nod* urm = nullptr) : info(info), urm(urm) {};
};

class Lista {
    private:
        Nod* prim;
        int sizeL;
    public:
        Lista& operator=(Lista other) {
            if(this == &other) return *this;
            this -> ~Lista();
            prim = nullptr;
            sizeL = 0;
            const Nod *p = other.prim;
            while(p) {
                adauga(p -> info);
                p = p -> urm;
            }
            return *this;
        }
        void adauga(const int val) {
            const auto nou = new Nod(val);
            if(!prim || val < prim -> info) {
                nou -> urm = prim;
                prim = nou;
                ++sizeL;
                return;
            }
            Nod *p = prim;
            while(p -> urm && p -> urm -> info < val)
                p = p -> urm;
            nou -> urm = p -> urm;
            p -> urm = nou;
            ++sizeL;
        }
        bool cauta (const int val) const {
                const Nod * p = prim;
                while(p) {
                    if(p -> info == val) return true;
                    if(p -> info > val) break;
                    p = p -> urm;
                }
                return false;
        }
        void sterge(const int val) {
            while (prim && prim -> info == val) {
                const Nod *aux = prim;
                prim = prim -> urm;
                delete aux;
                --sizeL;
            }
            Nod *p = prim;
            while (p -> urm) {
                if (p -> urm -> info == val) {
                    const Nod *aux = p -> urm;
                    p -> urm = aux -> urm;
                    delete aux;
                    --sizeL;
                }
                else p = p -> urm;
            }

        }
        explicit Lista() : prim(nullptr), sizeL(0) {};
        ~Lista() {
            const Nod* p = prim;
            while (p) {
                const Nod * aux = p -> urm;
                delete p;
                p = aux;
            }
            prim = nullptr;
            sizeL = 0;
        }
        Lista(const Lista& other) : prim(nullptr), sizeL(0) {
            const Nod *p = other.prim;
            while(p) {
                adauga(p -> info);
                p = p -> urm;
            }
        }
        bool EsteVida() const { return prim == nullptr; };
        Nod* getPrim() const { return prim; };

        friend Lista operator+(const Lista& L1, const Lista& L2);
        friend istream& operator>>(istream& is, Lista& L1);
        friend ostream& operator<<(ostream& os, const Lista& L1);

};

#endif
