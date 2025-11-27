#include <vector>
#include <filesystem>
#include <fstream>
#include "geometry.hpp"

class STL_Loader {
private:

    std::vector<Triangle> read_BINARY_STL_file(std::ifstream& file_stream, uint32_t num_triangles);

    std::vector<Triangle> read_ASCII_STL_file(std::ifstream& file_stream);

public:

    // Return Value Optimization (C++ 17)
    std::vector<Triangle> read_STL_file(std::filesystem::path file_path);
};