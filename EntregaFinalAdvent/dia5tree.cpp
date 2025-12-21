#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Nodo
{
    long long izquierda, derecha, maximo;
    Nodo *izq, *der;
    Nodo(long long a, long long b)
    {
        this->maximo = b;
        this->izquierda = a;
        this->derecha = b;
        this->izq = nullptr;
        this->der = nullptr;
    }
};

struct Arbol
{
    Nodo *raiz = nullptr;

    long long maximo(Nodo *nodo)
    {
        if (nodo)
        {
            return nodo->maximo;
        }
        else
        {
            return 0;
        }
    }

    void actualizar(Nodo *nodo)
    {
        if (!nodo)
            return;
        long long maximoprovisional = nodo->derecha;
        long long maximoizquierda = maximo(nodo->izq);
        long long maximoderecha = maximo(nodo->der);
        if (maximoizquierda > maximoprovisional)
        {
            maximoprovisional = maximoizquierda;
        }
        if (maximoderecha > maximoprovisional)
        {
            maximoprovisional = maximoderecha;
        }
        nodo->maximo = maximoprovisional;
    }

    Nodo *insertarNodo(Nodo *nodo, long long izquierda, long long derecha)
    {
        if (!nodo)
            return new Nodo(izquierda, derecha);
        if (izquierda < nodo->izquierda)
            nodo->izq = insertarNodo(nodo->izq, izquierda, derecha);
        else
            nodo->der = insertarNodo(nodo->der, izquierda, derecha);
        actualizar(nodo);
        return nodo;
    }

    bool contiene(long long numero)
    {
        Nodo *nodo = raiz;
        while (nodo)
        {
            if (nodo->izquierda <= numero && numero <= nodo->derecha)
                return true;
            if (nodo->izq && nodo->izq->maximo >= numero)
                nodo = nodo->izq;
            else
                nodo = nodo->der;
        }
        return false;
    }
};

int main()
{

    Arbol esteArbol;
    bool separador = false;
    string linea;
    long resultado = 0;

    while (getline(cin, linea))
    {
        if (linea.empty())
        {
            separador = true;
            continue;
        }
        if (!separador)
        {
            size_t guion = linea.find('-');
            string izq = "", der = "";
            for (size_t i = 0; i < guion; i++)
            {
                izq += linea[i];
            }
            for (size_t i = guion + 1; i < linea.size(); i++)
            {
                der += linea[i];
            }
            long long izquierda = stoll(izq), derecha = stoll(der);
            esteArbol.raiz = esteArbol.insertarNodo(esteArbol.raiz, izquierda, derecha);
        }
        else
        {
            string num = "";
            for (char c : linea)
            {
                num += c;
            }
            long long valor = stoll(num);
            if (esteArbol.contiene(valor))
                resultado++;
        }
    }

    cout << resultado << "\n";
    return 0;
}