#pragma once

#include <string>

namespace maze {

    /// An image on the GPU, with mipmaps, repeating in both directions. RAII, move-only.
    /// Throws std::runtime_error if the file can't be read or decoded.
    class Texture
    {
    public:
        explicit Texture(const std::string& path);
        ~Texture();

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;
        Texture(Texture&& other) noexcept;
        Texture& operator=(Texture&& other) noexcept;

        /// Puts the texture on a texture unit. The shader's sampler must be set to the same number.
        void bind(unsigned int unit) const;

    private:
        unsigned int m_texture = 0;   // 0 = "no texture"
    };

} // namespace maze
