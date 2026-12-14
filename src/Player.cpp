#include "Player.hpp"

namespace {
    std::unique_ptr<Magdalene::ReferentialSurface> ref_surface;
}

namespace AltmanDown {
    Player::Player(
        Magdalene::Surface* spritesheet,
        const size_t* shader_program_id,
        const float* view_rotation,
        Magdalene::Renderer* renderer,
        Magdalene::ILogger* logger,
        Magdalene::Math::Vector2f starting_position
    ) :
        _shader_program_id(shader_program_id),
        _view_rotation(view_rotation),
        _position(starting_position),
        _logger(logger),
        _renderer(renderer)
    {
        if (!ref_surface) {
            ref_surface = std::make_unique<Magdalene::ReferentialSurface>(
                spritesheet,
                Magdalene::Math::Rect2i{ 0, 0, 1024, 1024 }
            );
            _ref_surface = ref_surface.get();
        }
    }

    void Player::Update() {

    }

    void Player::Draw(Magdalene::Math::Rect2f camera_bounds) const {
        _renderer->DrawSurface(
            { _ref_surface },
            Magdalene::OpacityMode::Transparent,
            *_shader_program_id,
            { -0.5f, -0.5f, 1, 1 },
            camera_bounds,
            *_view_rotation,
            0, 1, 1, 0
        );
    }
}