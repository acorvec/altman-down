#include "Player.hpp"

namespace {
    std::unique_ptr<Magdalene::ReferentialSurface> ref_surface;
    constexpr Magdalene::Math::Size2f size = { 1, 1 };

    AltmanDown::PlayerKeyboardController keyboard_controller;
}

namespace AltmanDown {
    void PlayerKeyboardController::Update() {
        _raw_axis = { 1, 0 };
    }

    Magdalene::Math::Vector2f PlayerKeyboardController::GetAxis() const {
        return _raw_axis;
    }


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
        }
        _ref_surface = ref_surface.get();

        _controller = &keyboard_controller;
    }

    void Player::Update() {
        _controller->Update();
        auto controller_axis = _controller->GetAxis();
        _position += controller_axis / 60.0f;
    }

    void Player::Draw(Magdalene::Math::Rect2f camera_bounds) const {
        auto top_left_position = _position + (size / 2.0f);
        _renderer->DrawSurface(
            { _ref_surface },
            Magdalene::OpacityMode::Transparent,
            *_shader_program_id,
            { top_left_position.x, top_left_position.y, size.w, size.h },
            camera_bounds,
            *_view_rotation,
            0, 1, 1, 0
        );
    }
}