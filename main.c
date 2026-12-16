#include <stdio.h>      
#include <string.h>    
#include "raylib.h"     
#include "paroles.h"
#include "affichage.h"
#include "artistes.h"
#include "fft.h"


//Les 3 états possibles du programme
typedef enum { ACCUEIL, ARTISTE, LECTEUR } Ecran;

int main(void){

    InitWindow(1000, 650, "Lecteur MP3");   
    InitAudioDevice();                     
    
    SetExitKey(KEY_NULL);        
    SetTargetFPS(60);   //60 frames par seconde
    Font font = LoadFont("Horizon-Font/Horizon.otf");

    //Tableau de 5 fiches artistes
    Artiste artistes[NB_ARTISTES];
    InitArtistes(artistes);
    ChargerImages(artistes);

    Ecran ecran = ACCUEIL;      
    int artisteChoisi = 0; //artiste choisi      
    int albumChoisi = 0;   //album selectionné   

    Music musique;               
    bool musiqueOk = false;      
    Ligne paroles[MAX_LIGNES];   //tableau des paroles de la chanson en cours
    int nbLignes = 0;            
    float angle = 0.0f;          
    bool quitter = false;       
    bool modeKaraoke = false;    //mode karaoke
    bool modeFFT = false;        //mode FFT  
    


    while (!WindowShouldClose() && !quitter) {
        //position de la souris
        Vector2 souris = GetMousePosition();
        bool clic = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        //selon la valeur de l'ecran on effectue un des case
        switch (ecran) {

            //Ecran d'accueil, choix d'un artiste
            case ACCUEIL:
                for (int i = 0; i < NB_ARTISTES; i++) {
                    //On regarde s'il y a eu un clic et on recupere le rectangle cliqué, qui est associé à un artiste
                    if (clic && CheckCollisionPointRec(souris, artistes[i].rectangle)) {
                        artisteChoisi = i;     
                        ecran = ARTISTE;      
                    }
                }
                if (IsKeyPressed(KEY_ESCAPE))
                    quitter = true;
                break;

            //Choix d'un album
            case ARTISTE:
                for (int i = 0; i < NB_ALBUMS; i++) {
                    if (clic && CheckCollisionPointRec(souris, artistes[artisteChoisi].albums[i].rectangle)) {
                        albumChoisi = i;
                        Album *a = &artistes[artisteChoisi].albums[i]; //pointeur vers l'album choisi afin de recuperer le fichier mp3 et lrc

                        musiqueOk = false;
                        if (a->mp3 != NULL && FileExists(a->mp3)) {
                            musique = LoadMusicStream(a->mp3); //on charge le fichier
                            PlayMusicStream(musique);  

                            FFT_Init(); //on vide le buffer pour remplir avec l'extrait
                            AttachAudioStreamProcessor(musique.stream, CallbackAudio); //on branche le fichier mp3 pour le calcul de la FFT
                            musiqueOk = true;
                        }

                        nbLignes = 0; //on part de la ligne 0
                        if (a->lrc != NULL && FileExists(a->lrc)) {
                            nbLignes = ChargerParoles(a->lrc, paroles, MAX_LIGNES); //on recupère le nombre de lignes du fichier lrc
                        }

                        //on remet à zero le tout
                        angle = 0.0f;
                        modeKaraoke = false;
                        modeFFT = false;
                        ecran = LECTEUR;
                    }
                }
                if (IsKeyPressed(KEY_ESCAPE))
                     ecran = ACCUEIL;
                break;

            //Ecran lecteur: la musique joue
            case LECTEUR:
                if (musiqueOk) {
                    UpdateMusicStream(musique); //etant donné qu'on traite morceaux par morceaux ca nous permet de recuperer le morceau de son d'après

                   //SI clic sur la barre espace on met en pause
                    if (IsKeyPressed(KEY_SPACE)) {
                        if (IsMusicStreamPlaying(musique))
                            PauseMusicStream(musique);
                        else 
                            ResumeMusicStream(musique);
                    }

                    if (IsMusicStreamPlaying(musique)) {
                        angle += 40.0f * GetFrameTime(); //On fait tourner le vinyle en temps réel

                        FFT_Calculer();  //on calcule la force du son en train de passer
                    }
                }
                
           
                if (clic && CheckCollisionPointCircle(souris,(Vector2){ 900, 550 }, 45)) {
                    modeKaraoke = !modeKaraoke; //on inverse le bool afin de le faire passer de true à false et inversement au clic
                }

                if (clic && CheckCollisionPointCircle(souris,(Vector2){ 900, 440 }, 45)) {
                    modeFFT = !modeFFT;
                }

                if (IsKeyPressed(KEY_ESCAPE)) {
                 
                    if (musiqueOk) {
                        DetachAudioStreamProcessor(musique.stream, CallbackAudio); //On débranche le callback afin d'arrêter le remplissage et calcul du flux
                        StopMusicStream(musique);
                        UnloadMusicStream(musique); //on libère la mémoire
                        musiqueOk = false;
                    }
                    ecran = ARTISTE;
                }
                break;
        }

   
        BeginDrawing();

        switch (ecran) {
            case ACCUEIL:
                ClearBackground((Color){ 20, 20, 30, 255 });

                DrawTextEx(font, "Lecteur MP3", (Vector2){ 40.0f, 10.0f }, 40.0f, 2.0f, RAYWHITE);
                DrawTextEx(font, "Choisis un artiste", (Vector2){ 60.0f, 120.0f }, 24.0f, 2.0f, RAYWHITE);

                for (int i = 0; i < NB_ARTISTES; i++) {
                    Rectangle rectangle = artistes[i].rectangle;   //On dessine un rectangle associé a chaque artiste
                    DrawRectangleRec(rectangle, artistes[i].couleur); 

                    float taille = 16.0f;

                    Vector2 m = MeasureTextEx(font, artistes[i].nom, taille, 2);

                    DrawTextEx(font, artistes[i].nom,(Vector2){ rectangle.x + (rectangle.width - m.x) / 2, rectangle.y + 110 },taille, 2, RAYWHITE);
                }
                break;

    
            case ARTISTE: {
                Artiste *ar = &artistes[artisteChoisi]; //pointeur vers l'artiste choisi

                ClearBackground(BLACK);
                DrawTextEx(font, ar->nom, (Vector2){ 40.0f, 20.0f }, 40.0f, 2.0f, RAYWHITE);
                DrawTextEx(font, "Choisis un album", (Vector2){ 60.0f, 120.0f }, 24.0f, 2.0f, RAYWHITE);

                for (int i = 0; i < NB_ALBUMS; i++) {

                    Rectangle rectangle = ar->albums[i].rectangle;
                    DrawTexturePro(ar->albums[i].pochette,
                                (Rectangle){ 0, 0, ar->albums[i].pochette.width, ar->albums[i].pochette.height },
                                rectangle, (Vector2){ 0, 0 }, 0.0f, WHITE);

                   
                    float taille = 16.0f;
                    Vector2 m = MeasureTextEx(font, ar->albums[i].titre, taille, 2); //On mesure la taille du texte pour le centrer

                    
                    DrawTextEx(font, ar->albums[i].titre, (Vector2){ rectangle.x + (rectangle.width - m.x) / 2, rectangle.y + rectangle.height + 15 },
                            taille, 2, RAYWHITE);
                }
                
            } break;

            case LECTEUR: {
                Artiste *ar = &artistes[artisteChoisi];
                Album *a = &ar->albums[albumChoisi];


                ClearBackground(ColorBrightness(ar->couleur, -0.6f));


                if (modeFFT) {
                    float largeur = 1000.0f / NB_BARRES;
                    for (int i = 0; i < NB_BARRES; i++) {
                        float hauteur = FFT_Barre(i) * 300.0f;
                        DrawRectangle((int)(i * largeur), (int)(650 - hauteur),(int)(largeur - 1), (int)hauteur,
                                      ColorBrightness(ar->couleur, 0.4f));
                    }
                }

        
                float positionVinyle;

                if (modeKaraoke) { //si karaoke vinyle sur la gauche
                    positionVinyle = 170;
                } else {
                    positionVinyle = 500;
                }
                
                Rectangle src = { 0, 0, a->vinyle.width, a->vinyle.height };
                DrawTexturePro(a->vinyle, src,(Rectangle){ positionVinyle, 360, 300, 300 },(Vector2){ 150, 150 },angle, WHITE);

        
                if (modeKaraoke) {
                    if (musiqueOk) {
                        afficherParoles(font, musique, paroles, nbLignes);
                    } else {
                        DrawTextEx(font, "(pas de mp3 pour cet album)",
                                (Vector2){ 450, 300 }, 24, 2, RAYWHITE);
                    }
                }

                DrawTextEx(font, a->titre, (Vector2){ 40.0f, 20.0f }, 40.0f, 2.0f, RAYWHITE);
                DrawTextEx(font, ar->nom, (Vector2){ 40.0f, 70.0f }, 22.0f, 2.0f, RAYWHITE);

                Vector2 centreBouton = { 900, 550 }; //Car DrawCircleV attend un Vector2, coordonnées 
                float rayonBouton = 45;

                DrawCircleV(centreBouton, rayonBouton, ar->couleur);
                DrawCircleLines(900, 550, rayonBouton, RAYWHITE);

                DrawTextEx(font, "K", (Vector2){ 889, 530 },35, 2, RAYWHITE);

                DrawCircleV((Vector2){ 900, 440 }, 45, ar->couleur);
                DrawCircleLines(900, 440, 45, RAYWHITE);
                DrawTextEx(font, "F", (Vector2){ 889, 420 }, 35, 2, RAYWHITE);

               
            } break;
        }


        EndDrawing();
    }  

  
    //Liberation de la memoire
    if (musiqueOk) {
        DetachAudioStreamProcessor(musique.stream, CallbackAudio);
        UnloadMusicStream(musique);
    }
    DecharperImages(artistes);
    UnloadFont(font);
    CloseAudioDevice();  
    CloseWindow();      

    return 0;  
}

