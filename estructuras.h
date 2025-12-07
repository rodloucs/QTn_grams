#ifndef ESTRUCTURAS_H_INCLUDED
#define ESTRUCTURAS_H_INCLUDED
#include <string>

using namespace std;

struct Fila {
    string p1;
    string p2;
    long long frecuencia;

    Fila() {
        p1="";
        p2="";
        frecuencia=0;
    }
    Fila(string a, string b, long long f) {
        p1=a;
        p2=b;
        frecuencia=f;
    }
};

struct Candidato {
    string palabra;
    long long frecuencia;

    Candidato() {
        palabra="";
        frecuencia=-1;
    }
    Candidato(string p, long long f) {
        palabra=p;
        frecuencia=f;
    }
};

#endif // ESTRUCTURAS_H_INCLUDED
