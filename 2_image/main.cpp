#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <dirent.h>
#include <sys/stat.h>

class PGMImage {
private:
    int width, height, maxVal;
    std::vector<std::vector<int>> pixels;

public:
    bool read(const std::string& filename) {
        std::ifstream file(filename, std::ios::binary);

        std::string magic;
        file >> magic;

        file >> width >> height >> maxVal;

        pixels.resize(height, std::vector<int>(width));

        if (magic == "P2") {
            for (int i = 0; i < height; ++i) {
                for (int j = 0; j < width; ++j) {
                    file >> pixels[i][j];
                }
            }
        }

        file.close();
        return true;
    }

    bool write(const std::string& filename) {
        std::ofstream file(filename, std::ios::binary);

        file << "P2\n" << width << " " << height << "\n" << maxVal << "\n";

        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                file << pixels[i][j];
                if (j < width - 1) file << " ";
            }
            file << "\n";
        }

        file.close();
        return true;
    }

    void addNoise(double noiseLevel) {
        if (width == 0 || height == 0) return;
        
        std::random_device rd;
        std::mt19937 gen(rd());
        
        int totalPixels = width * height;
        int noisePixels = static_cast<int>(totalPixels * noiseLevel);
        
        std::uniform_int_distribution<> xDist(0, width - 1);
        std::uniform_int_distribution<> yDist(0, height - 1);
        std::uniform_int_distribution<> colorDist(0, 1);
        
        for (int i = 0; i < noisePixels; ++i) {
            int x = xDist(gen);
            int y = yDist(gen);
            
            if (colorDist(gen) == 0) {
                pixels[y][x] = 0;
            } else {
                pixels[y][x] = maxVal;
            }
        }
    }
};

int main() {
    const std::string inputDir = "img_org";
    const std::string outputDir = "img_shum";
    
    std::vector<double> noiseLevels = {0.05, 0.1, 0.2};

    int processedCount = 0;

    DIR* dir = opendir(inputDir.c_str());

    dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string filename = entry->d_name;
        
        if (filename != "." && filename != ".." && filename.length() > 4 && filename.substr(filename.length() - 4) == ".pgm") {
            std::string stem = filename.substr(0, filename.length() - 4);
            std::string fullInputPath = inputDir + "/" + filename;

            PGMImage image;
            
            if (image.read(fullInputPath)) {
                for (size_t i = 0; i < noiseLevels.size(); ++i) {
                    PGMImage noisyImage = image;
                    noisyImage.addNoise(noiseLevels[i]);
                    
                    std::string outputFilename = outputDir + "/" + stem + "_" + std::to_string(static_cast<int>(noiseLevels[i] * 100)) + ".pgm";
                    
                    noisyImage.write(outputFilename);
                }
                
                processedCount++;
            }
        }
    }
    closedir(dir);

    return 0;
}