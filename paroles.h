#ifndef PAROLES_H   
#define PAROLES_H
#define MAX_LIGNES 200
#define TAILLE_TEXTE 300


typedef struct {
    float temps;
    char texte[TAILLE_TEXTE];
} Ligne;

int ChargerParoles(const char *chemin, Ligne paroles[], int max);

#endif