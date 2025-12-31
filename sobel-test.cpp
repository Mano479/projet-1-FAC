#include <stdexcept>
/** @file
 * Filtres de conversion couleur <-> teintes de gris
 **/

#include <iostream>
using namespace std;
#include "pgm.hpp"
#include "sobel.hpp"
#include "image-test.hpp"


ImageGris renormalise_fct(ImageGris img) {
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
            image_finale[i][j] = (255 * img[i][j]) / maximum;
        }   
    }
    return image_finale;
}

// Fonction permettant de tester le filtre de sobel
void sobelTest() {
    CHECK( ImageGrisEgal(intensiteH(imgGrisTest),
              ImageGris( {
                  {0, 0, 0, 0},
                  {0, -373.47, 227.507, 0},
                  {0, -22.1312, 323.866, 0},
                  {0, 0, 0, 0}
              }),
              0.001) );
    CHECK( ImageGrisEgal(intensiteV(imgGrisTest),
              ImageGris( {
                  {0, 0, 0, 0},
                  {0, -15.1398, 150.501, 0},
                  {0, -9.0336, 273.023, 0},
                  {0, 0, 0, 0}
              }),
              0.001) );
    CHECK( ImageGrisEgal(intensite(imgGrisTest),
              ImageGris( {
                  {0, 0, 0, 0},
                  {0, 373.777, 272.782, 0},
                  {0, 23.9039, 423.593, 0},
                  {0, 0, 0, 0}
              }),
              0.001) );

    ecrirePGM(renormalise_fct(intensite(lirePGM("images/Willis.512.pgm" ))), "sobel/Willis.512.pgm");
    ecrirePGM(renormalise_fct(intensite(lirePGM("images/Baboon.512.pgm" ))), "sobel/Baboon.512.pgm");
    ecrirePGM(renormalise_fct(intensite(lirePGM("images/Billes.256.pgm" ))), "sobel/Billes.256.pgm");
    ecrirePGM(renormalise_fct(intensite(lirePGM("images/Embryos.512.pgm"))), "sobel/Embryos.512.pgm");
    ecrirePGM(renormalise_fct(intensite(lirePGM("images/House.256.pgm"  ))), "sobel/House.256.pgm");
    cout << "Vérifier que les images obtenues dans 'sobel/' sont semblables à celles fournies dans 'sobel/correction/'" << endl;
}

// Fonction principale
int main(){
    sobelTest();
    return 0 ;
}

