#include "headers/stl_loader.hpp"

std::vector<Triangle> STL_Loader::read_BINARY_STL_file(std::ifstream& file_stream, uint32_t num_triangles) {

    // Preallocate
    std::vector<RawTriangle> raw_triangles;
    raw_triangles.resize(num_triangles);

    file_stream.read(reinterpret_cast<char*>(raw_triangles.data()),
        static_cast<std::streamsize>(num_triangles * sizeof(RawTriangle)));

    if (!file_stream)
        throw std::runtime_error("failed to read STL triangle data");

    std::vector<Triangle> triangles;
    triangles.reserve(num_triangles);

    for (const auto& rt : raw_triangles) {
        triangles.emplace_back( Triangle{rt.normal, rt.v1, rt.v2, rt.v3} );
    }

    return triangles;

}

std::vector<Triangle> STL_Loader::read_STL_file(std::filesystem::path file_path) {

    std::ifstream file_stream(file_path, std::ios::in | std::ios::binary);

    if (!file_stream) throw std::runtime_error("failed to open file");

    char header[80];
    uint32_t tri_count;
    file_stream.read(header, 80);
    file_stream.read(reinterpret_cast<char*>(&tri_count), 4);

    auto file_size = std::filesystem::file_size(file_path);

    // Binary
    [[likely]] if (file_size == 84ull + 50ull * tri_count) {

        return STL_Loader::read_BINARY_STL_file(file_stream, tri_count);
    }

    // ASCII
    else {

        return STL_Loader::read_ASCII_STL_file(file_stream);
    }
}