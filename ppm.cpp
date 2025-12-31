#include <stdexcept>
/** @file
 * Lecture et écriture d'images au format PPM
 **/


#include <iostream>
#include <fstream>
#include "image.hpp"
#include "ppm.hpp"

Image lirePPM(string source) {
    ifstream ppm;
    ppm.open(source);
    if (not ppm) throw runtime_error("Fichier non trouve: "+source);

    Image image;
    
    string premier_mot;
    double rgb;
    int colonne;
    int ligne;

    ppm >> premier_mot;
    ppm >> colonne;
    ppm >> ligne;
    ppm >> premier_mot;

    image = Image(ligne);
    for (int i = 0;i < ligne;i++) {
        image[i] = vector<Couleur>(colonne);
        for (int j = 0;j < colonne;j++) {
            Couleur couleur_actuelle;
            
            ppm >> rgb;
            couleur_actuelle.r = rgb;
            
            ppm >> rgb;
            couleur_actuelle.g = rgb;
            
            ppm >> rgb;
            couleur_actuelle.b = rgb;
            
            image[i][j] = couleur_actuelle;
        }
    }
    ppm.close();
    return image;
    
}

void ecrirePPM(Image img, string cible) {
    ofstream ppm;
    ppm.open(cible);

    ppm << "P3" << endl;
    ppm << img[0].size() << " " << img.size() << endl;
    ppm << 255 << endl;
    
    for(int i =0;i < img.size();i++) {
        for (int j = 0; j < img[i].size();j++) {
            ppm << ((int)img[i][j].r) << ' ';
            ppm << ((int)img[i][j].g) << ' ';
            ppm << ((int)img[i][j].b) << ' ';
            ppm << "\n";
        }
        ppm << "\n";
    }
    ppm.close();
}

