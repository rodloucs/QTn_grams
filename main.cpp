#include <iostream>
#include <fstream>
#include <string>
#include "funciones.h"
#include "estructuras.h"

using namespace std;

class Ngrams{
private:
    Fila memoria[2000];
    int totalRegistros;

    char aMinuscula(char c) {
        if(c >= 'A' && c <= 'Z') {
            return c - 'A' + 'a';
        }
        return c;
    }

    long long textoANumero(string texto) {
        long long resultado = 0;
        int largo = tamanoTxt(texto.c_str());

        for(int i=0; i<largo; i++) {
            if(texto[i] >= '0' && texto[i] <= '9') {
                int digito = texto[i] - '0';
                resultado = (resultado * 10) + digito;
            }
        }
        return resultado;
    }

    bool sonTextosIguales(string a, string b){
        int tamA = tamanoTxt(a.c_str());
        int tamB = tamanoTxt(b.c_str());

        if (tamA != tamB) {
            return false;
        }

        int i=0;
        while(i < tamA){
            if(aMinuscula(a[i]) != aMinuscula(b[i])) {
                return false;
            }
            i++;
        }
        return true;
    }

    void registrarBigrama(string anterior, string nuevo){
        for(int i=0; i<totalRegistros; i++){
            if(sonTextosIguales(memoria[i].p1, anterior) && sonTextosIguales(memoria[i].p2, nuevo)){
                memoria[i].frecuencia++;
                return;
            }
        }
        if(totalRegistros < 2000){
            memoria[totalRegistros] = Fila(anterior, nuevo, 1);
            totalRegistros++;
        }
    }

public:
    string oracion;
    string rutaCSV;

    Ngrams() {
        oracion = "";
        rutaCSV = "";
        totalRegistros = 0;
    }

    Ngrams(string ruta) {
        oracion = "";
        rutaCSV = ruta;
        totalRegistros = 0;
    }

    string limpiarTxt(string oracion){
        string txtLimpio="";
        bool espacio=false;

        for(char i:oracion){
            if(i>='A' && i<='Z') {
                i=i-'A'+'a';
            }
            if((i>='a' && i<='z') || (i>='0' && i<='9')){
                txtLimpio+=i;
                espacio=false;
            } else if(i==' '){
                if(!espacio){
                    txtLimpio+=' ';
                    espacio=true;
                }
            }
        }

        if(!verVacio(txtLimpio.c_str()) && verUltimo(txtLimpio.c_str())==' '){
            quitarFinal(&txtLimpio[0]);
        }
        return txtLimpio;
    }

    void tokenizar(){
        oracion=limpiarTxt(oracion);
        string anterior="";
        string nuevo="";
        int longitud = tamanoTxt(oracion.c_str());

        for(int i=0; i<=longitud; i++){
            if(i==longitud || oracion[i]==' '){
                if(!verVacio(nuevo.c_str())){
                    if(!verVacio(anterior.c_str())){
                        registrarBigrama(anterior, nuevo);
                    }
                    anterior=nuevo;
                }
                nuevo="";
            } else {
                nuevo+=oracion[i];
            }
        }
    }

    void guardarAprendizaje(){
        if(totalRegistros == 0) {
            cout << "No hay nada nuevo que guardar." << endl;
            return;
        }

        ofstream archivo(rutaCSV, ios::app);

        if(archivo.is_open()){
            for(int i=0; i < totalRegistros; i++){
                archivo << memoria[i].p1 << " "
                        << memoria[i].p2 << ","
                        << memoria[i].frecuencia << endl;
            }
            archivo.close();
            cout << "Se agregaron " << totalRegistros << " registros nuevos al CSV." << endl;
            totalRegistros = 0;
        } else {
            cout << "Error: No se pudo escribir en " << rutaCSV << endl;
        }
    }

    void predecir(string palabra, string resultados[3]){
        Candidato candidatos[100];
        int count=0;
        for(int i=0; i<totalRegistros; i++){
            if(sonTextosIguales(memoria[i].p1, palabra)){
                candidatos[count] = Candidato(memoria[i].p2, memoria[i].frecuencia);
                count++;
            }
        }
        ifstream archivo(rutaCSV);
        if(archivo.is_open()) {
            string linea;
            getline(archivo, linea);

            while(getline(archivo, linea)) {
                string p1="";
                string resto="";
                bool espacioEncontrado = false;
                int len = tamanoTxt(linea.c_str());

                for(int i=0; i<len; i++){
                    if(linea[i] == ' ' && !espacioEncontrado){
                        espacioEncontrado = true;
                        continue;
                    }
                    if(!espacioEncontrado){
                        p1 += linea[i];
                    } else {
                        resto += linea[i];
                    }
                }
                if(sonTextosIguales(p1, palabra)){

                    string p2="";
                    string sFreq="";
                    bool coma = false;
                    int lenResto = tamanoTxt(resto.c_str());

                    for(int j=0; j<lenResto; j++){
                        if(resto[j] == ','){
                            coma = true;
                            continue;
                        }
                        if(!coma) {
                            p2 += resto[j];
                        } else {
                            sFreq += resto[j];
                        }
                    }

                    if(count < 100){
                        long long freq = textoANumero(sFreq);
                        candidatos[count] = Candidato(p2, freq);
                        count++;
                    } else {
                        break;
                    }
                }
            }
            archivo.close();
        }
        for(int i=0; i<count-1; i++){
            for(int j=0; j<count-i-1; j++){
                if(candidatos[j].frecuencia < candidatos[j+1].frecuencia){
                    Candidato temp=candidatos[j];
                    candidatos[j]=candidatos[j+1];
                    candidatos[j+1]=temp;
                }
            }
        }
        for(int i=0; i<3; i++){
            if(i<count) {
                resultados[i]=candidatos[i].palabra;
            } else {
                resultados[i]="";
            }
        }
    }
};

int main(){
    string ruta = "C:/Users/rodsl/Desktop/Proyecto/ngrams.csv";

    Ngrams miModelo(ruta);
    string entradaUsuario;
    cout << "\n--- APRENDER ---" << endl;
    cout << "Frase nueva: ";
    getline(cin, entradaUsuario);

    if(tamanoTxt(entradaUsuario.c_str()) > 0) {
        miModelo.oracion = entradaUsuario;
        miModelo.tokenizar();
        miModelo.guardarAprendizaje();
    }
    string palabraPrueba;
    string resultados[3];

    cout << "\n--- PREDECIR ---" << endl;
    cout << "Escribe palabra: ";
    cin >> palabraPrueba;
    string palabraLimpia = miModelo.limpiarTxt(palabraPrueba);

    cout << "Buscando sugerencias para '" << palabraLimpia << "'..." << endl;

    miModelo.predecir(palabraLimpia, resultados);

    cout << "\nSugerencias:" << endl;
    cout << "1: " << resultados[0] << endl;
    cout << "2: " << resultados[1] << endl;
    cout << "3: " << resultados[2] << endl;

    return 0;
}
