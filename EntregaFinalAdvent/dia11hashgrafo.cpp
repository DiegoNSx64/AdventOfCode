#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct HashStrVec
{
    static const int tamaño = 20000;
    string llaves[tamaño];
    vector<string> valores[tamaño];
    bool usado[tamaño];

    HashStrVec()
    {
        for (int i = 0; i < tamaño; ++i)
            usado[i] = false;
    }

    unsigned long h(const string &valor) const
    {
        unsigned long clave = 0;
        for (char c : valor)
            clave = clave * 131u + (unsigned char)c;
        return clave;
    }
    int colisiones(const string &llaveaux) const
    {
        unsigned long i = h(llaveaux) % tamaño;
        while (usado[i] && llaves[i] != llaveaux)
            i = (i + 1) % tamaño;
        return (int)i;
    }
    bool existe(const string &llaveaux) const
    {
        int i = colisiones(llaveaux);
        return usado[i] && llaves[i] == llaveaux;
    }
    void existeNodo(const string &llaveaux)
    {
        int i = colisiones(llaveaux);
        if (!usado[i])
        {
            usado[i] = true;
            llaves[i] = llaveaux;
        }
    }
    void arista(const string &principio, const string &dst)
    {
        existeNodo(principio);
        existeNodo(dst);
        int i = colisiones(principio);
        valores[i].push_back(dst);
    }
    vector<string> &vadyacencia(const string &llaveaux)
    {
        int i = colisiones(llaveaux);
        return valores[i];
    }

    void llavestabla(vector<string> &out) const
    {
        for (int i = 0; i < tamaño; ++i)
            if (usado[i])
                out.push_back(llaves[i]);
    }
};

struct Node
{
    string nombre;
    int numNodo;
    vector<Node *> vadyacencia;
};
struct HashStrPtr
{
    static const int tamaño = 20000;
    string llaves[tamaño];
    Node *valores[tamaño];
    bool usado[tamaño];

    HashStrPtr()
    {
        for (int i = 0; i < tamaño; ++i)
        {
            usado[i] = false;
            valores[i] = nullptr;
        }
    }

    unsigned long h(const string &valor) const
    {
        unsigned long clave = 0;
        for (char c : valor)
            clave = clave * 131u + (unsigned char)c;
        return clave;
    }
    int colisiones(const string &llaveaux) const
    {
        unsigned long i = h(llaveaux) % tamaño;
        while (usado[i] && llaves[i] != llaveaux)
            i = (i + 1) % tamaño;
        return (int)i;
    }
    void set(const string &llaveaux, Node *ptr)
    {
        int i = colisiones(llaveaux);
        if (!usado[i])
        {
            usado[i] = true;
            llaves[i] = llaveaux;
        }
        valores[i] = ptr;
    }
    Node *get(const string &llaveaux) const
    {
        int i = colisiones(llaveaux);
        return (usado[i] && llaves[i] == llaveaux) ? valores[i] : nullptr;
    }
    bool existe(const string &llaveaux) const
    {
        int i = colisiones(llaveaux);
        return usado[i] && llaves[i] == llaveaux && valores[i] != nullptr;
    }
};

long long DFS(Node *u, Node *objetivo, vector<char> &camino)
{
    if (u == objetivo)
        return 1;
    camino[u->numNodo] = 1;
    long long ans = 0;
    for (size_t i = 0; i < u->vadyacencia.size(); ++i)
    {
        Node *v = u->vadyacencia[i];
        if (!camino[v->numNodo])
            ans += DFS(v, objetivo, camino);
    }
    camino[u->numNodo] = 0;
    return ans;
}

int main()
{
    HashStrVec table;
    string line;
    while (getline(cin, line))
    {
        size_t p = line.find(':');
        if (p == string::npos)
            continue;

        string principio = line.substr(0, p);
        string final = line.substr(p + 1);
        string aux;
        for (size_t i = 0; i <= final.size(); ++i)
        {
            char c = (i < final.size() ? final[i] : ' ');
            if (!isspace((unsigned char)c))
            {
                aux.push_back(c);
            }
            else if (!aux.empty())
            {
                table.arista(principio, aux);
                aux.clear();
            }
        }

        if (!table.existe(principio))
            table.existeNodo(principio);
    }

    vector<string> names;
    table.llavestabla(names);
    if (names.empty())
    {
        cout << 0 << "\n";
        return 0;
    }

    vector<Node> nodes;
    nodes.reserve(names.size());
    for (size_t i = 0; i < names.size(); ++i)
    {
        Node n;
        n.nombre = names[i];
        n.numNodo = (int)i;
        nodes.push_back(n);
    }

    HashStrPtr nombrePunt;
    for (size_t i = 0; i < nodes.size(); ++i)
    {
        nombrePunt.set(nodes[i].nombre, &nodes[i]);
    }
    for (size_t i = 0; i < nodes.size(); ++i)
    {
        const string &actnom = nodes[i].nombre;
        vector<string> &adyacentes = table.vadyacencia(actnom);
        for (size_t j = 0; j < adyacentes.size(); ++j)
        {
            Node *v = nombrePunt.get(adyacentes[j]);
            if (v)
                nodes[i].vadyacencia.push_back(v);
        }
    }

    Node *S = nombrePunt.get("you");
    Node *T = nombrePunt.get("out");
    vector<char> camino(nodes.size(), 0);
    long long ans = DFS(S, T, camino);

    cout << ans << "\n";
    return 0;
}