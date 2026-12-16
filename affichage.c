#include <stdio.h>
#include <string.h>
#include "raylib.h"
#include "paroles.h"
#include "affichage.h"   

void afficherParoles(Font font, Music musique, Ligne paroles[], int nbLignes){

    float t = GetMusicTimePlayed(musique); //temps de lecture écoulé

    int courante = -1; //numéro de la ligne à afficher, on peut pas mettre zéro car existante

    //Chaque fois que l'heure d'une ligne est passée on mémorise son numéro
    for (int i = 0; i < nbLignes; i++) {
        if (t >= paroles[i].temps) {
            courante = i;
        }
    }

    if (courante == -1) {
        DrawTextEx(font, "...", (Vector2){450, 300},28, 2, RAYWHITE); //tant que la première ligne n'est pas affichée on met '...'
        return;
    }

    char texte[300];
    strcpy(texte, paroles[courante].texte); //ON fait une copie du texte

    //Retour a la ligne au premier espace au milieu des paroles
    if (MeasureTextEx(font, texte, 24, 2).x > 450) {
        int i = strlen(texte) / 2;

        while (texte[i] != ' ' && texte[i] != '\0') {
            i++;
        }

        if (texte[i] == ' ') {
            texte[i] = '\n';
        }
    }

    DrawTextEx(font, texte, (Vector2){450, 300},24, 2, RAYWHITE);
}

