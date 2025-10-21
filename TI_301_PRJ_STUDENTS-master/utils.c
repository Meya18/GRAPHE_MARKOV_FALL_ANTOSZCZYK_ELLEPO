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
    // Initialiser chaque liste du tableau à vide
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


