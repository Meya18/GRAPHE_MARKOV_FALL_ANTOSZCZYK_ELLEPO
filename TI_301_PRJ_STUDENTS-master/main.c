#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include "utils.h"
#include "hasse.h"
#include "matrix.h"

// ==============================
// Partie 3 : traitement matrice
// ==============================
void partie3_matrice_stationnaire() {
    printf("\n=== Partie 3 : Matrice stationnaire (donnee integree) ===\n");
    int n = 4;
    t_matrix M = createEmptyMatrix(n);
    M.data[0][0] = 0.5;  M.data[0][1] = 0.3;  M.data[0][2] = 0.1;  M.data[0][3] = 0.1;
    M.data[1][0] = 0.2;  M.data[1][1] = 0.5;  M.data[1][2] = 0.2;  M.data[1][3] = 0.1;
    M.data[2][0] = 0.1;  M.data[2][1] = 0.3;  M.data[2][2] = 0.5;  M.data[2][3] = 0.1;
    M.data[3][0] = 0.1;  M.data[3][1] = 0.2;  M.data[3][2] = 0.2;  M.data[3][3] = 0.5;

    printf("Matrice M :\n");
    for(int i=0;i<M.rows;i++){
        for(int j=0;j<M.cols;j++)
            printf("%8.3f ", M.data[i][j]);
        printf("\n");
    }

    t_matrix Mprev = createEmptyMatrix(n);
    t_matrix Mcurr = createEmptyMatrix(n);
    copyMatrix(Mprev, M);
    double diff;
    int k = 1;

    do {
        multiplyMatrices(Mprev, M, Mcurr);
        diff = diffMatrices(Mprev, Mcurr);
        printf("\nDifference M^%d et M^%d = %.6f\n", k, k+1, diff);
        copyMatrix(Mprev, Mcurr);
        k++;
    } while(diff >= 0.01 && k < 1000);

    printf("\n--- Matrice stationnaire ---\n");
    for(int i=0;i<Mcurr.rows;i++){
        for(int j=0;j<Mcurr.cols;j++)
            printf("%8.6f ", Mcurr.data[i][j]);
        printf("\n");
    }

    if(diff < 0.01)
        printf("Matrice a atteint l'etat stationnaire.\n");
    else
        printf("Matrice n'a pas atteint l'etat stationnaire apres %d multiplications.\n", k);

    freeMatrix(&M);
    freeMatrix(&Mprev);
    freeMatrix(&Mcurr);

}

// Main
int main(void) {
    system("chcp 65001 > nul");
    setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "C");

// ==============================
// Partie 1 : graphe manuel
// ==============================
    printf("\n=== Partie 1 : Graphe manuel ===\n");
    tlist_adjacence *adj = creerListeAdjacence(4);
    add_cell(&adj->list_a[0], 1, 0.95f);
    add_cell(&adj->list_a[0], 2, 0.04f);
    add_cell(&adj->list_a[0], 3, 0.01f);
    add_cell(&adj->list_a[1], 2, 0.90f);
    add_cell(&adj->list_a[1], 3, 0.05f);
    add_cell(&adj->list_a[1], 4, 0.05f);
    add_cell(&adj->list_a[2], 3, 0.80f);
    add_cell(&adj->list_a[2], 4, 0.20f);
    add_cell(&adj->list_a[3], 1, 1.00f);

    printf("\n--- Affichage du graphe manuel ---\n");
    displayListeAdjacence(adj);
    verifierGrapheMarkov(adj);
    exportMermaid(adj, "graphe_manuel_mermaid.txt");

// ==============================
// Partie 2 : graphe intégré (remplace lecture fichier)
// ==============================
    printf("\n=== Partie 2 : Graphe integre + Hasse ===\n");
    /*tlist_adjacence *g = readGraph("exemple1.txt");  // 1 ligne suffit si fonction existante
    if(!g) {
        printf("Lecture fichier échouée, utilisation du graphe intégré par défaut.\n");
        g = creerListeAdjacence(4);  // graphe fallback
        add_cell(&g->list_a[0], 1, 1.0f);
        add_cell(&g->list_a[1], 2, 1.0f);
        add_cell(&g->list_a[2], 3, 1.0f);
        add_cell(&g->list_a[3], 0, 1.0f);
    } exemple en lisant directement le graphe avec readgraph() */
    tlist_adjacence *g = creerListeAdjacence(4);  // 4 sommets exemple en dur
    add_cell(&g->list_a[0], 1, 1.0f);
    add_cell(&g->list_a[1], 2, 1.0f);
    add_cell(&g->list_a[2], 3, 1.0f);
    add_cell(&g->list_a[3], 0, 1.0f); // boucle exemple


    t_partition partition = tarjan(g);

    printf("\n=== Les classes ===\n");
    for(int i=0;i<partition.count;i++){
        printf("%s : {", partition.classes[i].name);
        for(int j=0;j<partition.classes[i].nbre_som;j++){
            printf("%d", partition.classes[i].vertices[j]);
            if(j<partition.classes[i].nbre_som-1) printf(",");
        }
        printf("}\n");
    }

    int *classOf = sommetVersClasse(&partition, g->taille);
    t_alink liens;
    liens.nb_link = 0;
    creerLiensEntreClasses(g, &partition, &liens);
    removetransitiveLinks(&liens);

    printf("\nLiens simplifies (Hasse) :\n");
    for(int k=0;k<liens.nb_link;k++)
        printf("C%d -> C%d\n", liens.link[k].start+1, liens.link[k].end+1);

    Caracteristiquesgraphe(&partition, &liens);
    free(classOf);

// ==============================
// Partie 3 : matrice stationnaire intégrée
// ==============================
    partie3_matrice_stationnaire();
    printf("\n=== FIN ===\n");
    return 0;

}

