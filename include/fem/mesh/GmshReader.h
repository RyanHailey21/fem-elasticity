#pragma once
#include <string>

namespace fem {

    class Mesh;

    class GmshReader {
    public:
        static void read(const std::string& path, Mesh& mesh);
    };
}