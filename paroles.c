#include <stdio.h>     
#include <string.h>    
#include "paroles.h"

int ChargerParoles(const char *chemin, Ligne paroles[], int max) {
    FILE *fichier = fopen(chemin, "r");


    if (fichier == NULL) {
        printf("Impossible d'ouvrir %s\n", chemin);  
        return 0;                                    
    }

    char ligne[300];         
    int somme_lignes = 0;    


    while (somme_lignes < max && fgets(ligne, 300, fichier) != NULL) {
        int minutes;
        int secondes;
        int centiemes;

        //recuperation des minutes, secondes et centiemes de chaque ligne
        int lus = sscanf(ligne, "[%d:%d.%d]", &minutes, &secondes, &centiemes);

        //on garde la ligne si on a bien les 3 param et si la ligne a plus d'infos que l'horodatage
        if (lus == 3 && strlen(ligne) > 11) {

            //on va au debut des paroles
            char *texte = ligne + 11;
            texte[strcspn(texte, "\r\n")] = '\0'; //on retire le retour a la ligne


            if (texte[0] != '\0') {//si la ligne n'est pas vide
                paroles[somme_lignes].temps = minutes * 60.0f + secondes + centiemes / 100.0f; //on recupere le nombre de secondes
                strcpy(paroles[somme_lignes].texte, texte); //on copie les paroles

                somme_lignes++;     
            }
        }
    }


    fclose(fichier);
    return somme_lignes;    
}
