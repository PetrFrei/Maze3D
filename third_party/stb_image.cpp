// stb_image is a single header. The code itself is compiled in exactly one .cpp,
// the one that defines STB_IMAGE_IMPLEMENTATION. Everyone else only gets declarations.
#define STBI_ONLY_JPEG
#define STBI_ONLY_PNG
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
