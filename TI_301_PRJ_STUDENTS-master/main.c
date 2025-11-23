#include <stdio.h>
#include <stdlib.h>
#include "utils.h"
#include "hasse.h"   // selon ton organisation réelle
#include "matrix.h"  // si tu l'as mis dans un fichier séparé

int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Usage: %s fichier_graphe.txt\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    printf("=== Chargement du graphe : %s ===\n", filename);

    // 1) Lire le graphe
    tlist_adjacence *graphe = readGraph(filename);

    printf("\n--- Affichage de la liste d'adjacence ---\n");
    displayListeAdjacence(graphe);

    // 2) Vérifier que c'est un graphe de Markov
    printf("\n--- Vérification Markov ---\n");
    verifierGrapheMarkov(graphe);

    // 3) Tarjan : produire les composantes fortement connexes
    printf("\n--- Tarjan (composantes fortement connexes) ---\n");
    t_partition part = tarjan(graphe);

    printf("Nombre de classes trouvées : %d\n", part.count);
    for (int i = 0; i < part.count; i++) {
        printf("Classe %d : ", i);
        for (int j = 0; j < part.classes[i].nbre_som; j++) {
            printf("%d ", part.classes[i].vertices[j] + 1);
        }
        printf("\n");
    }

    // 4) Construction des liens Hasse
    printf("\n--- Construction des liens Hasse ---\n");
    t_alink liens;
    Caracteristiquesgraphe(&part, &liens);

    printf("Liens Hasse trouvés : %d\n", liens.nb_link);
    for (int i = 0; i < liens.nb_link; i++) {
        printf("%d -> %d\n", liens.link[i].start + 1, liens.link[i].end + 1);
    }

    // 5) Suppression des liens transitifs
    printf("\n--- Suppression des liens transitifs ---\n");
    removetransitiveLinks(&liens);

    printf("Liens Hasse (sans transitifs) : %d\n", liens.nb_link);
    for (int i = 0; i < liens.nb_link; i++) {
        printf("%d -> %d\n", liens.link[i].start + 1, liens.link[i].end + 1);
    }

    // 6) Export Mermaid
    printf("\n--- Export Mermaid ---\n");

    // export graphe
    char out_graph[256];
    sprintf(out_graph, "%s_graph.mmd", filename);
    exportMermaid(graphe, out_graph);
    printf("→ Fichier Mermaid du graphe généré : %s\n", out_graph);

    // export Hasse
    char out_hasse[256];
    sprintf(out_hasse, "%s_hasse.mmd", filename);
    exportHasse(&part, &liens, out_hasse);
    printf("→ Fichier Mermaid du Hasse généré : %s\n", out_hasse);

    printf("\n=== FIN ===\n");

    return 0;
}
