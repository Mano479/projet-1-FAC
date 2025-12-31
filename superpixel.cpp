#include <stdexcept>
/** @file
 * Filtre Super Pixel
 **/
#include <cmath>
#include "superpixel.hpp"

double distancePoints(Point p, Point c) {
    // distance = racine de ((a0 - b0)² + (a1 - b1)² + ... + (a4 - b4)²)
    double somme = 0.0;
    for (int i = 0; i < p.size(); ++i) {
        double diff = p[i] - c[i];
        somme += diff * diff;
    }
    return std::sqrt(somme);
}

double distanceAEnsemble(Point p, EnsemblePoints C) {
    double plus_petite_distance = -1;
    for(int i = 0;i < C.size();i++) {
        double distance = distancePoints(p, C[i]);
        if(distance < plus_petite_distance or plus_petite_distance == -1) {
            plus_petite_distance = distance;
        }
    }
    return plus_petite_distance;
}

int plusProcheVoisin(Point p, EnsemblePoints C) {
    int indice = 0;
    double distance = distancePoints(p, C[0]);
    for(int i = 1;i < C.size();i++) {
        double actuelle_distance = distancePoints(p, C[i]);
        if(actuelle_distance < distance) {
            indice = i;
            distance = actuelle_distance;
        }
    }
    return indice;
}

EnsemblePoints sousEnsemble(EnsemblePoints P,EnsemblePoints C,int k) {
    EnsemblePoints ensemble_final;
    for(int i = 0;i < P.size();i++) {
        if(k==plusProcheVoisin(P[i],C)) {
            ensemble_final.push_back(P[i]);
        }
    }
    return ensemble_final;
}

Point barycentre(EnsemblePoints Q) {
    int n = Q.size();
    if (n == 0) return {}; // si Q vide

    int D = Q[0].size();
    Point res(D, 0.0);

    for (const Point& p : Q)
        for (int d = 0; d < D; ++d)
            res[d] += p[d];

    for (int d = 0; d < D; ++d) {
        res[d] /= n; // on divise la somme de chaque coordonée pour avoir la moyenne
    }

    return res;
}


EnsemblePoints KMoyenne(EnsemblePoints P, EnsemblePoints C, int nbAmeliorations) {
    int K = C.size();      // nombre de centres

    for (int i = 0; i < nbAmeliorations; i++) {
        //On répète nbAmeliorations de fois le processus

        vector<EnsemblePoints> classes(K);

        // Phase 1
        for (const Point& p : P) {
            int k = plusProcheVoisin(p, C);
            classes[k].push_back(p);
        }

        // Phase 2
        for (int k = 0; k < K; ++k) {
            // si il n'y a pas de données
            if (classes[k].empty()) continue;

            // Sinon on remplace C[k] par son barycentre
            C[k] = barycentre(classes[k]);
        }
    }

    return C;

}

EnsemblePoints FAST_KMoyenne(EnsemblePoints P,EnsemblePoints C, int nbAmeliorations) {
    vector<int> label;
    label.resize(P.size());
    for(int n=0; n<nbAmeliorations; n++) {
        vector<int> clusterSize;
        clusterSize.resize(C.size(),0);
        for (int p=((int)P.size())-1; p>=0; p--) {
            double di = 0;
            int nn=0;
            for(int d=((int)P[0].size())-1; d>=0; d--)
                di+=(P[p][d]-C[0][d])*(P[p][d]-C[0][d]);
            for(int c=((int)C.size())-1; c>=1; c--) {
                double dt=0;
                for(int d=((int)P[0].size())-1; d>=0; d--)
                    dt+=(P[p][d]-C[c][d])*(P[p][d]-C[c][d]);
                if(dt<di) {
                    di=dt;
                    nn=c;
                }
            }
            label[p]=nn;
            clusterSize[nn]++;
        }
        for (int p=((int)P.size())-1; p>=0; p--)
            for(int d=((int)P[0].size())-1; d>=0; d--)
                C[label[p]][d]+=P[p][d];
        for(int c=((int)C.size())-1; c>=0; c--)
            if(clusterSize[c]!=0)
                for(int d=((int)P[0].size())-1; d>=0; d--)
                    C[c][d] = C[c][d]/(clusterSize[c]+1);
    }
    return C;
}

EnsemblePoints pivotSuperPixel(Image img, double lambda, int mu) {
    EnsemblePoints image_finale;
    for(int a = 0;a < img.size();a += mu) {
        for(int b = 0;b < img[a].size();b += mu) {
            image_finale.push_back({ (double)a, (double)b, lambda * img[a][b].r, lambda * img[a][b].g, lambda * img[a][b].b });
        }
    }
    return image_finale;
}

EnsemblePoints superPixels(Image img,double lambda, int mu, int nbAmeliorations) {
    // On créé l'EnsemblePoints de l'image
    EnsemblePoints points_image;
    for(int a = 0;a < img.size();a ++) {
        for(int b = 0;b < img[a].size();b ++) {
            points_image.push_back({ (double)a, (double)b, lambda * img[a][b].r, lambda * img[a][b].g, lambda * img[a][b].b });
        }
    }

    // On applique pivotSuperPixel
    EnsemblePoints pivot = pivotSuperPixel(img, lambda, mu);

    // On applique K-Moyenne
    EnsemblePoints points_image_k_moy = FAST_KMoyenne(points_image, pivot, nbAmeliorations);

    return points_image_k_moy;
}

Image superPixel(Image img, double lambda, int mu, int nbAmeliorations) {
    // On calcul les super pixels
    EnsemblePoints pivots = superPixels(img, lambda, mu, nbAmeliorations);

    vector<double> actuel_point_couleurs = {0, 0, 0};
    
    for(int i = 0;i < img.size();i++) {
        for(int j = 0;j < img[i].size();j++) {
            Point p = {(double)i, (double)j, lambda * img[i][j].r, lambda * img[i][j].g, lambda * img[i][j].b};
            int indice_pivot_correspondant = plusProcheVoisin(p, pivots);

            double r = pivots[indice_pivot_correspondant][2] / lambda;
            double g = pivots[indice_pivot_correspondant][3] / lambda;
            double b = pivots[indice_pivot_correspondant][4] / lambda;
                
            img[i][j].r = r;
            img[i][j].g = g;
            img[i][j].b = b;
        }
    }

    return img;
}

Image superPixel_contour_bleu(Image img, double lambda, int mu, int nbAmeliorations) {
    // On calcul les super pixels
    EnsemblePoints pivots = superPixels(img, lambda, mu, nbAmeliorations);

    vector<double> actuel_point_couleurs = {0, 0, 0};
    
    for(int i = 0;i < img.size();i++) {
        for(int j = 0;j < img[i].size();j++) {
            Point p = {(double)i, (double)j, lambda * img[i][j].r, lambda * img[i][j].g, lambda * img[i][j].b};
            int indice_pivot_correspondant = plusProcheVoisin(p, pivots);

            double r = pivots[indice_pivot_correspondant][2] / lambda;
            double g = pivots[indice_pivot_correspondant][3] / lambda;
            double b = pivots[indice_pivot_correspondant][4] / lambda;
                
            if(actuel_point_couleurs[0] != r or actuel_point_couleurs[1] != g or actuel_point_couleurs[2] != b) {
                // si c'est un nouveau super pixel on met un séparation
                actuel_point_couleurs = {r, g, b};
                img[i][j].r = 0;
                img[i][j].g = 0;
                img[i][j].b = 255;
            }
            else {
                img[i][j].r = r;
                img[i][j].g = g;
                img[i][j].b = b;
            }
        }
    }

    return img;
}



