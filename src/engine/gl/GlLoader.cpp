#include "engine/gl/GlLoader.h"

#include <cstdio>

namespace hwgl {

#define HWGL_DEFINE(ret, name, params) PFN_##name name = nullptr;
HWGL_FUNCTIONS(HWGL_DEFINE)
#undef HWGL_DEFINE

bool loadGl(GlProcLoader loader) {
    bool complete = true;
#define HWGL_LOAD(ret, name, params)                                     \
    name = reinterpret_cast<PFN_##name>(loader(#name));                \
    if (name == nullptr) {                                             \
        std::fprintf(stderr, "OpenGL function missing: %s\n", #name); \
        complete = false;                                              \
    }
    HWGL_FUNCTIONS(HWGL_LOAD)
#undef HWGL_LOAD
    return complete;
}

} // namespace hwgl
