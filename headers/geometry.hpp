#include <cstdint>

// Pack these structs for single syscall to read file
#pragma pack(push, 1)
struct RawVector {
    
    float x; float y; float z;
};

struct RawTriangle {

    RawVector normal;
    RawVector v1; RawVector v2; RawVector v3;
    uint16_t attribute_bytes;
};
#pragma pack(pop)

struct Vector {
    
    float x; float y; float z;

    Vector(float a, float b, float c) : x(a), y(b), z(c) {}
    Vector(const RawVector& rv) : x(rv.x), y(rv.y), z(rv.z) {}

    Vector operator-(const Vector& other) const {

        return Vector{x - other.x, y - other.y, z - other.z};
    }

    Vector& operator-=(const Vector& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
};

struct alignas(16) Triangle {
    Vector normal, v1, v2, v3;
};

enum class VoxelType : char { FLUID, SOLID, BOUNDARY };

struct Voxel {

    // float wall_fraction[19];
    Vector surface_normal;
    VoxelType type;

    Voxel() : surface_normal(Vector{0, 0, 0}), type(VoxelType::FLUID) {}
};

struct VoxelSoA {

    std::vector<float> normal_x;
    std::vector<float> normal_y;
    std::vector<float> normal_z;
    std::vector<VoxelType> type;

    VoxelSoA(std::size_t num_voxels) 
    : normal_x(num_voxels), normal_y(num_voxels), normal_z(num_voxels), type(num_voxels) {}
};