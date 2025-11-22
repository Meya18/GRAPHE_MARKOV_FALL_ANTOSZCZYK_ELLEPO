#ifndef __UTILS_H__
#define __UTILS_H__

typedef struct s_cell{
    int top;
    float prob;
    struct s_cell* next;
}t_cell;

typedef struct s_list{
    t_cell* head;
}t_list;

typedef struct s_adjacente{
    t_list* list_a;
    int taille;
}tlist_adjacence;

static char *getID(int i);
t_cell * createCell(int top, float prob);
t_list createEmpty();
void add_cell(t_list * list, int top, float prob);
void display_list(t_list list);
tlist_adjacence* creerListeAdjacence(int taille);
void displayListeAdjacence(tlist_adjacence* graphe);
tlist_adjacence* readGraph(const char *filename);
void verifierGrapheMarkov(tlist_adjacence *graphe);
void exportMermaid(tlist_adjacence *graphe, const char *filename);
#endif