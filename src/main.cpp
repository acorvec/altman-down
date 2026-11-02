#include "Window.hpp"
#include "Renderer.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

int main() {
    bool is_running = true;

    auto logger = Magdalene::ConsoleLogger();
    auto quit_function = [&]() {
        is_running = false;
    };
    auto window = Magdalene::Window(
        &logger,
        "Magdalene",
        { 1600, 900 },
        quit_function
    );
    auto renderer = Magdalene::Renderer(&window, &logger);

    size_t shader_program_id = 0;
    auto shader_manager = renderer.GetShaderManager();

    GLuint shader_program = [&]() -> GLuint {
        auto vertex_shader_code = Magdalene::Assets::LoadText(
            "../../rsc/shaders/sprite.vert",
            &logger
        );
        auto fragment_shader_code = Magdalene::Assets::LoadText(
            "../../rsc/shaders/sprite.frag",
            &logger
        );
        if (!vertex_shader_code) {
            return Magdalene::OpenGLUtils::GetUnsetHandleValue();
        }
        if (!fragment_shader_code) {
            return Magdalene::OpenGLUtils::GetUnsetHandleValue();
        }

        return shader_manager->AddShaderProgram(
            shader_program_id,
            *vertex_shader_code,
            *fragment_shader_code
        );
    }();
    if (Magdalene::OpenGLUtils::HandleIsUnset(shader_program)) {
        return 1;
    }

    auto battle_surface = Magdalene::Surface(
        "../../rsc/png/characters/battle/battle.png",
        &renderer,
        &logger
    );
    if (battle_surface.CreationFailed()) {
        return 1;
    }
    auto ref_surface = Magdalene::ReferentialSurface(
        &battle_surface,
        { 0, 0, 64, 64 }
    );

    float model_rotation = 0;
    float view_rotation = 0;
    Magdalene::Math::Vector2f camera_position = { 0, 0 };
    Magdalene::Math::Size2f camera_size = { 8 * 16 / 9.0f, 8 };

    while (is_running) {
        window.OnFrameBegin();
        renderer.BeginRendering();
        renderer.Clear({ 0, 0, 0, 0xff });

        model_rotation += 1 / 300.0f;
        view_rotation -= 1 / 300.0f;

        auto projection = [&]() {
            auto window_size = window.GetSize();
            float width = window_size.w / static_cast<float>(window_size.h);
            return glm::ortho(-width, width, -1.0f, 1.0f, -1.0f, 1.0f);
        }();

        Magdalene::Math::Rect2f camera_bounds = {
            camera_position.x - (camera_size.w / 2.0f),
            camera_position.y - (camera_size.h / 2.0f),
            camera_size.w,
            camera_size.h
        };
        auto view = glm::mat4(1.0f);
        view = glm::rotate(
            view,
            view_rotation,
            glm::vec3(0.0f, 0.0f, 1.0f)
        );
        view = glm::translate(
            view,
            glm::vec3(camera_position.x, camera_position.y, 0.0f)
        );
        auto viewport_matrix = projection * view;

        shader_manager->SetMat4Uniform(
            shader_program_id,
            "uViewportMatrix",
            viewport_matrix
        );

        constexpr int W = 20, H = 20;
        for (int x = 0; x < W; x++) {
            for (int y = 0; y < H; y++) {
                Magdalene::Math::Vector2i position = { x - (W / 2), y - (H / 2) };
                Magdalene::Math::Rect2f destination = {
                    static_cast<float>(position.x),
                    static_cast<float>(position.y),
                    1, 1
                };
                renderer.DrawSurface(
                    { &ref_surface },
                    destination,
                    camera_bounds,
                    view_rotation,
                    0, 1, 1, model_rotation
                );
            }
        }

        renderer.EndRendering();
        window.OnFrameEnd();
    }

    renderer.OnProgramExit();
    window.OnProgramExit();
    return 0;
}