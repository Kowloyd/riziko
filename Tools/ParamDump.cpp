// Prints the parameter table as JSON (used by the factory bank tools and docs).
#include "../Source/Parameters/ParamLayout.h"
#include <cstdio>
int main()
{
    std::printf ("[\n"); bool first = true;
    for (auto& d : mpx::paramTable())
    {
        std::printf ("%s{\"id\":\"%s\",\"name\":\"%s\",\"unit\":\"%s\",\"min\":%.6g,\"max\":%.6g,\"def\":%.6g,\"choices\":[", first ? "" : ",\n", d.id.c_str(), d.name.c_str(), d.unit.c_str(), d.min, d.max, d.def); first = false;
        for (size_t i = 0; i < d.choices.size(); ++i) std::printf ("%s\"%s\"", i ? "," : "", d.choices[i].c_str());
        std::printf ("]}");
    }
    std::printf ("\n]\n");
}
