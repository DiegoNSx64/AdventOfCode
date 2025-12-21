#include <iostream>
#include <vector>
#include <string>
using namespace std;
int main()
{
    vector<string> tabla;
    string linea;
    while (getline(cin, linea))
    {
        tabla.push_back(linea);
    }

    const int nfilas = (int)tabla.size();
    const int ncolumnas = (int)tabla[0].size();
    int fila = 0, columna = -1;

    for (int c = 0; c < ncolumnas; ++c)
    {
        if (tabla[fila][c] == 'S')
        {
            columna = c;
        }
    }

    vector<char> actual(ncolumnas, 0), siguiente(ncolumnas, 0);
    actual[columna] = 1;

    long long resultado = 0;

    for (int r = fila + 1; r < nfilas; ++r)
    {
        for (int j = 0; j < ncolumnas; ++j)
        {
            siguiente[j] = 0;
        }

        for (int j = 0; j < ncolumnas; ++j)
        {
            if (!actual[j])
                continue;

            char cell = tabla[r][j];
            if (cell == '.')
            {
                siguiente[j] = 1;
            }
            else if (cell == '^')
            {
                resultado += 1;
                if (j - 1 >= 0)
                    siguiente[j - 1] = 1;
                if (j + 1 < ncolumnas)
                    siguiente[j + 1] = 1;
            }
        }
        actual.swap(siguiente);
    }

    cout << resultado << "\n";
    return 0;
}