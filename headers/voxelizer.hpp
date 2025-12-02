#include <vector>
#include <cmath>
#include <algorithm>
#include "headers/geometry.hpp"

class Voxelizer {
private:

    // Tomas Akeknine Moller triangle AABB overlap test
    bool isTriangleVoxelOverlap(

        const Vector& voxelCenter,
        const Vector& voxelHalfSize,
        Vector tri_v1,  
        Vector tri_v2,
        Vector tri_v3,
        const Vector& tri_norm) {

        // Translate triangle to treat the Cube's centre as origin
    
        tri_v1 -= voxelCenter;
        tri_v2 -= voxelCenter;
        tri_v3 -= voxelCenter;

        // Iterate over the 13 relevant axises.
        std::vector<Vector> axes;
        axes.reserve(13);
        axes.emplace_back(1, 0, 0);
        axes.emplace_back(0, 1, 0);
        axes.emplace_back(0, 0, 1);
        axes.push_back(tri_norm);

        Vector e0 = tri_v2 - tri_v1;
        Vector e1 = tri_v3 - tri_v2;
        Vector e2 = tri_v1 - tri_v3;

        for (const auto& e : {e0, e1, e2}) {
            for (std::size_t i = 0; i < 3; i++) {
                axes.push_back(std::cross(e, axes[i]));
            }
        }

    

    }

public:

    VoxelSoA voxelize(

        std::vector<Triangle>& triangles, 
        uint32_t x_resolution, 
        uint32_t y_resolution,
        uint32_t z_resolution

    );

};