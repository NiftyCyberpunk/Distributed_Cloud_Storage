# include "headerFiles/picosha2.h"
# include <cstddef>
# include <filesystem>
# include <fstream>
# include <ios>
# include <iostream>
# include <ostream>
# include <vector>
namespace fs = std::filesystem;

void merge(const fs::path& manifestPath, const fs::path& chunksDir, const fs::path& outputPath){
    std::ifstream manifest(manifestPath);

    if(!manifest){
        std::cerr <<"Error: Cannot open manifest file."<<manifestPath<<std::endl;
        return;
    }

    std::ofstream file(outputPath, std::ios::binary);
    if(!file){
        std::cerr <<"Error: Cannot create output file. "<<outputPath<<std::endl;
        return;
    }

    std::string manifestHash;
    size_t chunkIdx = 0;

    while(std::getline(manifest, manifestHash)){
        if(manifestHash.empty()) continue;

        fs::path chunkPath = chunksDir / (manifestHash + ".bin");

        std::ifstream chunkStream(chunkPath, std::ios::binary|std::ios::ate);//ate => at the end

        if(!chunkStream){
            std::cerr <<"Error: Missing chunk "<<manifestHash<<std::endl;
            return;
        }

        std::streamsize size = chunkStream.tellg();
        chunkStream.seekg(0, std::ios::beg); 
        /*
            tellg() makes the cursor to the end so to read we use the seekg to return it to the begining
        */

        std::vector<unsigned char> buffer(size);
        chunkStream.read(reinterpret_cast<char*>(buffer.data()), size);

        std::string hash = picosha2::hash256_hex_string(buffer.begin(), buffer.end());

        if(hash != manifestHash){
            std::cerr <<"Error: Data Corruption on chunk dectected. "<< chunkIdx<<std::endl;
            file.close();
            fs::remove(outputPath);
            return;
        }

        file.write(reinterpret_cast<const char*>(buffer.data()), size);
        chunkIdx++;
    }
    std::cout << "Successfully reassembled " << chunkIdx << " verified chunks -> " << outputPath << "\n";
}

int main(){
    fs::path manifest = "Storage/manifest.txt";
    fs::path chunks = "Storage";

    fs::path output = "output.bin";

    merge(manifest, chunks, output);

}