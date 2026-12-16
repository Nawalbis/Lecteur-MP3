#ifndef FFT_H
#define FFT_H
#define TAILLE_FFT      2048
#define NB_COLONNES     (TAILLE_FFT / 2)
#define NB_BARRES       128
#define BINS_PAR_BARRE  2
#define COLONNE_BASSE_MIN 1
#define COLONNE_BASSE_MAX 7
#define BASSE_MIN 0.50f
#define BASSE_MAX 0.95f


void  FFT_Init(void);

void  CallbackAudio(void *buffer, unsigned int frames);

void  FFT_Calculer(void);

float FFT_Barre(int i);

float FFT_Basses(void);

#endif  