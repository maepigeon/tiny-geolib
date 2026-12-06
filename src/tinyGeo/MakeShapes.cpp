#include <tinyGeo/MakeShapes.hpp>
namespace tinyGeo {
    std::pair<std::vector<glm::vec3>, std::vector<glm::ivec3>> subdivideFaces(std::vector<glm::vec3>& oldVerts, std::vector<glm::ivec3>& oldTris) {
        std::vector<glm::vec3> verts = oldVerts;
        std::vector<glm::ivec3> tris;
        std::map<pair<int, int>, int> midpointVerts;
        for (glm::ivec3& t : oldTris) {
            // Get the 3 midpoint vertices (read from map, or create and add to map)
            pair<int, int> keyV01 = {std::min(t[0], t[1]), std::max(t[0], t[1])};
            pair<int, int> keyV12 = {std::min(t[1], t[2]), std::max(t[1], t[2])};
            pair<int, int> keyV20 = {std::min(t[2], t[0]), std::max(t[2], t[0])};
            int iV01; int iV12; int iV20;
            if (midpointVerts.contains(keyV01)) {
                iV01 = midpointVerts[keyV01];
            } else {
                glm::vec3 mid = (verts[t.x] + verts[t.y]) * 0.5f;
                verts.push_back(glm::normalize(mid));
                iV01 = verts.size() - 1;
                midpointVerts.insert({keyV01, iV01});
            }
            if (midpointVerts.contains(keyV12)) {
                iV12 = midpointVerts[keyV12];
            } else {
                glm::vec3 mid = (verts[t.y] + verts[t.z]) * 0.5f;
                verts.push_back(glm::normalize(mid));
                iV12 = verts.size() - 1;
                midpointVerts.insert({keyV12, iV12});
            }
            if (midpointVerts.contains(keyV20)) {
                iV20 = midpointVerts[keyV20];
            } else {
                glm::vec3 mid = (verts[t.z] + verts[t.x]) * 0.5f;
                verts.push_back(glm::normalize(mid));
                iV20 = verts.size() - 1;
                midpointVerts.insert({keyV20, iV20});
            }
            //Now add the 4 new triangles
            //a,ab,ca
            tris.push_back({t.x, iV01, iV20});
            //b,bc,ab
            tris.push_back({t.y, iV12, iV01});
            //c,ca,bc
            tris.push_back({t.z, iV20, iV12});
            //ab,bc,ca
            tris.push_back({iV01, iV12, iV20});
        }
        return {verts, tris};
    }
    std::pair<std::vector<glm::vec3>, std::vector<glm::ivec3>> makeIcosphere(int subdivisions) {
        //https://blog.lslabs.dev/posts/generating_icosphere_with_code
        //https://math.stackexchange.com/a/4365398
        float goldenRatio = (1.f + sqrt(5.f)) / 2.f;
        std::vector<glm::vec3> vertices = {
            glm::normalize(glm::vec3{0, 1, goldenRatio}), glm::normalize(glm::vec3{0, -1, goldenRatio}),
            glm::normalize(glm::vec3{0, 1, -goldenRatio}), glm::normalize(glm::vec3{0, -1, -goldenRatio}),
            glm::normalize(glm::vec3{1, goldenRatio, 0}), glm::normalize(glm::vec3{-1, goldenRatio, 0}),
            glm::normalize(glm::vec3{1, -goldenRatio, 0}), glm::normalize(glm::vec3{-1, -goldenRatio, 0}),
            glm::normalize(glm::vec3{goldenRatio, 0, 1}), glm::normalize(glm::vec3{goldenRatio, 0, -1}),
            glm::normalize(glm::vec3{-goldenRatio, 0, 1}), glm::normalize(glm::vec3{-goldenRatio, 0, -1})
        };
        std::vector<glm::ivec3> triangles = {
            {0, 1, 8}, {0,10, 1}, {0, 4, 5}, {0, 8, 4}, {0, 5,10},
            {1, 7, 6}, {1, 6, 8}, {1, 10, 7}, {2, 9, 3}, {2, 3,11},
            {2, 5, 4}, {2, 4, 9}, {2, 11, 5}, {3, 6, 7}, {3, 9, 6},
            {3, 7,11}, {4, 8, 9}, {5, 11,10}, {6, 9, 8}, {7,10,11}
        };
        while (subdivisions > 0) {
            std::tie(vertices, triangles) = subdivideFaces(vertices, triangles);
            subdivisions--;
        }
        return {vertices, triangles};
    }
    // vertices and triangles arrays for a sphere
    std::pair<std::vector<glm::vec3>, std::vector<glm::ivec3>> makeTetsphere(int subdivisions) {
        // First, a tetrahedron:
        glm::vec3 p1 = {0., 0., 0.};
        glm::vec3 p2 = {1., 0., 0.};
        glm::vec3 p3 = {0.5, sqrt(3.) / 2., 0.};
        double lx = sqrt(1./3.); // distance from centroid of base to (0, 0)
        double lc = 1.;
        double ly = sqrt(1. - (lx * lx));
        glm::vec3 p4 = {0.5, sqrt(3.) / 6., ly}; // x,y are centroid of base, z is computed from pythagorean theorem

        // get centroid of the tetrahedron
        double cx = (p1.x + p2.x + p3.x + p4.x) / 4.;
        double cy = (p1.y + p2.y + p3.y + p4.y) / 4.;
        double cz = (p1.z + p2.z + p3.z + p4.z) / 4.;
        glm::vec3 centroid = {cx, cy, cz};

        vector<glm::vec3> tetPositions = {p1 - centroid, p2 - centroid, p3 - centroid, p4 - centroid};
        std::vector<glm::ivec3> triangles = {{0, 2, 1}, {0, 1, 3}, {2, 0, 3}, {1, 2, 3}};
        for (glm::vec3& v : tetPositions) { // normalize the vertices
            v = glm::normalize(v);
        }
        while (subdivisions > 0) {
            std::tie(tetPositions, triangles) = subdivideFaces(tetPositions, triangles);
            subdivisions--;
        }
        return {tetPositions, triangles};
        
    }
}