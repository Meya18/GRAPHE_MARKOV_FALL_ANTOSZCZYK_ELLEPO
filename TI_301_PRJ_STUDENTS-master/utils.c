#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

static char *getID(int i)
{
    // translate from 1,2,3, .. ,500+ to A,B,C,..,Z,AA,AB,...
    static char buffer[10];
    char temp[10];
    int index = 0;

    i--; // Adjust to 0-based index
    while (i >= 0)
    {
        temp[index++] = 'A' + (i % 26);
        i = (i / 26) - 1;
    }

    // Reverse the string to get the correct order
    for (int j = 0; j < index; j++)
    {
        buffer[j] = temp[index - j - 1];
    }
    buffer[index] = '\0';

    return buffer;
}

//création de la cellule
t_cell * createCell(int top, float prob) {
    t_cell * new;
    new = (t_cell*)malloc(sizeof(t_cell));
    new->top = top;
    new->prob = prob;
    new->next = NULL;
    return new;
}

// création d'une cellule vide
t_list createEmpty() {
    t_list list;
    list.head = NULL;
    return list;
}

// afficher une cellule à une liste
void add_cell(t_list * list, int top, float prob) {
    t_cell * new= createCell(top, prob);
    new -> next = list -> head;
    list -> head = new;
    return;
}

//afficher liste
void display_list(t_list list) {
    t_cell * cur = list.head;
    while (cur != NULL) {
        printf("%d , %f", cur->top , cur->prob);
    }
}

//création liste adjacence
tlist_adjacence* creerListeAdjacence(int taille) {
    tlist_adjacence* graphe = (tlist_adjacence*) malloc(sizeof(tlist_adjacence));
    graphe->taille = taille;
    graphe->list_a = (t_list*) malloc(taille * sizeof(t_list));
    // Initialiser chaque list du tableau à vide
    for (int i = 0; i < taille; i++) {
        graphe->list_a[i].head = NULL;
    }

    return graphe;
}
//afficher liste adjacence
void displayListeAdjacence(tlist_adjacence* graphe) {
    int i;
    t_cell* cur;

    for (i = 0; i < graphe->taille; i++) {
        printf("Sommet %d :", i);
        cur = graphe->list_a[i].head;

        while (cur!= NULL) {
            printf(" -> %d (%f)", cur->top, cur->prob);
            cur = cur->next;
        }

        printf("\n");
    }
}

tlist_adjacence* readGraph(const char *filename) {
    FILE *file = fopen(filename, "rt"); // ouverture en lecture texte
    if (file == NULL) {
        perror("Could not open file for reading");
        exit(EXIT_FAILURE);
    }

    int nbvert, depart, arrivee;
    float proba;

    // Lecture du nombre de sommets
    if (fscanf(file, "%d", &nbvert) != 1) {
        perror("Could not read number of vertices");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    // Création d’une liste d’adjacence vide
    tlist_adjacence* graphe = creerListeAdjacence(nbvert);

    // Lecture des arêtes ligne par ligne
    while (fscanf(file, "%d %d %f", &depart, &arrivee, &proba) == 3) {
        // Ajoute une cellule dans la liste du sommet 'depart'
        add_cell(&(graphe->list_a[depart]), arrivee, proba);
    }

    fclose(file);
    return graphe;
}

void verifierGrapheMarkov(tlist_adjacence *graphe) {
    int estMarkov = 1;

    for (int i = 0; i < graphe->taille; i++) {
        float somme = 0.0f;
        t_cell *cur = graphe->list_a[i].head;

        while (cur != NULL) {
            somme += cur->prob;
            cur = cur->next;
        }

        if (somme < 0.99f || somme > 1.01f) {
            estMarkov = 0;
            printf("La somme des probabilites du sommet %d est %.2f\n", i+1, somme);
        }
    }

    if (estMarkov)
        printf("Le graphe est un graphe de Markov\n");
    else
        printf("Le graphe n'est PAS un graphe de Markov\n");
}


void exportMermaid(tlist_adjacence *graph, const char *filename) {
    FILE *file = fopen(filename, "wt");
    if (file == NULL) {
        perror("Erreur : impossible de créer le fichier Mermaid");
        exit(EXIT_FAILURE);
    }

    fprintf(file,
        "---\n"
        "config:\n"
        "  layout: elk\n"
        "  theme: neo\n"
        "  look: neo\n"
        "---\n"
        "flowchart LR\n"
    );

    // Sommets
    for (int i = 0; i < graph->taille; i++) {
        fprintf(file, "%s((%d))\n", getID(i + 1), i + 1);
    }

    // Arêtes
    for (int i = 0; i < graph->taille; i++) {
        t_cell *courant = graph->list_a[i].head;
        while (courant != NULL) {
            fprintf(file, "%s -->|%.2f| %s\n",
                    getID(i + 1),
                    courant->prob,
                    getID(courant->top + 1));
            courant = courant->next;
        }
    }

    fclose(file);
}
