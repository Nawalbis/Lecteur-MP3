#include "artistes.h"

#define ALBUM_VIDE(nom) { nom, NULL, NULL, NULL, NULL, NULL } //si jamais on a pas d'info : NULL 



void InitArtistes(Artiste artistes[]) //On remplit les informations de chaque artiste et albums
{
    artistes[0] = (Artiste){
        .nom = "Oklou",
        .couleur = (Color){ 180, 40, 50, 255 },
        .albums = {
            { "Choke Enough", "mp3/Oklou - thank you for recording.mp3", "paroles/oklou_CE.lrc",
              "img/chock_enough_cover.png", "img/choke_enough_top.png" },
            {"Galore", "mp3/Oklou - god's chariots.mp3", "paroles/oklou_Galore.lrc", "img/galore_cover.png", 
            "img/galore_top.png" },
            {"AVRIL", "mp3/Beamin' Love.mp3", "paroles/oklou_avril.lrc", "img/avril_cover.png", "img/avril_top.png" }
        }
    };


    artistes[1] = (Artiste){
        .nom = "Tame Impala",
        .couleur = (Color){ 140, 100, 50, 255 },
        .albums = { 
            {"The Slow Rush", "mp3/Tame Impala - Posthumous Forgiveness (Official Audio).mp3", "paroles/TI_PF.lrc", "img/theslowrush_cover.png", "img/theslowrush_top.png" },
            {"Innerspeaker", "mp3/Tame Impala - Solitude Is Bliss (Official Video).mp3", "paroles/TI_Innerspeaker.lrc", "img/innerspeaker_cover.png", "img/innerspeaker_top.png" },
            {"Currents", "mp3/Tame Impala - New Person, Same Old Mistakes (Audio).mp3", "paroles/TI_Currents.lrc", "img/currents_cover.png", "img/currents_top.png" }
         }
    };

    artistes[2] = (Artiste){
        .nom = "Janelle Monae",
        .couleur = (Color){ 60, 90, 140, 255 },
        .albums = {
            { "The Archandroid", "mp3/Say You'll Go.mp3", "paroles/JM_Archandroid.lrc", "img/theArchandroid.png","img/theArchandroid_top.png" },
             { "The Age Of Pleasure", "mp3/Janelle MonÃ¡e - A Dry Red [Official Audio].mp3", "paroles/JM_TAOP.lrc", "img/TAOP_cover.png", "img/theAgeOfPleasure_top.png" },
             {"Dirty Computer", "mp3/Janelle MonÃ¡e - Crazy, Classic, Life.mp3" ,"paroles/JM_DC.lrc", "img/DirtyComputer_cover.png", "img/Dirty_computer_top.png" }
            
        }
    };

    artistes[3] = (Artiste){
        .nom = "Daft Punk",
        .couleur = (Color){ 90, 120, 80, 255 },
        .albums = { 
            {"RAM", "mp3/Daft Punk - Lose Yourself to Dance (Official Version).mp3", "paroles/DP_ram.lrc", "img/ram_cover.png",
             "img/ram_top.png" },
            {"Homework", "mp3/Daft Punk - Da Funk (Official Music Video Remastered).mp3", NULL, "img/homework_cover.png",
             "img/homework_top.png" },
            {"Discovery", "mp3/Daft Punk - Harder, Better, Faster, Stronger (Official Video).mp3", "paroles/DP_discovery.lrc",
            "img/discovery_cover.png", "img/discovery_top.png" }
        }
    };


    artistes[4] = (Artiste){
        .nom = "Radiohead",
        .couleur = (Color){ 140, 100, 50, 255 },
        .albums = { 
            {"In Rainbows", "mp3/Radiohead - Jigsaw Falling Into Place.mp3", "paroles/Radiohead_Jigsaw.lrc", "img/inrainbows_cover.png", "img/inrainbows_top.png" },
            {"Ok Computer", "mp3/Exit Music (For A Film).mp3", "paroles/Radiohead_exit.lrc", "img/okcomputer_cover.png", "img/ok_computer_top.png" },
            {"Pablo Honey", "mp3/Thinking About You.mp3", "paroles/Radiohead_Thinking.lrc", "img/pablohoney_cover.png", "img/pablo_honeytop.png"}
        }
    };

    //Pour chaque artiste on créé un rectangle 
    for (int i = 0; i < NB_ARTISTES; i++) {
        artistes[i].rectangle = (Rectangle){ 60 + i * 180, 200, 160, 250 }; //on decale chaque rectangle de 180px
        for (int j = 0; j < NB_ALBUMS; j++) {
            artistes[i].albums[j].rectangle = (Rectangle){ 75 + j * 300, 200, 250, 250 }; //Double boucle pour gérer artiste et ses albums
        }
    }
}


void ChargerImages(Artiste artistes[])
{
    for (int i = 0; i < NB_ARTISTES; i++) {
        for (int j = 0; j < NB_ALBUMS; j++) {
            Album *a = &artistes[i].albums[j];
            a->pochette = LoadTexture(a->cheminPochette);
            a->vinyle   = LoadTexture(a->cheminVinyle);
        }
    }
}

//Liberation des textures
void DecharperImages(Artiste artistes[])
{
    for (int i = 0; i < NB_ARTISTES; i++) {
        for (int j = 0; j < NB_ALBUMS; j++) {
            UnloadTexture(artistes[i].albums[j].pochette);
            UnloadTexture(artistes[i].albums[j].vinyle);
        }
    }
}