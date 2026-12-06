#ifndef TINYGEO_DIFFGEO_HPP
#define TINYGEO_DIFFGEO_HPP
#include <tinyGeo/HalfEdge.hpp>
#include <vector>
#include <tuple>
namespace tinyGeo {
    std::vector<std::vector<std::pair<int, float>>> cotanLaplacian(HalfEdgeMesh& mesh);
    std::vector<float> vertexMasses(HalfEdgeMesh& mesh);
    std::vector<bool> calculateBoundaries(HalfEdgeMesh& mesh);
}
#endif