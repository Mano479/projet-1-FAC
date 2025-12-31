#include <stdexcept>
/** @file
 * Lecture et ecriture d'images en niveau de gris au format PGM
 **/
#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

/// BEGIN ImageGris

/** Structure de donnees pour representer une image en teintes de gris **/
typedef vector<vector<double> > ImageGris;
/// END ImageGris

/// BEGIN lirePGM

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
        // on intialise un tableau de réels de la même taille que le nombre de colonnes de l'image source
        image[i] = vector<double>(colonne);
        for (int j = 0;j < colonne;j++) {
            // on met le pixel récupéré dans l'image en teinte de gris à la bonne case
            pgm >> pixel;
            image[i][j] = pixel;
        }
    }
    
    pgm.close(); // on ferme le fichier
    return image;
}

/// BEGIN ecrirePGM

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
            // on met le pixel dans le fichier cible
            pgm << ((int)img[i][j]) << "\n";
        }
    }
    pgm << endl;
    
    pgm.close();
}

/** Construit une image cliché d'une image en niveau de gris
 * @param img une image en niveau de gris
 * @return l'image cliché qui inverse les niveaux de gris
 **/
ImageGris inversePGM(ImageGris img) {
    for(int i = 0;i < img.size();i++) {
        for(int j = 0;j < img[i].size();j++) {
            // on modifie les pixels de sorte que 255 -> 0; 254 -> 1... (cela ne casse pas l'image de l'utilisateur car elle est passée en copie)
            img[i][j] = 255 - ((int)img[i][j]);
        }
    }
    return img;
}

// Fonction permettant de tester les fonctions ecrirePGM et lirePGM
void lirePGMTest(){
    ecrirePGM(lirePGM("images/brain.pgm"),  "pgm/brain.pgm");
    ecrirePGM(lirePGM("images/illusion.pgm"),  "pgm/illusion.pgm");
}

// Fonction permettant de tester la fonction inversePGM
void inversePGMTest() {
    ImageGris imageOriginale;
    
    imageOriginale = lirePGM("images/brain.pgm");
    ecrirePGM(inversePGM(imageOriginale),  "pgm/brain-inverse.pgm");
    imageOriginale = lirePGM("images/illusion.pgm");
    ecrirePGM(inversePGM(imageOriginale),  "pgm/illusion-inverse.pgm");
}

// Fonction principale
int main() {
    lirePGMTest();
    inversePGMTest();
    cout << "Vérifier que les images obtenues dans 'pgm/' sont semblables à celles fournies dans 'pgm/correction/'" << endl;
    return 0;
}

