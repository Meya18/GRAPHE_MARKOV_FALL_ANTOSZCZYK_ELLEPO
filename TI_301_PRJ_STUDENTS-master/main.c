#include <stdio.h>
#include <stdlib.h>
#include "utils.h"
#include "hasse.h"
#include "matrix.h"

int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("Usage: %s fichier_graphe.txt\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    printf("=== Chargement du graphe : %s ===\n", filename);

    // 1) Lecture du graphe
    tlist_adjacence *graphe = readGraph(filename);
    printf("Graphe charge avec %d sommets.\n\n", graphe->taille);

    // 2) Affichage
    printf("=== Liste d'adjacence ===\n");
    displayListeAdjacence(graphe);
    printf("\n");

    // 3) Vérifier si Markov
    printf("=== Vérification Markov ===\n");
    verifierGrapheMarkov(graphe);
    printf("\n");

    // 4) Tarjan
    printf("=== Tarjan ===\n");
    t_partition partition = tarjan(graphe);

    for (int c = 0; c < partition.count; c++) {
        t_classe *cl = &partition.classes[c];
        printf("%s : { ", cl->name);
        for (int k = 0; k < cl->nbre_som; k++) {
            printf("%d ", cl->vertices[k] + 1);
        }
        printf("}\n");
    }
    printf("\n");

    // 5) Création des liens entre classes
    t_alink liens;
    creerLiensEntreClasses(graphe, &partition, &liens);

    // 6) Suppression liens transitifs (Hasse)
    removetransitiveLinks(&liens);

    // 7) Affichage caractéristiques du graphe
    printf("=== Caractéristiques du graphe ===\n");
    Caracteristiquesgraphe(&partition, &liens);
    printf("\n");

    // 8) Export des graphes
    printf("=== Export Mermaid ===\n");
    exportMermaid(graphe, "graphe.md");
    printf(" -> graphe.md genere\n");

    exportHasse(&partition, &liens, "hasse.md");
    printf(" -> hasse.md genere\n\n");

    // 9) Partie stationnaire & période
    printf("=== Analyse des classes persistantes ===\n");

    // Créer matrice complete
    t_matrix M = matrixFromAdjacency(graphe);

    for (int c = 0; c < partition.count; c++) {
        t_classe *cl = &partition.classes[c];

        // Vérifier si la classe est persistante
        int estTransitoire = 0;
        for (int k = 0; k < liens.nb_link; k++) {
            if (liens.link[k].start == c) estTransitoire = 1;
        }

        if (estTransitoire)
            continue;  // On saute les classes transitoires

        printf("\nClasse persistante %s : ", cl->name);
        for (int s = 0; s < cl->nbre_som; s++)
            printf("%d ", cl->vertices[s] + 1);
        printf("\n");

        // Extraire la matrice sous-jacente
        t_matrix S = subMatrix(M, partition, c);

        // Calcul distribution stationnaire
        double *stationary = malloc(S.rows * sizeof(double));

        computeStationaryByIteration(S, stationary, 1000, 1e-12);

        printf("Distribution stationnaire : [ ");
        for (int i = 0; i < S.rows; i++)
            printf("%.4f ", stationary[i]);
        printf("]\n");

        // Calcul période
        int per = getPeriod(S);
        printf("Periode de la classe : %d\n", per);

        free(stationary);
        freeMatrix(&S);
    }

    freeMatrix(&M);

    printf("\n=== FIN ===\n");

    return EXIT_SUCCESS;
}
