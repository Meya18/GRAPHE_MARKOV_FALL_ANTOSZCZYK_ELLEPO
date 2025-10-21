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

#endif