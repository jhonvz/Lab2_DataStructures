#include <iostream>
#include <sstream>
#include <fstream>
#include <unordered_map>
#include <queue>
#include <vector>
#include <string>

#define NOMBRE_ARCHIVO "lab2.csv"
using namespace std;

string asd,buscarobj;

struct node {
    char simbolo;
    int frecuencia;
    node* izq, * der;
};

node* getNode(char simbolo, int frecuencia, node* izq, node* der) {
    node* nodo = new node();
    nodo->simbolo = simbolo;
    nodo->frecuencia = frecuencia;
    nodo->izq = izq;
    nodo->der = der;

    return nodo;
}

struct comp {
    bool operator ()(node* i, node* d) {
        return i->frecuencia > d->frecuencia;
    }
};


void encode(node* raiz, string str, unordered_map<char, string>& codigoHuffman) {
    if (raiz == nullptr)
        return;
    if (!raiz->izq && !raiz->der) {
        codigoHuffman[raiz->simbolo] = str;
    }
    encode(raiz->izq, str + "0", codigoHuffman);
    encode(raiz->der, str + "1", codigoHuffman);
}

void decode(node* raiz, int& index, string str) {
    if (raiz == nullptr) {
        return;
    }
    if (!raiz->izq && !raiz->der) {
        
        asd = asd + raiz->simbolo;
        if (raiz->simbolo == '.') {
            buscarobj=asd;
        }
        cout << raiz->simbolo;
        return;
    }
    index++;
    if (str[index] == '0')
        decode(raiz->izq, index, str);
    else
        decode(raiz->der, index, str);
}

void crearArbol(string text) {
    unordered_map<char, int>frecuencia;
    for (char simbolo : text) {
        frecuencia[simbolo]++;
    }
    priority_queue<node*, vector<node*>, comp> pq;
    for (auto pair : frecuencia) {
        pq.push(getNode(pair.first, pair.second, nullptr, nullptr));
    }

    while (pq.size() != 1) {
        node* izq = pq.top(); pq.pop();
        node* der = pq.top(); pq.pop();
        int sum = izq->frecuencia + der->frecuencia;
        pq.push(getNode('\0', sum, izq, der));
    }

    node* raiz = pq.top();
    unordered_map<char, string> codigoHuffman;
    encode(raiz, "", codigoHuffman);
    cout << "\nlos codigos de huffman son: \n" << '\n';
    for (auto pair : codigoHuffman) {
        cout << pair.first << " " << pair.second << '\n';
    }
    string str = "";
    for (char simbolo : text) {
        str += codigoHuffman[simbolo];
    }
    cout << "\nEl texto codificado es: \n" << str << '\n';
    int index = -1;
    cout << "\nEl texto decodificado es: \n";
    asd = "";
    while (index < (int)str.size() - 2) {
      decode(raiz, index, str);
    }

    cout << "\n\n\n";
}


struct Persona {
    string nombre;
    string dpi;
    string direccion;
    string fecha_nacimiento;
    unordered_map<int, string> compania;
};

class SistemaPersonas {
private:
    unordered_map<string, Persona> personas;
    unordered_map<string, vector<string>> indice_nombres;

public:
    void agregarPersona(const string& dpi, const string& nombre, const string& direccion, const string& fecha_nacimiento, unordered_map<int, string> compania) {
        Persona persona = { nombre,dpi, direccion, fecha_nacimiento, compania};
        personas[dpi] = persona;
        indice_nombres[nombre].push_back(dpi);
    }

    vector<Persona> buscarPorNombre(const string& nombre) {
        vector<Persona> resultados;
        if (indice_nombres.find(nombre) != indice_nombres.end()) {
            for (const auto& dpi : indice_nombres[nombre]) {
                resultados.push_back(personas[dpi]);
            }
        }
        return resultados;
    }

    Persona* buscarPorDPI(const string& dpi) {
        auto it = personas.find(dpi);
        if (it != personas.end()) {
            return &(it->second);
        }
        return nullptr;
    }

    void editarPersona(const string& dpi, const string& nuevo_nombre, const string& nueva_direccion, const string& nueva_fecha_nacimiento, unordered_map<int, string> nueva_compania) {
        if (personas.find(dpi) != personas.end()) {
            personas[dpi].fecha_nacimiento = nueva_fecha_nacimiento;
            personas[dpi].direccion = nueva_direccion;
            personas[dpi].compania = nueva_compania;
        }
    }

    void eliminarPersona(const string& dpi) {
        if (personas.find(dpi) != personas.end()) {
            string nombre = personas[dpi].nombre;
            auto& lista_dpi = indice_nombres[nombre];
            lista_dpi.erase(remove(lista_dpi.begin(), lista_dpi.end(), dpi), lista_dpi.end());
            if (lista_dpi.empty()) {
                indice_nombres.erase(nombre);
            }
            personas.erase(dpi);
        }
    }
};



int main() {
    SistemaPersonas sistema;
    ifstream archivo(NOMBRE_ARCHIVO);
    string linea;
    char delimitador = ',';
    char opcion = ';';
    char desc = ':';
    char info = '"';
    char comp = '[';
    char compf = ']';

    while (getline(archivo, linea))
    {


        stringstream stream(linea);
        string accion, nombre, dpi, letras, fnacimiento, direccion,compañias;
        getline(stream, accion, opcion);
        getline(stream, letras, desc);
        getline(stream, letras, info);
        getline(stream, nombre, info);
        getline(stream, letras, desc);
        getline(stream, letras, info);
        getline(stream, dpi, info);
        getline(stream, letras, desc);
        getline(stream, letras, info);
        getline(stream, fnacimiento, info);
        getline(stream, letras, desc);
        getline(stream, letras, info);
        getline(stream, direccion, info);


        unordered_map<int, string> compañia;
        int indice = 1;
        getline(stream, letras, desc);
        getline(stream, letras, info);
        while (getline(stream, compañias, info)) {
        
            compañia[indice] = { compañias };
            indice += indice;
            getline(stream, letras, info);
           
        };

        if (accion == "INSERT") {
            sistema.agregarPersona(dpi, nombre, direccion, fnacimiento, compañia);
           /* Persona* pers = sistema.buscarPorDPI(dpi);
            cout << "==================" << endl;
            cout << "accion:" << accion << endl;
            cout << "nombre: " << pers->nombre << endl;
            cout << "dpi: " << pers->dpi << endl;
            cout << "fecha de nacimiento: " << pers->fecha_nacimiento << endl;
           cout << "direccion: " << pers->direccion << endl;
           cout << "companias: "<< endl;
           for (const auto& par : pers->compania) {
            cout << par.second <<endl;
           }*/ 
        }
        else if (accion == "PATCH") {
            sistema.editarPersona(dpi, nombre, direccion, fnacimiento, compañia);
        }
        else if (accion == "DELETE") {
            sistema.eliminarPersona(dpi);
        }
    }
    /*  system("pause");
    */
menu:
    system("cls");
    string buscar = "";
    string axo;
    auto resultados = sistema.buscarPorNombre(buscar);
    int seleccion = 0;
    cout << "=======MENU=======" << endl;
    cout << "1.buscar por nombre" << endl;
    cout << "2.buscar por dpi" << endl;
    cout << "3.salir\n" << endl;
    cout << "ingrese el numero de la opcion que desea elegir:" << endl;
    cin >> seleccion;
    system("cls");
    switch (seleccion)
    {
    case 3:
        return 0;
        break;
    case 1:
        cout << "ingrese el nombre" << endl;

        cin >> axo;

        resultados = sistema.buscarPorNombre(axo);
        for (const auto& p : resultados) {
            cout << "Encontrado: " << p.nombre << ", " << p.dpi << ", " << p.direccion << ", " << p.fecha_nacimiento << endl;
        }
        system("pause");
        goto menu;
        break;

    case 2:
        cout << "ingrese el dpi" << endl;
        cin >> buscar;
        cout << endl;
        Persona* pers = sistema.buscarPorDPI(buscar);
        if (pers) {
            cout << "DPI encontrado: "<<endl;
            cout << "nombre: " << pers->nombre << endl;
            cout << "dpi: " << pers->dpi << endl;
            cout << "direccion: " << pers->direccion << endl;
            cout << "fecha de nacimiento: " << pers->fecha_nacimiento << endl;
            cout << "-----companias-----" << endl;
            for (const auto& par : pers->compania) {
                cout << par.second << endl;
            }
        }
        cout << endl;
        cin.ignore();
        string text;
        cout << "ingrese la compania para codificar: " << endl;
        getline(cin,text);
        text = pers->dpi +"."+ text;
        system("cls");
        crearArbol(text);




        system("pause");
        goto menu;
        break;


    }
    archivo.close();
}