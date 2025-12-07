#ifndef FUNCIONES_H_INCLUDED
#define FUNCIONES_H_INCLUDED
#include <string>

using namespace std;

int tamanoTxt(const char* texto){
    int i=0;
    while(texto[i]!='\0'){
        i++;
    }
    return i;
}

bool verVacio(const char* texto) {
    return texto[0] == '\0';
}

char verUltimo(const char* texto) {
    int i = tamanoTxt(texto);
    if(i==0){
        return '\0';
    }
    return texto[i-1];
}

void quitarFinal(char* texto) {
    int i = tamanoTxt(texto);
    if (i>0){
        texto[i-1]='\0';
    }
}

#endif // FUNCIONES_H_INCLUDED
