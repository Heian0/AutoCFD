#include <limits>
#include "headers/voxelizer.hpp"

inline void updateMinMax(float v, float& vmin, float& vmax) noexcept {
    if (v < vmin) vmin = v;
    if (v > vmax) vmax = v;
}   

std::vector<Voxel> Voxelizer::voxelize(

    std::vector<Triangle>& triangles, 
    uint32_t x_resolution, 
    uint32_t y_resolution,
    uint32_t z_resolution

) {

    // Compute bounding box and add padding for visualization   
    float x_max = std::numeric_limits<float>::lowest();
    float y_max = std::numeric_limits<float>::lowest();
    float z_max = std::numeric_limits<float>::lowest();

    float x_min = std::numeric_limits<float>::max();
    float y_min = std::numeric_limits<float>::max();
    float z_min = std::numeric_limits<float>::max();

    for (const auto& triangle: triangles) {

        const Vector& a = triangle.v1;
        const Vector& b = triangle.v2;
        const Vector& c = triangle.v3;

        updateMinMax(a.x, x_min, x_max);
        updateMinMax(b.x, x_min, x_max);
        updateMinMax(c.x, x_min, x_max);

        updateMinMax(a.y, y_min, y_max);
        updateMinMax(b.y, y_min, y_max);
        updateMinMax(c.y, y_min, y_max);

        updateMinMax(a.z, z_min, z_max);
        updateMinMax(b.z, z_min, z_max);
        updateMinMax(c.z, z_min, z_max);
    }

    float x_length = x_max - x_min;
    float y_length = y_max - y_min;
    float z_length = z_max - z_min;

    float pad_ratio = 1.5f;

    x_min -= pad_ratio * x_length;
    x_max += pad_ratio * x_length;
    
    y_min -= pad_ratio * y_length;
    y_max += pad_ratio * y_length;
    
    z_min -= pad_ratio * z_length;
    z_max += pad_ratio * z_length;

    x_length = x_max - x_min;
    y_length = y_max - y_min;
    z_length = z_max - z_min;

    float delta_x = x_length / static_cast<float>(x_resolution);
    float delta_y = y_length / static_cast<float>(y_resolution);
    float delta_z = z_length / static_cast<float>(z_resolution);

    const size_t total_voxels = x_resolution * y_resolution * z_resolution;
    std::vector<Voxel> voxels(total_voxels);

    
}