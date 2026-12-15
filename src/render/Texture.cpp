#include "render/Texture.h"

#include <GL/glew.h>
#include <stb_image.h>

#include <memory>
#include <stdexcept>
#include <utility>   // std::exchange

namespace maze {

    namespace {
        struct ImageDeleter
        {
            void operator()(stbi_uc* pixels) const noexcept { stbi_image_free(pixels); }
        };
    } // namespace

    Texture::Texture(const std::string& path)
    {
        // Image files start at the top row, but in OpenGL v = 0 is the bottom.
        stbi_set_flip_vertically_on_load(1);

        // Always ask for 4 channels (RGBA). Each row is then a multiple of 4 bytes,
        // which is what glTexImage2D expects by default (GL_UNPACK_ALIGNMENT).
        int width = 0;
        int height = 0;
        int channelsInFile = 0;
        const std::unique_ptr<stbi_uc, ImageDeleter> pixels(
            stbi_load(path.c_str(), &width, &height, &channelsInFile, STBI_rgb_alpha));
        if (!pixels) {
            throw std::runtime_error("Cannot load texture " + path + ": " + stbi_failure_reason());
        }

        // Nothing below throws, so the new texture can't leak.
        glGenTextures(1, &m_texture);
        glBindTexture(GL_TEXTURE_2D, m_texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0,
            GL_RGBA, GL_UNSIGNED_BYTE, pixels.get());
        glGenerateMipmap(GL_TEXTURE_2D);

        // Far away: blend the two closest mipmap levels. Close up: blend the 4 closest texels.
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // The floor's UVs go far beyond 1, so the image has to repeat.
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    }

    Texture::~Texture()
    {
        glDeleteTextures(1, &m_texture);   // 0 is ignored, so moved-from objects are fine
    }

    Texture::Texture(Texture&& other) noexcept
        : m_texture(std::exchange(other.m_texture, 0))
    {}

    Texture& Texture::operator=(Texture&& other) noexcept
    {
        if (this != &other) {
            glDeleteTextures(1, &m_texture);
            m_texture = std::exchange(other.m_texture, 0);
        }
        return *this;
    }

    void Texture::bind(unsigned int unit) const
    {
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_2D, m_texture);
    }

} // namespace maze
