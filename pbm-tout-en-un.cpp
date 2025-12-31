#include <stdexcept>
/** @file
 * Lecture et ecriture d'images binaires au format PBM
 **/
#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

/// BEGIN ImageNB
/** Structure de données pour représenter une image binaire **/
typedef vector<vector<int> > ImageNB;
/// END ImageNB

/// BEGIN lirePBM

/** Construire une image binaire depuis un fichier PBM
 * @param source le nom d'un fichier PBM
 * @return une image binaire (0/1)
 **/
ImageNB lirePBM(string source) {
    ifstream PBM;
    PBM.open(source); 
    if (not PBM) throw runtime_error("Fichier non trouve: "+source);
    
    ImageNB image;
    string premier_mot;
    int colonne;
    int ligne;
    string binaire; 
    
    PBM >> premier_mot;
    PBM >> colonne;
    PBM >> ligne;

    image = ImageNB(ligne);

    for(int i = 0; i < ligne ; i++) {
        image[i] = vector<int>(colonne);
        for(int j = 0; j < colonne ; j++) {
            PBM >> binaire;
            if(binaire != "0" and binaire != "1") {
                i -= 1; // on évite de sauter une ligne 
                break; // si c'est un commentaire on passe directement à la ligne suivante
            } else {
                // on change les 0 en 1 et les 1 en 0
                if(binaire == "0") image[i][j] = 0;
                else image[i][j] = 1;
            }; 
        }
    }
    PBM.close();
    return image;
}

/// BEGIN ecrirePBM

/** Ecrit une image binaire dans un fichier PBM
 * @param img une image binaire (0/1)
 * @param cible le nom d'un fichier PBM
 **/
void ecrirePBM(ImageNB img, string cible) {
    ofstream flux;
    flux.open(cible);

    
    flux << "P1" << endl;
    flux << img[0].size() << " ";
    flux << img.size() << endl;

    for(int i = 0;i < img.size();i++) {
        for (int j = 0;j < img[i].size();j++) {
            // on écrit dans le fichier le nombre binaire actuel
            flux << img[i][j] << " ";
        }
    }
    flux.close();
}


/// BEGIN affichePBM

/** Affiche une image binaire PBM à l'écran avec ' ' pour 0 et '@' pour 1
 * @param img une image binaire (0/1)
 **/
void affichePBM(ImageNB img) {
    for(int i = 0;i < img.size();i++) {
        for (int j = 0;j < img[i].size();j++) {
            // on affiche un espace si le nombre binaire est 0 sinon on affiche un @
            if(img[i][j] == 0) cout << ' ';
            else if(img[i][j] == 1) cout << "@";
        }
        cout << endl;
    }
}

/// BEGIN inversePBM

/** Echange le noir et le blanc dans une image PBM
 * @param img une image binaire (0/1)
 * @return l'image où le blanc et le noir ont été inversés
 **/
ImageNB inversePBM(ImageNB img) {
    for(int i = 0;i < img.size();i++) {
        for (int j = 0;j < img[i].size();j++) {
            // on modifie les 0 en 1 et les 1 en 0 (cela ne casse pas l'image de l'utilisateur car elle est passée en copie)
            if(img[i][j] == 0) img[i][j] = 1;
            else if(img[i][j] == 1) img[i][j] = 0;
        }
    }
    return img;
}

// Fonction permettant de tester les fonctions ecrirePBM et lirePBM
void testLirePBM(){
    cout << "Vérifier que les images obtenues dans 'pbm/' sont semblables à celles fournies dans 'pbm/correction/'" << endl;
    
    ecrirePBM(lirePBM("images/smiley.pbm"),  "pbm/smiley.pbm");
    ecrirePBM(lirePBM("images/cercle.pbm"),  "pbm/cercle.pbm");
    ecrirePBM(lirePBM("images/code.pbm"), "pbm/code.pbm");
    ecrirePBM(lirePBM("images/damier.pbm"), "pbm/damier.pbm");
}

// Fonction main principale
int main(){
    testLirePBM();

    cout << "Image du smiley:" << endl;
    affichePBM(lirePBM("images/smiley.pbm"));
    cout << "Image du smiley inversé:" << endl;
    affichePBM(inversePBM(lirePBM("images/smiley.pbm")));
    
    return 0;
}


