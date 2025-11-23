#include "stdio.H"
#include <malloc.h>
#include "hasse.h"
#include <string.h>
#include "utils.h"


void removetransitiveLinks(t_alink *p_link_array)
{
    int i = 0;
    while (i < p_link_array->nb_link)
    {
        t_link link1 = p_link_array->link[i];
        int j = 0;
        int to_remove = 0;

        while (j < p_link_array->nb_link && !to_remove)
        {
            if (j != i)
            {
                t_link link2 = p_link_array->link[j];

                if (link1.start == link2.start)
                {
                    // cherche un lien link2.end -> link1.end
                    int k = 0;
                    while (k < p_link_array->nb_link && !to_remove)
                    {
                        if (k != j && k != i)
                        {
                            t_link link3 = p_link_array->link[k];

                            if (link3.start == link2.end &&
                                link3.end   == link1.end)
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
            // suppression en remplaçant par le dernier
            p_link_array->link[i] =
                p_link_array->link[p_link_array->nb_link - 1];

            p_link_array->nb_link--;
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
//PARCOURS!!!!
int min(int a, int b) {
    if (a < b)
        return a;
    else
        return b;
}
void parcours(
    int v,
    t_tarjan_vertex *vertices,
    tlist_adjacence *graphe,
    Stack *stack,
    t_partition *partition,
    int *index_counter
) {
    //Initialiser le sommet
    vertices[v].index = *index_counter;
    vertices[v].lowlink = *index_counter;
    (*index_counter)++;

    push(stack, v);
    vertices[v].onStack = 1;

    // Parcourir tous les successeurs de v
    t_cell *courant = graphe->list_a[v].head;
    while (courant != NULL) {
        int w = courant->top;  // successeur de v

        if (vertices[w].index == -1) {
            // w pas encore visité → appel récursif
            parcours(w, vertices, graphe, stack, partition, index_counter);
            vertices[v].lowlink = min(vertices[v].lowlink, vertices[w].lowlink);
        }
        else if (vertices[w].onStack) {
            // w encore dans la pile → mise à jour lowlink
            vertices[v].lowlink = min(vertices[v].lowlink, vertices[w].index);
        }

        courant = courant->next;  // passer au successeur suivant
    }

    // Si v est une racine de composante
    if (vertices[v].lowlink == vertices[v].index) {
        t_classe c;
        char nom[10];
        sprintf(nom, "C%d", partition->count + 1);
        initClasse(&c, nom);

        int w;
        do {
            w = pop(stack);
            vertices[w].onStack = 0;
            addInClasse(&c, w);
        } while (w != v);

        addClasseToPartition(partition, c);
    }
}
//Initialisation d'une partition vide, des t_tarjan_vertex, une pile vide et des parcours
t_partition tarjan(tlist_adjacence *graphe) {
    int n = graphe->taille;

    t_partition partition;
    initPartition(&partition);

    t_tarjan_vertex *vertices = malloc(n * sizeof(t_tarjan_vertex));
    for (int i = 0; i < n; i++) {
        vertices[i].id = i;
        vertices[i].index = -1;
        vertices[i].lowlink = -1;
        vertices[i].onStack = 0;
    }

    Stack *stack = initStack(n);

    int index_counter = 0;

    for (int v = 0; v < n; v++) {
        if (vertices[v].index == -1) {
            parcours(v, vertices, graphe, stack, &partition, &index_counter);
        }
    }

    free(stack->data);
    free(stack);
    free(vertices);

    return partition;
}
//recenser les liens//

int* sommetVersClasse(t_partition *partition, int n) {
    // créer un tableau pour chaque sommet
    int *tableau = malloc(n * sizeof(int));
    // initialiser à -1 (non attribué)
    for (int i = 0; i < n; i++)
        tableau[i] = -1;
    // parcourir toutes les classes et remplir le tableau
    for (int c = 0; c < partition->count; c++) {
        t_classe classe = partition->classes[c];
        for (int s = 0; s < classe.nbre_som; s++) {
            int sommet = classe.vertices[s];
            tableau[sommet] = c;  // sommet appartient à la classe c
        }
    }
    return tableau;
}

void creerLiensEntreClasses(tlist_adjacence *graphe, t_partition *partition, t_alink *liens) {
    int n = graphe->taille;
    int *tableauClasse = sommetVersClasse(partition, n);

    liens->nb_link = 0; // initialiser le nombre de liens

    for (int i = 0; i < n; i++) {
        int Ci = tableauClasse[i];

        t_cell *courant = graphe->list_a[i].head;
        while (courant != NULL) {
            int j = courant->top;
            int Cj = tableauClasse[j];

            if (Ci != Cj) {
                // vérifier si le lien existe déjà
                int existe = 0;
                for (int k = 0; k < liens->nb_link; k++) {
                    if (liens->link[k].start == Ci && liens->link[k].end == Cj) {
                        existe = 1;
                    }
                }

                // ajouter le lien si inexistant
                if (!existe && liens->nb_link < 100) {
                    liens->link[liens->nb_link].start = Ci;
                    liens->link[liens->nb_link].end = Cj;
                    liens->nb_link++;
                }
            }

            courant = courant->next;
        }
    }

    free(tableauClasse);
}

void Caracteristiquesgraphe (t_partition *partition, t_alink *liens) {

    int nb_classes = partition->count;
    int nombre_absorbants = 0;
    int c = 0;
    while (c < nb_classes) {
        t_classe *cl = &(partition->classes[c]);
        // Déterminer si la classe a une sortie
        int transitoire = 0;
        int i = 0;
        while (i < liens->nb_link) {
        // Déterminer si une classe est transistoire
            if (liens->link[i].start == c) {
                transitoire = 1;   // une sortie trouvée
            }
            i++;
        }
        // Déterminer si une classe est persistante
        if (transitoire == 1) {
            printf("Classe %s : transitoire (", cl->name);
        } else {
            printf("Classe %s : persistante (", cl->name);
        }
        // Liste des sommets
        int s = 0;
        while (s < cl->nbre_som) {
            printf("%d", cl->vertices[s] + 1);   // affichage 1-based
            if (s < cl->nbre_som - 1) {
                printf(", ");
            }
            s++;
        }
        printf(")\n");

        // Détecter les états absorbants : état absorbant = classe persistante + taille 1
        if ((transitoire == 0) && (cl->nbre_som == 1)) {
            printf("  -> L'état %d est absorbant.\n", cl->vertices[0] + 1);
            nombre_absorbants++;
        }

        c++;
    }
    // Déterminer si le graphe est irréductible
    if (nb_classes == 1) {
        printf("Le graphe est irreductible.\n");
    } else {
        printf("Le graphe n'est pas irreductible.\n");
    }
    if (nombre_absorbants == 0) {
        printf("Aucun etat absorbant.\n");
    } else {
        printf("Nombre d'etats absorbants : %d\n", nombre_absorbants);
    }
}

//export_hasse
static char *getClasseName(t_classe *c)
{
    return (char*) c->name;
}

void exportHasse(t_partition *partition, t_alink *liens, const char *filename)
{
    FILE *file = fopen(filename, "wt");
    if (!file) {
        perror("exportHasse: unable to create file");
        exit(EXIT_FAILURE);
    }

    fprintf(file,
        "---\n"
        "config:\n"
        "  layout: elk\n"
        "  theme: neo\n"
        "  look: neo\n"
        "---\n"
        "flowchart TB\n\n"
    );

    // --- Écriture des noeuds (classes) ---
    for (int i = 0; i < partition->count; i++) {
        t_classe *c = &partition->classes[i];

        fprintf(file, "%s([\"", c->name);

        for (int s = 0; s < c->nbre_som; s++) {
            fprintf(file, "%d", c->vertices[s] + 1);
            if (s < c->nbre_som - 1)
                fprintf(file, ",");
        }

        fprintf(file, "\"])\n");
    }

    fprintf(file, "\n");

    // --- Écriture des liens ---
    for (int i = 0; i < liens->nb_link; i++) {
        int A = liens->link[i].start;
        int B = liens->link[i].end;

        fprintf(file, "%s --> %s\n",
                partition->classes[A].name,
                partition->classes[B].name);
    }

    fclose(file);
}
