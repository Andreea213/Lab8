#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NODURI 15
#define MAX_MUCHII 100


typedef struct {
    int u, v, cost;
} Muchie;


int parinte[MAX_NODURI];

int gaseste(int i) {
    if (parinte[i] == i) return i;
    return parinte[i] = gaseste(parinte[i]);
}

void uniune(int i, int j) {
    int radacina_i = gaseste(i);
    int radacina_j = gaseste(j);
    parinte[radacina_i] = radacina_j;
}

int comparare_muchii(const void* a, const void* b) {
    return ((Muchie*)a)->cost - ((Muchie*)b)->cost;
}


void Kruskal(Muchie muchii[], int nr_muchii, int nr_noduri) {
    qsort(muchii, nr_muchii, sizeof(Muchie), comparare_muchii);
    
    for (int i = 0; i < nr_noduri; i++) parinte[i] = i;

    printf("\n--- Rezultat Kruskal ---\n");
    FILE *f_out = fopen("rezultat_kruskal.csv", "w");
    fprintf(f_out, "U,V,Cost\n");

    int cost_total = 0, muchii_alese = 0;
    for (int i = 0; i < nr_muchii && muchii_alese < nr_noduri - 1; i++) {
        if (gaseste(muchii[i].u) != gaseste(muchii[i].v)) {
            uniune(muchii[i].u, muchii[i].v);
            printf("Muchie: %d - %d | Cost: %d\n", muchii[i].u, muchii[i].v, muchii[i].cost);
            fprintf(f_out, "%d,%d,%d\n", muchii[i].u, muchii[i].v, muchii[i].cost);
            cost_total += muchii[i].cost;
            muchii_alese++;
        }
    }
    printf("Cost Total Kruskal: %d\n", cost_total);
    fclose(f_out);
}


void Prim(int graf[MAX_NODURI][MAX_NODURI], int nr_noduri) {
    int parinte_prim[MAX_NODURI], cheie[MAX_NODURI];
    bool in_MST[MAX_NODURI];

    for (int i = 0; i < nr_noduri; i++) {
        cheie[i] = 1e9;
        in_MST[i] = false;
    }

    cheie[0] = 0;
    parinte_prim[0] = -1;

    printf("\n--- Rezultat Prim ---\n");
    FILE *f_out = fopen("rezultat_prim.csv", "w");
    fprintf(f_out, "U,V,Cost\n");

    for (int count = 0; count < nr_noduri - 1; count++) {
        int min = 1e9, u;
        for (int v = 0; v < nr_noduri; v++)
            if (!in_MST[v] && cheie[v] < min) { min = cheie[v]; u = v; }

        in_MST[u] = true;
        for (int v = 0; v < nr_noduri; v++)
            if (graf[u][v] && !in_MST[v] && graf[u][v] < cheie[v]) {
                parinte_prim[v] = u;
                cheie[v] = graf[u][v];
            }
    }

    int cost_total = 0;
    for (int i = 1; i < nr_noduri; i++) {
        printf("Muchie: %d - %d | Cost: %d\n", parinte_prim[i], i, graf[i][parinte_prim[i]]);
        fprintf(f_out, "%d,%d,%d\n", parinte_prim[i], i, graf[i][parinte_prim[i]]);
        cost_total += graf[i][parinte_prim[i]];
    }
    printf("Cost Total Prim: %d\n", cost_total);
    fclose(f_out);
}

int main() {
    Muchie muchii[MAX_MUCHII];
    int graf_matrice[MAX_NODURI][MAX_NODURI] = {0};
    int nr_muchii = 0;

  
    FILE *f_in = fopen("graf_intrare.csv", "r");
    if (!f_in) { printf("Eroare la deschiderea fisierului!\n"); return 1; }

    

    while (fscanf(f_in, "%d,%d,%d", &muchii[nr_muchii].u, &muchii[nr_muchii].v, &muchii[nr_muchii].cost) != EOF) {
        graf_matrice[muchii[nr_muchii].u][muchii[nr_muchii].v] = muchii[nr_muchii].cost;
        graf_matrice[muchii[nr_muchii].v][muchii[nr_muchii].u] = muchii[nr_muchii].cost;
        nr_muchii++;
    }
    fclose(f_in);

    Kruskal(muchii, nr_muchii, MAX_NODURI);
    Prim(graf_matrice, MAX_NODURI);

    return 0;
}
