#include <stdio.h>
#include <stdlib.h>

typedef struct noeud {
    int donnee;
    struct noeud* prec;
    struct noeud* suiv;
} noeud;
noeud* creerNoeud(int valeur) {
    noeud* nouveau = (noeud*)malloc(sizeof(noeud));
    if (!nouveau) {
        printf("Erreur d'allocation mémoire.\n");
        exit(EXIT_FAILURE);
    }
    nouveau->donnee = valeur;
    nouveau->prec = NULL;
    nouveau->suiv = NULL;
    return nouveau;
}

void insererTrie(noeud** head, int valeur) {
    noeud* nouveau = creerNoeud(valeur);

    if (*head == NULL || valeur < (*head)->donnee) {
        nouveau->suiv = *head;
        if (*head != NULL)
            (*head)->prec = nouveau;
        *head = nouveau;
        return head;
    }

    noeud* courant = *head;
    while (courant->suiv != NULL && courant->suiv->donnee < valeur) {
        courant = courant->suiv;
    }

    // Insertion après le nœud courant
    nouveau->suiv = courant->suiv;
    if (courant->suiv != NULL)
        courant->suiv->prec = nouveau;

    courant->suiv = nouveau;
    nouveau->prec = courant;
}
void afficherListe(noeud* head) {
    printf("Liste (ordre croissant) : ");
    while (head != NULL) {
        printf("%d", head->donnee);
        if (head->suiv != NULL) printf(" <-> ");
        head = head->suiv;
    }
    printf("\n");
}
int main() {
    noeud* tete = NULL;
    int n, valeur;

    printf("Combien de valeurs voulez-vous insérer ? ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Entrez la valeur %d : ", i + 1);
        scanf("%d", &valeur);
        insererTrie(&tete, valeur);
    }

    printf("\nListe triée après insertion initiale :\n");
    afficherListe(tete);

    printf("\nEntrez une nouvelle valeur à insérer : ");
    scanf("%d", &valeur);
    insererTrie(&tete, valeur);

    printf("\nListe après insertion de %d :\n", valeur);
    afficherListe(tete);

    return 0;
}

