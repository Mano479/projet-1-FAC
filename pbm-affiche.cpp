#include <stdexcept>
/** @file
 * Affichage d'une image PBM
 **/

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

/// BEGIN affichePBM

/** Affiche une image binaire PBM à l'écran avec ' ' pour 0 et '@' pour 1
 * @param source le nom d'un fichier PBM
 **/
void affichePBM(string source)  {
    ifstream flux;
    flux.open(source);

    string premier_mot;
    string pixel; 
    int lignes;
    int colonnes;
    bool commentaire = false;
    
    flux >> premier_mot;
    flux >> colonnes;
    flux >> lignes;
    
    for(int i = 0; i < lignes ; i++) {
        for(int j = 0; j < colonnes ; j++) {
            flux >> pixel;
            if(pixel != "0" and pixel != "1") {
                // si c'est un commentaire
                i -= 1;
                commentaire = true;
                break;
            } else {
                // sinon c'est un pixel noir
                if(pixel == "1") cout << "@";
                else cout << " ";
            }
        }
        if(!commentaire) cout << endl;
        else commentaire = false;
    }
    flux.close();
}

/** Echange le noir et le blanc dans une image PBM
 * @param source le nom du fichier PBM à lire
 * @param cible le nom du nouveau fichier PMB créé
 **/
void inversePBM(string source, string cible) {
    ifstream flux_source;
    flux_source.open(source); 

    ofstream flux_cible;
    flux_cible.open(cible); 


    string premier_mot;
    string ligne_en_cours; 
    int lignes;
    int colonnes;

    flux_source >> premier_mot; 
    flux_source >> colonnes; 
    flux_source >> lignes; 

    flux_cible << "P1" << endl;;
    flux_cible << colonnes << " " << lignes << endl;
    
    while(getline(flux_source, ligne_en_cours)) {
        if(ligne_en_cours[0] == '#') {
            // si c'est un commenaitre on saute la ligne
            continue;
        } else {
            // si ce n'est pas un commentaire
            for (int i = 0;i < ligne_en_cours.size();i++) {
                if(ligne_en_cours[i] == '1') flux_cible << 0 << " ";
                else if(ligne_en_cours[i] == '0') flux_cible << 1 << " ";
            }
        }
    }

    flux_source.close();
    flux_cible.close();
    
}


// Fonction principal
int main(){
    cout << "Affichage du smiley " << endl;
    affichePBM("./images/smiley.pbm");
    
    cout << "Fabrication du smiley inversé (vérifiez que le nouveau fichier a été créé dans le dossier pbm/smiley-inverse.pbm" << endl;
    inversePBM("images/smiley.pbm","pbm/smiley-inverse.pbm");
    
    cout << "Affichage du smiley inversé" << endl;
    affichePBM("./pbm/smiley-inverse.pbm");
    
    return 0;
}

