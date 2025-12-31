#include <stdexcept>
/** @file
 * Filtres de seuillage
 **/

#include <cmath>
#include <iostream>
#include <vector>
#include <iostream>
#include <fstream>
using namespace std;

/** Structure de donnee pour representer une image en teintes de gris **/
typedef vector<vector<double> > ImageGris;


/** Infrastructure minimale de test **/
#define CHECK(test) if (!(test)) cerr << "Test failed in file " << __FILE__ << " line " << __LINE__ << ": " #test << endl


/** Une image 4x4 en teintes de gris pour faire des tests **/
ImageGris imgGrisTest = {
    {0, 255, 54.213, 236.589},
    {18.411, 182.376, 200.787, 120},
    {139.583, 172.841, 94.0878, 88.4974},
    {158.278, 172.841, 89.0236, 80.0384}
};

/** Une image 4x4 en teintes de gris pour les tests de renormalisation **/
ImageGris imgGrisRenorm = {
    {0, 50, 0, 50},
    {0, 50, 0, 50},
    {0, 50, 0, 50},
    {0, 50, 0, 50},
};

/** filtre de Sobel horizontal
 * @param img une image en teintes de gris
 * @return une image en teintes de gris de l'intensite horizontale de img
 **/
ImageGris intensiteH(ImageGris img) {
    ImageGris image_finale;
    image_finale = ImageGris(img.size());
    for(int i = 0;i < img.size();i++) {
        image_finale[i] = vector<double>(img[i].size());
        for(int j = 0; j < img[i].size();j++) {
            if(j == 0 or i == 0 or j == (img[i].size() - 1) or i == (img.size() - 1)) image_finale[i][j] = 0;
            else image_finale[i][j] = img[i-1][j-1] + 2*img[i][j-1] + img[i+1][j-1] - img[i-1][j+1] - 2*img[i][j+1] - img[i+1][j+1];
        }
    }
    return image_finale;
}


/** filtre de Sobel vertical
 * @param img une image en teintes de gris
 * @return une image en teintes de gris de l'intensite verticale de img
 **/
ImageGris intensiteV(ImageGris img) {
    ImageGris image_finale;
    image_finale = ImageGris(img.size());
    for(int i = 0;i < img.size();i++) {
        image_finale[i] = vector<double>(img[i].size());
        for(int j = 0; j < img[i].size();j++) {
            if(j == 0 or i == 0 or j == (img[i].size() - 1) or i == (img.size() - 1)) image_finale[i][j] = 0;
            else image_finale[i][j] = img[i-1][j-1] + 2*img[i-1][j] + img[i-1][j+1] - img[i+1][j-1] - 2*img[i+1][j] - img[i+1][j+1];
        }
    }
    return image_finale;
}
/** filtre de Sobel
 * @param img une image en teintes de gris
 * @return une image en teintes de gris de l'intensite de img
 **/
ImageGris intensite(ImageGris img) {
    ImageGris image_finale;
    image_finale = ImageGris(img.size());
    ImageGris image_intensite_v = intensiteV(img);
    ImageGris image_intensite_h = intensiteH(img);
    
    for(int i = 0;i < img.size();i++) {
        image_finale[i] = vector<double>(img[i].size());
        for(int j = 0; j < img[i].size();j++) {
            image_finale[i][j] = sqrt(image_intensite_v[i][j] * image_intensite_v[i][j] + image_intensite_h[i][j] * image_intensite_h[i][j]);
        }
    }
    return image_finale;
}


/** Construire une image en teintes de gris depuis un fichier PGM
 * @param source le nom d'un fichier PGM
 * @return une image en teintes de gris
 **/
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
    pgm >> premier_mot;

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



/** Ecrit une image en teintes de gris dans un fichier PGM
 * @param img une image en teintes de gris
 * @param cible le nom d'un fichier PGM
 **/
void ecrirePGM(ImageGris img, string cible) {
    ofstream pgm;
    pgm.open(cible);

    pgm << "P2" << endl;
    pgm << img[0].size() << " " << img.size() << endl;
    pgm << 255 << endl;
    
    for(int i =0;i < img.size();i++) {
        for (int j = 0; j < img[i].size();j++) {
            pgm << ((int)img[i][j]) << "\n";
        }
    }
    pgm << endl;
    pgm.close();
}

/** Teste si deux images en teintes de gris sont égales modulo imprécision numérique
 * En cas de différence un message est affiché
 * @param a une image en teintes de gris
 * @param b une image en teintes de gris
 * @param precision un flottant positif: la précision souhaitée; typiquement 0.001
 * @return vrai si les images sont égales et faux sinon
 **/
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


/// BEGIN renormalise

/** Renormalize une image en teinte de gris, les ramenant dans l'intervalle [0,255]
 * @param img un image en teintes de gris
 * @return une image en teintes de gris
 **/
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
            image_finale[i][j] = (255 * img[i][j]) / maximum;
        }   
    }
    return image_finale;
}

/// BEGIN seuillage

/** Filtre de seuillage
 * @param img
 * @param seuil un entier dans l'intervalle [0,255]
 * @return image en noir et blanc obtenue en remplacant la teinte de
 *  chaque pixel par
 *  - du blanc si teinte < seuil
 *  - du noir  si teinte > seuil
 **/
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



/// BEGIN doubleSeuillage

/** Fonction permettant à l'utilisateur de lisser l'image quand il le souhaite
 * @param imgIntensite une image en teinte de gris
 * @return l'image en teinte de gris lissée
**/
ImageGris lisser(ImageGris imgIntensite) {
    ImageGris imgIntensite_lisse;
    imgIntensite_lisse = ImageGris(imgIntensite.size());
    for(int i = 0;i < imgIntensite.size();i++) {
        imgIntensite_lisse[i] = vector<double>(imgIntensite[i].size());
        for(int j = 0;j < imgIntensite[i].size();j++) {
            if(i - 1 >= 0 and i + 1 < imgIntensite.size() and j - 1 >= 0 and j + 1 < imgIntensite[i].size()) {
                // il existe 8 blocs autour du pixel (i,j)
                imgIntensite_lisse[i][j] = (imgIntensite[i][j+1] + imgIntensite[i][j-1] + imgIntensite[i-1][j-1] + imgIntensite[i-1][j] + imgIntensite[i-1][j+1] + imgIntensite[i+1][j-1] + imgIntensite[i+1][j] + imgIntensite[i+1][j+1]) / 8;
            } else imgIntensite_lisse[i][j] = imgIntensite[i][j];
        }
    }
    return imgIntensite_lisse;
}


/** Fonction pour savoir si un pixel appartient à un ensemble de Pixels
 * @param pixel un pixel [x, y]
 * @param Pixels un ensemble de pixels
 * @return true si le pixel appartient à Pixels false sinon
**/
bool appartient(vector<int> pixel, vector<vector<int>> Pixels) {
    for(const auto p : Pixels) {
        if(p[0] == pixel[0] and p[1] == pixel[1]) return true;
    }
    return false;
}


/** Filtre de double seuillage
 * @param imgIntensite image d'intensite
 * @param imgContour image codant un ensemble de pixels selectionnes
 * @param seuil un entier de l'intervalle [0,255]
 * @return une copie d'imgIntensite modifiee de sorte que:
 *  -si teinte > seuil et voisin d'un pixel de imgContour, alors pixel noir
 *  -sinon pixel blanc
 **/
ImageGris doubleSeuillage(ImageGris imgIntensite, ImageGris imgContour, int seuil) {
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
                        if(x == 0 and y == 0) continue; // on ne prend pas le pixel sinon boucle infini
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

/// BEGIN doubleSeuillageIteratif

/** Filtre de double seuillage iteratif
 * @param imgIntensite image d'intensité
 * @param seuilFort un entier de l'intervalle [0,255]
 * @param seuilFaible un entier de l'intervalle [0,255]
 * @param nbAmeliorations un entier non negatif: le nombre d'itérations
 * @return le double seuillage de img
 **/
ImageGris doubleSeuillage(ImageGris imgIntensite, int seuilFort, int seuilFaible, int nbAmeliorations) {
    ImageGris imgIntensite_lisse = imgIntensite;
    
    ImageGris image_finale = seuillage(imgIntensite_lisse, seuilFort);


    // on applique nbAmeliorations fois la fonction double seuillage avec le seuil faible
    for(int i = 0;i < nbAmeliorations;i++) {
        image_finale = doubleSeuillage(imgIntensite_lisse, image_finale, seuilFaible); 
    }
    
    return image_finale;
}

// Fonction void permettant de tester la fonction seuillage
void seuillageTest() {
    CHECK( ImageGrisEgal(seuillage( imgGrisTest, 80),
              ImageGris( {
                  {255, 0, 255, 0},
                  {255, 0, 0, 0},
                  {0, 0, 0, 0},
                  {0, 0, 0, 0}
              }),
              0.001) );
    CHECK( ImageGrisEgal(seuillage( intensite(imgGrisTest), 80),
              ImageGris( {
                  {255, 255, 255, 255},
                  {255, 0, 0, 255},
                  {255, 255, 0, 255},
                  {255, 255, 255, 255}
              }),
              0.001) );
        
    CHECK( ImageGrisEgal(doubleSeuillage(intensite(imgGrisTest), 400, 80, 4 ),
                          ImageGris( {
                              {255, 255, 255, 255},
                              {255, 0, 0, 255},
                              {255, 255, 0, 255},
                              {255, 255, 255, 255}
                          }),
                          0.001) );

    ecrirePGM(seuillage(intensite(lirePGM("images/Willis.512.pgm"  )), 110), "seuillage/Willis.512.pgm");
    ecrirePGM(seuillage(intensite(lirePGM("images/House.256.pgm"  )), 100), "seuillage/House.256.pgm");
}

// Fonction testant le double seuillage
void doubleSeuillageTest(){
    ecrirePGM(doubleSeuillage(lirePGM("images/Willis.512.pgm"), seuillage(intensite(lirePGM("images/Willis.512.pgm")), 120), 100), "seuillage_double/Willis.512.pgm");
    ecrirePGM(doubleSeuillage(lirePGM("images/House.256.pgm"), seuillage(intensite(lirePGM("images/House.256.pgm")), 100), 120), "seuillage_double/House.256.pgm");
}

// Fonction testant le double seuillage itératif
void doubleSeuillageIteratifTest() {
    ecrirePGM(doubleSeuillage(intensite(lirePGM("images/Willis.512.pgm")), 500, 80, 200), "seuillage_double/iteratif_Willis.512.pgm");
    ecrirePGM(doubleSeuillage(intensite(lirePGM("images/Embryos.512.pgm")), 500, 80, 200), "seuillage_double/iteratif_Embryos.512.pgm");
    ecrirePGM(doubleSeuillage(intensite(lirePGM("images/House.256.pgm")), 250, 80, 200), "seuillage_double/iteratif_House.256.pgm");
}

// Fonction testant le lissage
void lissageTest() {
    ecrirePGM(doubleSeuillage(lisser(intensite(lirePGM("images/Willis.512.pgm"))), 300, 90, 200), "lissage/Willis.512.pgm");
    ecrirePGM(doubleSeuillage(lisser(intensite(lirePGM("images/House.256.pgm"))), 250, 80, 200), "lissage/House.256.pgm");
}

// Fonction void pour tester la fonction renormalise
void renormaliseTest() {
    CHECK( ImageGrisEgal(renormalise( imgGrisRenorm),
              ImageGris( {
                  {0, 255, 0, 255},
                  {0, 255, 0, 255},
                  {0, 255, 0, 255},
                  {0, 255, 0, 255},
              }),
              0.001) );

}

// Fonction principale
int main(){
    cout << "Rien ne doit s'afficher ci-dessous" << endl;
    renormaliseTest();
    seuillageTest();
    doubleSeuillageTest();
    doubleSeuillageIteratifTest();
    lissageTest();
    return 0;
}

