#include <cstdint>

// Pack these structs for single syscall to read file
#pragma pack(push, 1)
struct Vector {
    
    float x; float y; float z;
};

struct RawTriangle {

    Vector normal;
    Vector v1; Vector v2; Vector v3;
    uint16_t attribute_bytes;
};
#pragma pack(pop)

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