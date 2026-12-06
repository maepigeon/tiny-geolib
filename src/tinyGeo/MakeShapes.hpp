#ifndef MAKE_SHAPES_HPP
#define MAKE_SHAPES_HPP

#include <utility>
using std::pair;
#include <map>
#include <vector>
using std::vector;
#include <glm/glm.hpp>

namespace tinyGeo {
    std::pair<std::vector<glm::vec3>, std::vector<glm::ivec3>> makeTetsphere(int subdivisions);
    std::pair<std::vector<glm::vec3>, std::vector<glm::ivec3>> makeIcosphere(int subdivisions);
}

#endif