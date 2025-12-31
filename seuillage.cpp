#include <stdexcept>
/** @file
 * Filtres de seuillage
 **/

#include <cmath>
#include "image.hpp"
#include "seuillage.hpp"


ImageGris renormalise(ImageGris img) {
    double maximum = 0;
    for(int i = 0;i < img.size();i++) {
        for(int j = 0;j < img[i].size();j++) {
            if(img[i][j] > maximum) maximum = img[i][j];
        }   
    }

    ImageGris image_finale;
    image_finale = ImageGris(img.size());
    for(int i = 0;i < img.size();i++) {
        image_finale[i] = vector<double>(img[i].size());
        for(int j = 0;j < img[i].size();j++) {
            // on renormalise l'image
            image_finale[i][j] = (255 * img[i][j]) / maximum;
        }   
    }
    return image_finale;
}

ImageGris seuillage(ImageGris img, int seuil) {
    ImageGris image_finale;
    image_finale = ImageGris(img.size());
    for(int i = 0; i < img.size();i++) {
        image_finale[i] = vector<double>(img[i].size());
        for(int j = 0; j < img[i].size();j++) {
            if(img[i][j] > seuil) image_finale[i][j] = 0;
            else image_finale[i][j] = 255;
        }
    }
    return image_finale;
}

ImageGris doubleSeuillage(ImageGris imgIntensite, ImageGris imgContour, int seuil) {  
    // Amélioration apportée: on cherche les pixels voisins de ceux sélectionnés 

    ImageGris image_finale;
    image_finale = ImageGris(imgIntensite.size());

    // on initalise une image avec que des valeurs à 255, par la suite on changera seulement en 0 les cases que l'on souhaite 
    for(int i = 0;i < image_finale.size();i++) {
        image_finale[i] = vector<double>(imgIntensite[i].size());
        for(int j = 0;j < imgIntensite[i].size();j++) {
            image_finale[i][j] = 255;
        }
    }


    vector<vector<int>> Pixels;

    // on prend les pixels déjà sélectionné
    for(int i = 0;i < imgContour.size();i++) {
        for(int j = 0;j < imgContour[i].size();j++) {
            if(imgContour[i][j] == 0) {
                // le pixel est déjà séléctionné
                for(int x = -1; x <= 1; x++) {
                    for(int y = -1; y <= 1; y++) {
                        if(x == 0 and y == 0) continue; // on ne prend pas le pixel actuel sinon boucle infini
                        if((i+x >= 0 and i+x < imgIntensite.size()) and (j+y >= 0 and j+y < imgIntensite[0].size())) {
                            if(imgIntensite[x+i][j+y] > seuil) {
                                image_finale[i+x][j+y] = 0;
                            }
                        }
                    }
                }
            }
        }
    }

    return image_finale;
}

ImageGris doubleSeuillage(ImageGris imgIntensite, int seuilFort, int seuilFaible, int nbAmeliorations) {
    ImageGris image_finale = seuillage(imgIntensite, seuilFort);

    for(int i = 0;i < nbAmeliorations;i++) {
        image_finale = doubleSeuillage(imgIntensite, image_finale, seuilFaible);
    }
    return image_finale;
}

