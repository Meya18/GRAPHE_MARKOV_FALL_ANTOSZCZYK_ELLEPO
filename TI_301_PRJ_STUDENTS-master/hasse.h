#ifndef __HASSE_H__
#define __HASSE_H__
#include <utils.h>
//PARTIE 2!!!!!!!!!!!!!

typedef struct {
    int id;          // identifiant réel du sommet
    int index;       // numérotation dans Tarjan
    int lowlink;     // numéro accessible le plus bas
    int onStack;     // 1 si dans la pile, sinon 0
} t_tarjan_vertex;

typedef struct {
    char name[10];
    int *vertices;       // tableau d'identifiants de sommets
    int nbre_som;           // combien de sommets dans la classe
    int capacity;        // capacité actuelle du tableau
} t_classe;

typedef struct {
    t_classe *classes; // tableau dynamique de classes
    int count;         // nombre de classes
    int capacity;      // capacité du tableau
} t_partition;

typedef struct {
    int *data;
    int top;
    int capacity;
} Stack;
///recenser liens///
typedef struct s_link {
    int start;
    int end;
} t_link;

typedef struct s_alink {
    t_link link[100];
    int nb_link;
} t_alink;

void removetransitiveLinks(t_alink *p_link_array);
void initClasse(t_classe *c, const char *nom);
void addInClasse(t_classe *c, int idSommet);
void initPartition(t_partition *p);
void addClasseToPartition(t_partition *p, t_classe c);
t_tarjan_vertex* initTarjanVertices(tlist_adjacence *graphe);
//pile pour tarjan
Stack *initStack(int capacity);
void push(Stack *s, int val);
int pop(Stack *s);
int isEmpty(Stack *s);
int min(int a, int b);
void parcours(
    int v,
    t_tarjan_vertex *vertices,
    tlist_adjacence *graphe,
    Stack *stack,
    t_partition *partition,
    int *index_counter
);
t_partition tarjan(tlist_adjacence *graphe);
int* sommetVersClasse(t_partition *partition, int n);
void creerLiensEntreClasses(tlist_adjacence *graphe, t_partition *partition, t_alink *liens);
void Caracteristiquesgraphe (t_partition *partition, t_alink *liens);
static char *getClasseName(t_classe *c);
void exportHasse(t_partition *partition, t_alink *liens, const char *filename);
/**
 * @brief Creates a link array from the given partition and graph.
 *
 * @param part The partition of the graph.
 * @param graph The adjacency list representation of the graph.
 * @return The created link array.
 */

#endif