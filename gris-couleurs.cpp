#include <stdexcept>
/** @file
 * Filtres de conversion couleur <-> teintes de gris
 **/
#include "gris-couleurs.hpp"

ImageGris CouleurAuGris( Image img ) {
    ImageGris image_finale;
    image_finale = ImageGris(img.size());
    for(int i = 0; i < img.size();i++) {
        image_finale[i] = vector<double>(img[i].size());
        for(int j = 0; j < img[i].size();j++) {
            double couleur = 0.2126 * img[i][j].r + 0.7152 * img[i][j].g + 0.0722 * img[i][j].b; // On applique la couleur
            image_finale[i][j] = couleur;
        }
    }
    return image_finale;
}

Image GrisACouleur( ImageGris img ) {
    Image image_finale;
    image_finale = Image(img.size());

    for(int i = 0;i < img.size();i++) {
        image_finale[i] = vector<Couleur>(img[i].size());
        for(int j = 0;j < img[i].size();j++) {
            double couleur = img[i][j];
            image_finale[i][j] = Couleur{couleur, couleur, couleur};
        }
    }
    return image_finale;
}

