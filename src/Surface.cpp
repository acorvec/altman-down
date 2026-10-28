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
}