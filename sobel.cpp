#include <stdexcept>
/** @file
 * Filtres de Sobel
 **/
#include <cmath>
#include "sobel.hpp"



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

