#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct
{
    int numarator;
    int numitor;
} Fractie;

int cmmdc(int a, int b)
{
    a = abs(a);
    b = abs(b);
    while (b != 0)
    {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

Fractie simplifica(Fractie f)
{
    if (f.numarator == 0 || f.numitor == 0)
    {
        f.numarator = 0;
        f.numitor = 1;
        return f;
    }
    int comun = cmmdc(f.numarator, f.numitor);
    if (comun != 0)
    {
        f.numarator /= comun;
        f.numitor /= comun;
    }
    return f;
}

int main()
{
    FILE *file = fopen("data.txt", "r");
    if (file == NULL)
    {
        printf("Eroare: Nu s-a putut deschide fisierul data.txt!\n");
        printf("Asigura-te ca fisierul exista in acelasi folder cu executabilul.\n");
        return 1;
    }
    char linie[256];
    fgets(linie, sizeof(linie), file);
    int N = atoi(linie); //(numărul de prețuri istorice)
    fgets(linie, sizeof(linie), file);
    float dim = atof(linie); //(dimensiunea intervalului)
    fgets(linie, sizeof(linie), file);
    int nr_days = atoi(linie); //(numărul de zile pentru simulare)
    fgets(linie, sizeof(linie), file);
    float P_start = atof(linie); //(prețul de pornire)
    fgets(linie, sizeof(linie), file);
    float P_target = atof(linie); //(prețul țintă pe care îl urmărim)

    int i = 0;
    float prices[N];
    while (fgets(linie, sizeof(linie), file) != NULL)
    {
        prices[i] = atof(linie);
        i++;
    }

    int stari[N];
    for (int i = 0; i < N; i++)
    {
        stari[i] = (int)(prices[i] / dim);
    }

    Fractie T[1000][1000];

    for (int i = 0; i < 1000; i++)
    {
        for (int j = 0; j < 1000; j++)
        {
            T[i][j].numarator = 0;
            T[i][j].numitor = 1;
        }
    }

    int iesiri = 0;
    int t = 0;
    for (int i = 0; i < (N - 1); i++)
    {
        iesiri = 0;
        t = 0;

        for (int j = 0; j < (N - 1); j++)
        {
            if (stari[j] == stari[i])
            {
                iesiri++;
                if (stari[j + 1] == stari[i + 1])
                {
                    t++;
                }
            }
        }
        T[stari[i]][stari[i + 1]].numarator = t;
        T[stari[i]][stari[i + 1]].numitor = iesiri;
        T[stari[i]][stari[i + 1]] = simplifica(T[stari[i]][stari[i + 1]]);
    }
    int stare_start = (int)(P_start / dim);
    int stare_target = (int)(P_target / dim);

    Fractie st[1000];
    Fractie st_urmator[1000]; // Vector temporar in care strangem valorile pentru ziua urmatoare

    // Initializam vectorul curent cu 0/1 peste tot
    for (int i = 0; i < 1000; i++)
    {
        st[i].numarator = 0;
        st[i].numitor = 1;
    }

    st[stare_start].numarator = 1;
    st[stare_start].numitor = 1;

    // Incepem simularea zilelor
    for (int i = 0; i < nr_days; i++)
    {
        // Golim vectorul pentru ziua urmatoare inainte de a incepe mutarile
        for (int k = 0; k < 1000; k++)
        {
            st_urmator[k].numarator = 0;
            st_urmator[k].numitor = 1;
        }

        for (int j = 0; j < 1000; j++)
        {
            // Daca starea curenta j contine probabilitate in ziua asta
            if (st[j].numarator > 0)
            {
                // Verificam toate starile posibile k catre care starea j poate trimite probabilitati
                for (int k = 0; k < 1000; k++)
                {
                    if (T[j][k].numarator > 0)
                    {
                        Fractie inmultit;
                        inmultit.numarator = st[j].numarator * T[j][k].numarator;
                        inmultit.numitor = st[j].numitor * T[j][k].numitor;
                        inmultit = simplifica(inmultit);
                        if (st_urmator[k].numarator == 0)
                        {
                            // Daca nu avem nimic adunat inca in starea k, copiem direct valoarea inmultita
                            st_urmator[k] = inmultit;
                        }
                        else
                        {
                            Fractie adunat;
                            adunat.numarator = st_urmator[k].numarator * inmultit.numitor + inmultit.numarator * st_urmator[k].numitor;
                            adunat.numitor = st_urmator[k].numitor * inmultit.numitor;
                            st_urmator[k] = simplifica(adunat);
                        }
                    }
                }
            }
        }

        // S-a terminat ziua! Actualizam stările curente cu cele calculate pentru ziua urmatoare
        for (int k = 0; k < 1000; k++)
        {
            st[k] = st_urmator[k];
        }

        // AFISAREA REZULTATULUI PENTRU ZIUA CURENTA
        if (st[stare_target].numarator == 0)
        {
            printf("0\n");
        }
        else
        {
            printf("%d/%d\n", st[stare_target].numarator, st[stare_target].numitor);
        }
    }

    fclose(file);

    return 0;
}