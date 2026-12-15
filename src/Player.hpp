#pragma once

#include <memory>

#include "Surface.hpp"
#include "Renderer.hpp"

namespace AltmanDown {
    struct IPlayerController {
        virtual void Update() = 0;
        virtual Magdalene::Math::Vector2f GetAxis() const = 0;
    };

    struct PlayerKeyboardController : IPlayerController {
        void Update() override;
        Magdalene::Math::Vector2f GetAxis() const override;

    private:
        Magdalene::Math::Vector2f _raw_axis;
    };

    struct Player {
        Player(
            Magdalene::Surface* spritesheet,
            const size_t* shader_program_id,
            const float* view_rotation,
            Magdalene::Renderer* renderer,
            Magdalene::ILogger* logger,
            Magdalene::Math::Vector2f starting_position = { 0, 0 }
        );

        void Update();
        void Draw(Magdalene::Math::Rect2f camera_bounds) const;

        Magdalene::Math::Vector2f GetPosition() const;

    private:
        IPlayerController* _controller;
        Magdalene::ReferentialSurface* _ref_surface;
        Magdalene::Math::Vector2f _position;
        const size_t* _shader_program_id;
        const float* _view_rotation;
        Magdalene::Renderer* _renderer;
        Magdalene::ILogger* _logger;
    };
}