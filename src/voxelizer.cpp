#include <limits>
#include "headers/voxelizer.hpp"

inline void updateMinMax(float v, float& vmin, float& vmax) noexcept {
    if (v < vmin) vmin = v;
    if (v > vmax) vmax = v;
}   

/*

    NOTE

    is this flat array the best way to voxelize? 
    im imagining we go row by row on x, and then fill up on y, 
    and then move a layer up on each z. so flat slices at a time. 
    But for the LBM step, if we want to compute smth and need the 
    voxel above or below us, isnt that quite a large cache line jump?

    Lets see if we can get a more cache friendly structure for our use case.

    I think we should do SoA here, and process the voxels in a parallel fashion
    with pragma omp parallel.

*/

VoxelSoA Voxelizer::voxelize(

    std::vector<Triangle>& triangles, 
    uint32_t x_resolution, 
    uint32_t y_resolution,
    uint32_t z_resolution

) {

    // Index bounds, for clarity
    const std::size_t ix_min_bound = 0;
    const std::size_t ix_max_bound = static_cast<int>(x_resolution) - 1;

    const std::size_t iy_min_bound = 0;
    const std::size_t iy_max_bound = static_cast<int>(y_resolution) - 1;

    const std::size_t iz_min_bound = 0;
    const std::size_t iz_max_bound = static_cast<int>(z_resolution) - 1;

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
    VoxelSoA voxelGrid(total_voxels);

    for (const auto& triangle: triangles) {

        const Vector& a = triangle.v1;
        const Vector& b = triangle.v2;
        const Vector& c = triangle.v3;

        float gx_a = (a.x - x_min) / delta_x;
        float gy_a = (a.y - y_min) / delta_y;
        float gz_a = (a.z - z_min) / delta_z;

        float gx_b = (b.x - x_min) / delta_x;
        float gy_b = (b.y - y_min) / delta_y;
        float gz_b = (b.z - z_min) / delta_z;

        float gx_c = (c.x - x_min) / delta_x;
        float gy_c = (c.y - y_min) / delta_y;
        float gz_c = (c.z - z_min) / delta_z;

        std::size_t ix_min = floor(std::min(gx_a, gx_b, gx_c));
        std::size_t ix_max = ceil(std::max(gx_a, gx_b, gx_c));

        std::size_t iy_min = floor(std::min(gy_a, gy_b, gy_c));
        std::size_t iy_max = ceil(std::max(gy_a, gy_b, gy_c));

        std::size_t iz_min = floor(std::min(gz_a, gz_b, gz_c));
        std::size_t iz_max = ceil(std::max(gz_a, gz_b, gz_c));

        // Clamp (C++ 17 and beyond)
        ix_min = std::clamp(ix_min, ix_min_bound, ix_max_bound);
        ix_max = std::clamp(ix_max, ix_min_bound, ix_max_bound);

        iy_min = std::clamp(iy_min, iy_min_bound, iy_max_bound);
        iy_max = std::clamp(iy_max, iy_min_bound, iy_max_bound);

        iz_min = std::clamp(iz_min, iz_min_bound, iz_max_bound);
        iz_max = std::clamp(iz_max, iz_min_bound, iz_max_bound);

        // Loop order matches memory stride, order of distance changing from 
        // slowest to fastest
        for (int iz = iz_min; iz <= iz_max; iz++) {
            for (int iy = iy_min; iy <= iy_max; iy++) {
                for (int ix = ix_min; ix <= ix_max; ix++) {

                    size_t idx = (iz * y_resolution * x_resolution) + (iy * x_resolution) + ix;

                    // Seperating Axis Theorem for Triangle Bounding Box Test

                    Vector box_center = {
                        x_min + (ix + 0.5f) * delta_x,
                        y_min + (iy + 0.5f) * delta_y,
                        z_min + (iz + 0.5f) * delta_z
                    };

                    Vector half_size = { delta_x * 0.5f, delta_y * 0.5f, delta_z * 0.5f };

                    if (isTriangleVoxelOverlap(box_center, half_size, a, b, c)) {
                        voxelGrid.type[idx] = VoxelType::BOUNDARY;
                        voxelGrid.normal_x[idx] = triangle.normal.x;
                        voxelGrid.normal_y[idx] = triangle.normal.y;
                        voxelGrid.normal_z[idx] = triangle.normal.z;
                    }
                }
            }
        }
    }
}