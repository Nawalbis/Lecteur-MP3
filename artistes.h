#ifndef ARTISTES_H    
#define ARTISTES_H
#include <stddef.h>     
#include "raylib.h"    
#define NB_ARTISTES 5   
#define NB_ALBUMS   3  


typedef struct {
    const char *titre;      
    const char *mp3;            
    const char *lrc;          
    const char *cheminPochette; 
    const char *cheminVinyle;    
    Texture2D pochette;        
    Texture2D vinyle;      
    Rectangle rectangle;   
                            
} Album;

typedef struct {
    const char *nom;                                                 
    Color couleur;              
    Rectangle rectangle;      
    Album albums[NB_ALBUMS];                                    
} Artiste;


void InitArtistes(Artiste artistes[]);

void ChargerImages(Artiste artistes[]);

void DecharperImages(Artiste artistes[]);

#endif