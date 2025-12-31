#include <stdexcept>
/** @file
 * Filtres de Sobel
 **/
#include <cmath>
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
void ecrirePGM(ImageGris img, string cible, bool format_jpg) {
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
            if(!format_jpg) pgm << (int)( img[i][j] / maxv * 255 ) << "\n";
            else pgm << (int)(img[i][j]) << "\n";

        }
    }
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

/// BEGIN intensiteH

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
            if(j == 0 or i == 0 or j == (img[i].size() - 1) or i == (img.size() - 1)) image_finale[i][j] = 0; // si on est sur les cotés on ne peut pas appliquer le filtre de sobel
            else image_finale[i][j] = img[i-1][j-1] + 2*img[i][j-1] + img[i+1][j-1] - img[i-1][j+1] - 2*img[i][j+1] - img[i+1][j+1]; // on applique le filtre de sobel pour l'horizontal
        }
    }
    return image_finale;
}


/// BEGIN intensiteV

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
            if(j == 0 or i == 0 or j == (img[i].size() - 1) or i == (img.size() - 1)) image_finale[i][j] = 0; // si on est sur les cotés on ne peut pas appliquer le filtre de sobel
            else image_finale[i][j] = img[i-1][j-1] + 2*img[i-1][j] + img[i-1][j+1] - img[i+1][j-1] - 2*img[i+1][j] - img[i+1][j+1]; // on applique le filtre de sobel pour la verticale
        }
    }
    return image_finale;
}


/// BEGIN intensiteHV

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
            image_finale[i][j] = sqrt(image_intensite_v[i][j] * image_intensite_v[i][j] + image_intensite_h[i][j] * image_intensite_h[i][j]); // on applique le filtre de sobel
        }
    }
    return image_finale;
}

// Fonction de test
void testSobel(bool format_jpg) {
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

    ecrirePGM(intensite(lirePGM("images/Willis.512.pgm" )), "sobel/Willis.512.pgm", format_jpg);
    ecrirePGM(intensite(lirePGM("images/Baboon.512.pgm" )), "sobel/Baboon.512.pgm", format_jpg);
    ecrirePGM(intensite(lirePGM("images/Billes.256.pgm" )), "sobel/Billes.256.pgm", format_jpg);
    ecrirePGM(intensite(lirePGM("images/Embryos.512.pgm")), "sobel/Embryos.512.pgm", format_jpg);
    ecrirePGM(intensite(lirePGM("images/House.256.pgm"  )), "sobel/House.256.pgm", format_jpg);
    if(!format_jpg) cout << "Vérifier que les images obtenues dans 'sobel/' sont semblables à celles fournies dans 'sobel/correction/'" << endl;

}


// Fonction principale
int main(int argc, char** argv) {
    bool format_jpg = false;

    // si -jpg est passé en argument on peut faire le filtre avec une forte intensitée
    if (argc > 1) {
        string arg1 = argv[1];
        if (arg1 == "-jpg") {
            format_jpg = true;
        }
    }
    
    testSobel(format_jpg);
    return 0 ;
}

