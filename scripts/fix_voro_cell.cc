#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <regex>

int main(int argc, char** argv) {
    if (argc < 2) return 1;
    std::ifstream in(argv[1]);
    std::string line;
    while (std::getline(in, line)) {
        // Skip draw methods
        if (line.find("void VoroCellBase::draw_pov") != std::string::npos ||
            line.find("void VoroCellBase::draw_gnuplot") != std::string::npos ||
            line.find("void VoroCellBase::draw_pov_mesh") != std::string::npos) {
            int braces = 0;
            do {
                for (char c : line) {
                    if (c == '{') braces++;
                    if (c == '}') braces--;
                }
                if (braces <= 0 && line.find("{") != std::string::npos) break;
            } while (braces > 0 && std::getline(in, line));
            continue;
        }

        // Fix template signatures
        line = std::regex_replace(line, std::regex(R"(void VoroCellBase::add_memory_vertices\(vc_class &vc\))"), "template<class vc_class> void VoroCellBase::add_memory_vertices(vc_class &vc)");
        line = std::regex_replace(line, std::regex(R"(void VoroCellBase::add_memory_vorder\(vc_class &vc\))"), "template<class vc_class> void VoroCellBase::add_memory_vorder(vc_class &vc, int i)");
        
        // Remove 'inline' from search_edge and reset_edges
        line = std::regex_replace(line, std::regex(R"(inline bool VoroCellBase::search_edge)"), "bool VoroCellBase::search_edge");
        line = std::regex_replace(line, std::regex(R"(inline void VoroCellBase::reset_edges)"), "void VoroCellBase::reset_edges");

        std::cout << line << "\n";
    }
    return 0;
}
