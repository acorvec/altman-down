#pragma once

#include "Utils.hpp"

#include <glad/gl.h>
#include <GLFW/glfw3.h>

namespace Magdalene {
    struct Renderer;

    struct SurfaceHandles {
        GLuint vao = OpenGLUtils::GetUnsetHandleValue();
        GLuint vbo = OpenGLUtils::GetUnsetHandleValue();
        GLuint ebo = OpenGLUtils::GetUnsetHandleValue();

        void CleanUp(Renderer* renderer);
    };

    struct Surface {
        Surface(Math::Size2i size, Renderer* renderer, ILogger* logger);
        Surface(
            Math::Size2i size,
            unique_ptr<Math::Colour4i[]> pixels,
            Renderer* renderer,
            ILogger* logger
        );
        Surface(
            Math::Size2i size,
            Math::Colour4i colour,
            Renderer* renderer,
            ILogger* logger
        );
        Surface(Surface* copyee, Renderer* renderer, ILogger* logger);
        Surface(const string& image_path, Renderer* renderer, ILogger* logger);

        ~Surface();

        void MarkPermanentlyUnpacked();
        void DestroyTextureIfNeeded();
        // void DestroyHandlesIfNeeded();

        void CopyPixelsFromSurface(Surface* other);
        void CopyPixelsFromSurface(Surface* other, Math::Vector2i position);
        void CopyPixels(const Math::Colour4i* pixels);
        void AcceptPixels(unique_ptr<Math::Colour4i[]> pixels);

        void MakeBlack();
        void MakeTransparent();
        void SetPixel(Math::Vector2i position, Math::Colour4i colour);
        void SetHandles(const SurfaceHandles& value);
        void FillWithColour(Math::Colour4i colour);

        unique_ptr<Surface> GenerateCroppedSurface(Math::Rect2i crop) const;
        unique_ptr<Surface> GenerateBlackenedSurface() const;
        unique_ptr<Surface> GenerateWhitenedSurface() const;
        unique_ptr<Surface> GenerateWithOneColour(Math::Colour4i colour) const;

        bool CreationFailed() const;
        bool IsPermanentlyUnpacked() const;

        const Math::Colour4i* GetPixels() const;
        Math::Size2i GetSize() const;
        optional<SurfaceHandles> GetHandles() const;
        GLuint GetTexture();
        Math::Colour4i GetPixel(Math::Vector2i position) const;

    private:
        void CreateWithBlackPixels();

        void MarkTextureForRegen();
        void RegenTexture();

        Renderer* _renderer;
        ILogger* _logger;
        unique_ptr<Math::Colour4i[]> _pixels;
        Math::Size2i _size;
        optional<SurfaceHandles> _handles = std::nullopt;
        GLuint _texture = OpenGLUtils::GetUnsetHandleValue();
        bool _creation_failed = false;
        bool _is_permanently_unpacked = false;
        bool _texture_regen_required = true;
    };

    struct ReferentialSurface {
        ReferentialSurface(Surface* main_surface, Math::Rect2i crop);
        ReferentialSurface(Surface* main_surface);

        Surface* GetMainSurface();
        Math::Rect2i GetCrop() const;
        Math::Size2i GetSize() const;

        Math::Rect2f CalculateUVCoordinates() const;

    private:
        Surface* _main_surface;
        Math::Rect2i _crop;
    };

    namespace GraphicsUtils {
        std::vector<Surface*> RemoveDuplicateMainSurfaces(const std::vector<ReferentialSurface*>& surfaces);
    };
}