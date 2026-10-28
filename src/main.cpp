#include "Window.hpp"
#include "Renderer.hpp"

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

    auto brain_surface = Magdalene::Surface(
        "../../rsc/png/brain1.png",
        &renderer,
        &logger
    );
    if (brain_surface.CreationFailed()) {
        return 1;
    }

    float rotation = 0;

    while (is_running) {
        window.OnFrameBegin();
        renderer.BeginRendering();
        renderer.Clear({ 0, 0, 0, 0xff });

        Magdalene::Math::Vector2f camera_position = { 0, 0 };
        Magdalene::Math::Size2f camera_size = { 8 * 16 / 9.0f, 8 };

        Magdalene::Math::Rect2f camera_bounds = {
            camera_position.x - (camera_size.w / 2.0f),
            camera_position.y - (camera_size.h / 2.0f),
            camera_size.w,
            camera_size.h
        };

        shader_manager->SetFloatUniform(
            shader_program_id,
            "uZoom",
            1.0f
        );
        shader_manager->SetVector2fUniform(
            shader_program_id,
            "uCameraPosition",
            { 0, 0 }
        );
        shader_manager->SetSize2iUniform(
            shader_program_id,
            "uWindowSize",
            window.GetSize()
        );

        rotation += 1 / 30.0f;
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
                    { &brain_surface },
                    destination,
                    camera_bounds,
                    0, 1, 1, rotation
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