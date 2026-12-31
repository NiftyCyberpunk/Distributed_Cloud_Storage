# include <cstddef>
# include <filesystem>
# include <fstream>
# include <ios>
# include <iostream>
# include <string>
# include <vector>
# include "headerFiles/picosha2.h"

namespace fs = std::filesystem;
 
void split(const fs::path& inputPath, const fs::path& outputDir, int chunkSize = 1){

    std::ifstream file(inputPath, std::ios::binary);
    if(!file.is_open()){
        std::cerr <<"Error: File not found"<<std::endl;
        return;
    }

    fs::create_directories(outputDir);
    

    std::ofstream manifest(outputDir / "manifest.txt");
    if(!manifest.is_open()){
        std::cerr <<"Error: Cannot create or open the manifest file"<<std::endl;
        return;
    }

    const size_t CHUNK_SIZE = chunkSize * 1024 * 1024;
    std::vector<unsigned char> buffer(CHUNK_SIZE);
    size_t chunkIndex = 0;

    while(file.read(reinterpret_cast<char*>(buffer.data()), CHUNK_SIZE) || file.gcount() > 0){
        std::streamsize bytesRead = file.gcount();
        std::string hexString = picosha2::hash256_hex_string(buffer.begin(),buffer.begin() + bytesRead);

        fs::path chunkPath = outputDir / (hexString + ".bin");

        if(!fs::exists(chunkPath)){
            std::ofstream chunk(chunkPath, std::ios::binary);
            chunk.write(reinterpret_cast<const char*>(buffer.data()), bytesRead);
        }
        manifest <<hexString<<"\n";
        std::cout << "Chunk " << chunkIndex++ <<" -> " << hexString << " (" << bytesRead/1024 << " bytes)\n";
    }

    std::cout << "\nDone! Wrote " << chunkIndex << " chunks and manifest.txt\n";
}

int main(){
    fs::path outputFolder = "Storage";
    fs::path inputFile = "demon-slayer-corps.3840x2160.mp4";

    split(inputFile, outputFolder);
}