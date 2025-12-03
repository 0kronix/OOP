#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <dirent.h>
#include <sys/stat.h>
#include <sstream>

class PGMImage {
private:
    int width, height, maxVal;
    std::vector<std::vector<int>> pixels;

public:
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getMaxVal() const { return maxVal; }
    PGMImage() : width(0), height(0), maxVal(0) {}
    
    PGMImage(const PGMImage& other) 
        : width(other.width), height(other.height), maxVal(other.maxVal), 
          pixels(other.pixels) {
    }
    
    PGMImage& operator=(const PGMImage& other) {
        if (this != &other) {
            width = other.width;
            height = other.height;
            maxVal = other.maxVal;
            pixels = other.pixels;
        }
        return *this;
    }

    bool read(const std::string& filename) {
        std::ifstream file(filename);

        std::string magic;
        file >> magic;

        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            
            if (line[0] == '#') continue;
            
            std::stringstream ss(line);
            if (ss >> width >> height) {
                break;
            }
        }

        file >> maxVal;

        pixels.resize(height, std::vector<int>(width));

        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                file >> pixels[i][j]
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

    void removeNoise() {
        if (width == 0 || height == 0) return;

        std::vector<std::vector<int>> original = pixels;

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                if (original[y][x] == 0 || original[y][x] == maxVal) {
                    int sum = 0;
                    int count = 0;

                    if (x > 0 && original[y][x-1] != 0 && original[y][x-1] != maxVal) {
                        sum += original[y][x-1];
                        count++;
                    }

                    if (x < width - 1 && original[y][x+1] != 0 && original[y][x+1] != maxVal) {
                        sum += original[y][x+1];
                        count++;
                    }

                    if (y > 0 && original[y-1][x] != 0 && original[y-1][x] != maxVal) {
                        sum += original[y-1][x];
                        count++;
                    }

                    if (y < height - 1 && original[y+1][x] != 0 && original[y+1][x] != maxVal) {
                        sum += original[y+1][x];
                        count++;
                    }

                    if (count > 0) {
                        pixels[y][x] = sum / count;
                    }
                    else {
                        sum = 0;
                        count = 0;

                        if (x > 0 && y > 0 && original[y-1][x-1] != 0 && original[y-1][x-1] != maxVal) {
                            sum += original[y-1][x-1];
                            count++;
                        }

                        if (x < width - 1 && y > 0 && original[y-1][x+1] != 0 && original[y-1][x+1] != maxVal) {
                            sum += original[y-1][x+1];
                            count++;
                        }

                        if (x > 0 && y < height - 1 && original[y+1][x-1] != 0 && original[y+1][x-1] != maxVal) {
                            sum += original[y+1][x-1];
                            count++;
                        }

                        if (x < width - 1 && y < height - 1 && original[y+1][x+1] != 0 && original[y+1][x+1] != maxVal) {
                            sum += original[y+1][x+1];
                            count++;
                        }

                        if (count > 0) {
                            pixels[y][x] = sum / count;
                        }
                    }
                }
            }
        }
    }

    double compareWithOriginal(const PGMImage& original) const {
        int totalPixels = width * height;
        int incorrectPixels = 0;

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                if (std::abs(pixels[y][x] - original.pixels[y][x]) > 1) {
                    incorrectPixels++;
                }
            }
        }

        return (static_cast<double>(incorrectPixels) / totalPixels) * 100.0;
    }
};

int main() {
    const std::string inputDir = "img_org";
    const std::string outputDir = "img_shum";
    const std::string fixDir = "img_fix";
    const std::string resultsFile = "results.csv";
    
    std::vector<double> noiseLevels = {0.02, 0.05, 0.1};

    std::ofstream csvFile(resultsFile);
    csvFile << "Image;Noise percent;Inaccuracy percent\n";

    int processedCount = 0;

    DIR* dir = opendir(inputDir.c_str());

    dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string filename = entry->d_name;
        
        if (filename != "." && filename != ".." && filename.length() > 4 && filename.substr(filename.length() - 4) == ".pgm") {
            std::string stem = filename.substr(0, filename.length() - 4);
            std::string fullInputPath = inputDir + "/" + filename;

            PGMImage originalImage;
            
            if (originalImage.read(fullInputPath)) {
                for (size_t i = 0; i < noiseLevels.size(); ++i) {
                    PGMImage noisyImage(originalImage);
                    noisyImage.addNoise(noiseLevels[i]);
                    
                    std::string noisyFilename = outputDir + "/" + stem + "_" + std::to_string(static_cast<int>(noiseLevels[i] * 100)) + ".pgm";
                    noisyImage.write(noisyFilename);
                    
                    PGMImage denoisedImage = noisyImage;
                    denoisedImage.removeNoise();
                    
                    std::string denoisedFilename = fixDir + "/" + stem + "_" + std::to_string(static_cast<int>(noiseLevels[i] * 100)) + "_fix.pgm";
                    denoisedImage.write(denoisedFilename);

                    double inaccuracyPercent = denoisedImage.compareWithOriginal(originalImage);
                    
                    csvFile << filename << ";" 
                        << static_cast<int>(noiseLevels[i] * 100) << ";"
                        << inaccuracyPercent << "\n";
                }
                
                processedCount++;
            }
        }
    }
    closedir(dir);

    csvFile.close();

    return 0;
}