#include <math.h>      
#include <string.h>    
#include "fft.h"       
#define PI_F  3.14159265f 
#define LISSAGE   0.8f //pour eviter que les barres tremblent
#define MIN_DB  -100.0f //en dessous de -100db, barre à 0
#define MAX_DB  -30.0f //au dela de -30, barre à 1


typedef struct { float reel; float imaginaire; } Complexe; //reel, barre vers la droite, imaginaire, barre vers le haut

float seau[TAILLE_FFT];       //les 2048 dernières mesures, buffer
Complexe table[TAILLE_FFT];      
float ancienne[NB_COLONNES];  //image précédente pour le lissage
float spectre[NB_COLONNES];   


void FFT_Init(void)
{
    
    for (int i = 0; i < TAILLE_FFT; i++) { //on vide le seau
        seau[i] = 0.0f;
    }

    for (int k = 0; k < NB_COLONNES; k++) { //on vide le lissage et le resultat
        ancienne[k] = 0.0f;
        spectre[k] = 0.0f;
    }
}


void CallbackAudio(void *buffer, unsigned int frames){

    float *mesures = (float *)buffer;
    unsigned int debut = 0;

    if (frames > TAILLE_FFT) {
        debut = frames - TAILLE_FFT;  
    }
    unsigned int n = frames - debut; //nombre de mesures qu'on ajoute au son

    memmove(seau, seau + n, (TAILLE_FFT - n) * sizeof(float)); //on decale les valeurs pour laisser de la place aux nouvelles mesures

    for (unsigned int i = 0; i < n; i++) {
        float gauche = mesures[(debut + i) * 2];   //son en stereo donc deux canaux audio      
        float droite = mesures[(debut + i) * 2 + 1];    
        seau[TAILLE_FFT - n + i] = (gauche + droite) / 2.0f;   //on fait la moyenne pour transformer en un canal mono
    }
}


static void FFT_Algorithme(Complexe *spectrum, int n){ //Calcul de la transformée de fourier pour sortir des fréquences :algorithme Cooley Turkey
   
    int j = 0;
    for (int i = 1; i < n - 1; i++)
    {
        int bit = n >> 1;   // re organisation des données avant calcul
        while (j >= bit)
        {
            j -= bit;
            bit >>= 1;
        }
        j += bit;
        if (i < j){
            Complexe temp = spectrum[i];
            spectrum[i] = spectrum[j];
            spectrum[j] = temp;
        }
    }

    for (int len = 2; len <= n; len <<= 1)
    {
        float angle = -2.0f*PI_F/len;
        Complexe twiddleUnit = { cosf(angle), sinf(angle) };

       
        for (int i = 0; i < n; i += len)
        {
            Complexe twiddleCurrent = { 1.0f, 0.0f };  


            for (int j = 0; j < len/2; j++)
            {
                Complexe even = spectrum[i + j];            
                Complexe odd = spectrum[i + j + len/2];   

                Complexe twiddledOdd = {
                    odd.reel*twiddleCurrent.reel - odd.imaginaire*twiddleCurrent.imaginaire,
                    odd.reel*twiddleCurrent.imaginaire + odd.imaginaire*twiddleCurrent.reel
                };

                spectrum[i + j].reel = even.reel + twiddledOdd.reel;
                spectrum[i + j].imaginaire = even.imaginaire + twiddledOdd.imaginaire;
                spectrum[i + j + len/2].reel = even.reel - twiddledOdd.reel;
                spectrum[i + j + len/2].imaginaire = even.imaginaire - twiddledOdd.imaginaire;

                float twiddleRealNext = twiddleCurrent.reel*twiddleUnit.reel - twiddleCurrent.imaginaire*twiddleUnit.imaginaire;
                twiddleCurrent.imaginaire = twiddleCurrent.reel*twiddleUnit.imaginaire + twiddleCurrent.imaginaire*twiddleUnit.reel;
                twiddleCurrent.reel = twiddleRealNext;
            }
        }
    }
}


void FFT_Calculer(void){
   
    for (int i = 0; i < TAILLE_FFT; i++) { //fenetre de blackman pour creer un fondu
        float x = (2.0f * PI_F * i) / (TAILLE_FFT - 1.0f);
        float poids = 0.42f - 0.5f * cosf(x) + 0.08f * cosf(2.0f * x);
        table[i].reel = seau[i] * poids;    
        table[i].imaginaire = 0.0f;     
    }


    FFT_Algorithme(table, TAILLE_FFT); //on met les frequences dans un tableau

  
    for (int k = 0; k < NB_COLONNES; k++) { //pour chaque frequence on calcule son intesnité
        float re = table[k].reel;
        float im = table[k].imaginaire;
       
        float magnitude = sqrtf(re * re + im * im) / TAILLE_FFT;
  
        ancienne[k] = LISSAGE * ancienne[k] + (1.0f - LISSAGE) * magnitude; //lissage afin que le passafe de barre ne soit pas violent, on prend 80%de l'ancienne valeur et 20% de la nouvelle
       
        float m = ancienne[k];
        if (m < 1e-10f) m = 1e-10f;              
        float db = 20.0f * log10f(m);

        float valeur = (db - MIN_DB) / (MAX_DB - MIN_DB); //on transforme les intensités en décibels pour avoir des ecarts plus faciles a exploiter

        if (valeur < 0.0f) valeur = 0.0f; //on transforme le resultat en valeur entre 0 et 1 et on les places dans le tableau spectre
        if (valeur > 1.0f) valeur = 1.0f;
        spectre[k] = valeur;
    }
}

float FFT_Barre(int i) //recuperer la hauteur des barres
{
    float somme = 0.0f;
    for (int j = 0; j < BINS_PAR_BARRE; j++) {
        somme = somme + spectre[i * BINS_PAR_BARRE + j]; 
    }
    return somme / BINS_PAR_BARRE;
}



