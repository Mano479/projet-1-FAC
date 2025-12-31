#include <stdexcept>
/** @file
 * Lecture et ecriture d'images en niveau de gris au format PGM
 **/

#include <iostream>
#include <fstream>
#include "image.hpp"
#include "pgm.hpp"



ImageGris lirePGM(string source) {
    ifstream pgm;
    pgm.open(source);
    if (not pgm) throw runtime_error("Fichier non trouve: "+source);

    ImageGris image;
    
    string premier_mot;
    double pixel;
    int colonne;
    int ligne;

    pgm >> premier_mot;
    pgm >> colonne;
    pgm >> ligne;
    pgm >> premier_mot; // on enleve le 255 du départ

    image = ImageGris(ligne);
    for (int i =0;i < ligne;i++) {
        image[i] = vector<double>(colonne);
        for (int j = 0;j < colonne;j++) {
            pgm >> pixel;
            image[i][j] = pixel;
        }
    }
    pgm.close();
    return image;
}

void ecrirePGM(ImageGris img, string cible) {
    ofstream pgm;
    pgm.open(cible);

    pgm << "P2" << endl;
    pgm << img[0].size() << " " << img.size() << endl;
    pgm << 255 << endl;

    double maxv = 0;
    for (int i = 0; i < img.size(); i++)
        for (int j = 0; j < img[i].size(); j++)
            if (img[i][j] > maxv) maxv = img[i][j];
    
    for(int i =0;i < img.size();i++) {
        for (int j = 0; j < img[i].size();j++) {
            pgm << (int)(img[i][j]) << "\n";

        }
    }
    pgm.close();
}

bool ImageGrisEgal(ImageGris a, ImageGris b, float precision) {
    if (a.size() != b.size())  {
        cout << "Nombre de lignes différent" << endl;
        return false;
    }
    for (int i=0; i<a[0].size(); i++)
        if (a[0].size() != b[i].size()) {
            cout << "Nombre de colonnes différent" << endl;
            return false;
        }
    for (int i=0; i<a.size(); i++)
        for (int j=0; j<a[0].size(); j++)
            if (abs(a[i][j] - b[i][j]) > precision) {
                cout << "Valeur differentes en position " << i << "," << j
             << ": " << a[i][j] << " au lieu de " << b[i][j] << endl;
                return false;
            }
    return true;
}

ImageGris inversePGM(ImageGris img) {
    ImageGris image_finale;
    image_finale = ImageGris(img.size());
    for(int i = 0;i < img.size();i++) {
        image_finale[i] = vector<double>(img[i].size());
        for(int j = 0;j < img[i].size();j++) {
            // on modifie les pixels de sorte que 255 -> 0; 254 -> 1... (cela ne casse pas l'image de l'utilisateur car elle est passée en copie)
            image_finale[i][j] = 255 - ((int)img[i][j]);
        }
    }
    return image_finale;
}

