#include "Surface.hpp"
#include "Renderer.hpp"

namespace Magdalene {
    void SurfaceHandles::CleanUp(Renderer* renderer) {
        if (OpenGLUtils::HandleIsSet(vao)) {
            renderer->DeleteVAO(vao);
            vao = OpenGLUtils::GetUnsetHandleValue();
        }
        if (OpenGLUtils::HandleIsSet(vbo)) {
            renderer->DeleteVBO(vbo);
            vbo = OpenGLUtils::GetUnsetHandleValue();
        }
        if (OpenGLUtils::HandleIsSet(ebo)) {
            renderer->DeleteVBO(ebo);
            ebo = OpenGLUtils::GetUnsetHandleValue();
        }
    }


    Surface::Surface(
        const string& image_path,
        Renderer* renderer,
        ILogger* logger
    ) :
        _renderer(renderer),
        _logger(logger) {
        auto loading_result = Assets::LoadPNG(image_path, _logger);
        if (!loading_result) {
            _creation_failed = true;
            return;
        }

        _pixels = std::move(loading_result->pixels);
        _size = loading_result->size;
    }

    Surface::~Surface() {
        DestroyTextureIfNeeded();
        if (_handles) {
            _handles->CleanUp(_renderer);
        }
    }

    void Surface::DestroyTextureIfNeeded() {
        if (OpenGLUtils::HandleIsSet(_texture)) {
            _renderer->DeleteTexture(_texture);
            _texture = OpenGLUtils::GetUnsetHandleValue();
            _texture_regen_required = true;
        }
    }

    void Surface::SetHandles(const SurfaceHandles& value) {
        _handles = value;
    }

    bool Surface::CreationFailed() const {
        return _creation_failed;
    }

    Math::Size2i Surface::GetSize() const {
        return _size;
    }

    optional<SurfaceHandles> Surface::GetHandles() const {
        return _handles;
    }

    GLuint Surface::GetTexture() {
        if (_texture_regen_required) {
            RegenTexture();
        }
        return _texture;
    }

    void Surface::MarkTextureForRegen() {
        _texture_regen_required = true;
    }

    void Surface::RegenTexture() {
        DestroyTextureIfNeeded();
        _texture = _renderer->CreateTexture(_size, _pixels.get());
        _texture_regen_required = false;
    }


    ReferentialSurface::ReferentialSurface(
        Surface* main_surface,
        Math::Rect2i crop
    ) :
        _main_surface(main_surface),
        _crop(crop)
    {

    }

    ReferentialSurface::ReferentialSurface(Surface* main_surface) :
        _main_surface(main_surface),
        _crop(0, 0, main_surface->GetSize().w, main_surface->GetSize().h)
    {

    }

    Surface* ReferentialSurface::GetMainSurface() {
        return _main_surface;
    }

    Math::Rect2i ReferentialSurface::GetCrop() const {
        return _crop;
    }

    Math::Size2i ReferentialSurface::GetSize() const {
        return { _crop.w, _crop.h };
    }

    Math::Rect2f ReferentialSurface::CalculateUVCoordinates() const {
        auto texture_size = [this]() {
            return _main_surface->GetSize();
        }().ToSize2f();
        auto relative_crop = [this]() {
            return _crop;
        }().ToRect2f();
        return {
            relative_crop.left_x / texture_size.w,
            relative_crop.top_y / texture_size.h,
            relative_crop.w / texture_size.w,
            relative_crop.h / texture_size.h
        };
    }


    namespace GraphicsUtils {
        std::vector<Surface*> RemoveDuplicateMainSurfaces(const std::vector<ReferentialSurface*>& surfaces) {
            std::vector<Surface*> result = {};
            result.reserve(surfaces.size());

            for (auto ref_surface : surfaces) {
                auto main_surface = ref_surface->GetMainSurface();
                auto search = std::find(
                    result.cbegin(),
                    result.cend(),
                    main_surface
                );
                if (!Found(result, search)) {
                    result.push_back(main_surface);
                }
            }

            return result;
        }
    }
}