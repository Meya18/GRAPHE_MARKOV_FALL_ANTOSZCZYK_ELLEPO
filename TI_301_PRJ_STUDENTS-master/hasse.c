#include "stdio.H"
#include <malloc.h>
#include "hasse.h"
#include <string.h>
#include<utils.h>


void removeTransitiveLinks(t_link_array *p_link_array)
{
    int i = 0;
    while (i < p_link_array->log_size)
    {
        t_link link1 = p_link_array->links[i];
        int j = 0;
        int to_remove = 0;
        while (j < p_link_array->log_size && !to_remove)
        {
            if (j != i)
            {
                t_link link2 = p_link_array->links[j];
                if (link1.from == link2.from)
                {
                    // look for a link from link2.to to link1.to
                    int k = 0;
                    while (k < p_link_array->log_size && !to_remove)
                    {
                        if (k != j && k != i)
                        {
                            t_link link3 = p_link_array->links[k];
                            if ((link3.from == link2.to) && (link3.to == link1.to))
                            {
                                to_remove = 1;
                            }
                        }
                        k++;
                    }
                }
            }
            j++;
        }
        if (to_remove)
        {
            // remove link1 by replacing it with the last link
            p_link_array->links[i] = p_link_array->links[p_link_array->log_size - 1];
            p_link_array->log_size--;
        }
        else
        {
            i++;
        }
    }
}
//PARTIE 2!!!!!!
void initClasse(t_classe *c, const char *nom) {
    strcpy(c->name, nom);
    c->nbre_som = 0;
    c->capacity = 4; // Taille initiale
    c-> vertices = malloc(c->capacity * sizeof(int));
}

void addInClasse(t_classe *c, int idSommet) {
    if (c->nbre_som >= c->capacity) {
        c->capacity *= 2;
        c->vertices = realloc(c->vertices, c->capacity * sizeof(int));
    }
    c->vertices[c->nbre_som++] = idSommet;
}
void initPartition(t_partition *p) {
    p->count = 0;
    p->capacity = 4;
    p->classes = malloc(p->capacity * sizeof(t_classe));
}

void addClasseToPartition(t_partition *p, t_classe c) {
    if (p->count >= p->capacity) {
        p->capacity *= 2;
        p->classes = realloc(p->classes, p->capacity * sizeof(t_classe));
    }
    p->classes[p->count++] = c;
}

t_tarjan_vertex* initTarjanVertices(tlist_adjacence *graphe)
{
    int n = graphe->taille;
    t_tarjan_vertex *vertices = malloc(sizeof(t_tarjan_vertex) * n);

    if (!vertices) {
        printf("Erreur d'allocation vertices\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < n; i++) {
        vertices[i].id = i;
        vertices[i].index = -1;
        vertices[i].lowlink = -1;
        vertices[i].onStack = 0;
    }

    return vertices;
}
//pile pour tarjan
Stack *initStack(int capacity)
{
    Stack *s = malloc(sizeof(Stack));
    s->data = malloc(sizeof(int) * capacity);
    s->top = -1;
    s->capacity = capacity;
    return s;
}

void push(Stack *s, int val)
{
    s->data[++s->top] = val;
}

int pop(Stack *s)
{
    return s->data[s->top--];
}

int isEmpty(Stack *s)
{
    return s->top == -1;
}
