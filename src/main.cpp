#include "Window.hpp"
#include "Renderer.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <random>
#include <string_view>

namespace {
    constexpr std::string_view k_window_title = "Altman Down";
    constexpr Magdalene::Math::Colour4i k_clear_colour = { 0x0c, 0x0c, 0x0c, 0xff };

    bool is_running = true;
    float view_rotation = 0;
    float zoom = 1.0f;
    Magdalene::Math::Vector2f camera_position = { 0, 0 };
    Magdalene::ShaderManager* shader_manager = nullptr;
    size_t shader_program_id = 0;

    std::random_device random_device;
    std::unique_ptr<std::mt19937> generator;

    std::unique_ptr<Magdalene::ConsoleLogger> logger;
    std::unique_ptr<Magdalene::Window> window;
    std::unique_ptr<Magdalene::Renderer> renderer;

    std::unique_ptr<Magdalene::Surface> spritesheet;
    std::unique_ptr<Magdalene::ReferentialSurface> test_altman;

    Magdalene::Math::Size2f CalculateCameraSize() {
        return { 8 * 16 / 9.0f / zoom, 8 / zoom };
    }

    std::string GetResourcePath(const std::string& end) {
        return "../../" + end;
    }

    int Initialize() {
        generator = std::make_unique<std::mt19937>(random_device());

        logger = std::make_unique<Magdalene::ConsoleLogger>();
        auto quit_function = [&]() {
            is_running = false;
        };

        window = std::make_unique<Magdalene::Window>(
            logger.get(),
            std::string(k_window_title),
            Magdalene::Math::Size2i{ 1600, 900 },
            quit_function,
            4, 6
        );
        renderer = std::make_unique<Magdalene::Renderer>(window.get(), logger.get());

        shader_program_id = 0;
        shader_manager = renderer->GetShaderManager();

        GLuint shader_program = [&]() -> GLuint {
            auto vertex_shader_code = Magdalene::Assets::LoadText(
                GetResourcePath("rsc/shaders/sprite.vert"),
                logger.get()
            );
            auto fragment_shader_code = Magdalene::Assets::LoadText(
                GetResourcePath("rsc/shaders/sprite.frag"),
                logger.get()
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

        spritesheet = std::make_unique<Magdalene::Surface>(
            GetResourcePath("rsc/png/sheet.png"),
            renderer.get(),
            logger.get()
        );
        Magdalene::Math::Rect2i crop = { 0, 0, 1024, 1024 };
        test_altman = std::make_unique<Magdalene::ReferentialSurface>(spritesheet.get(), crop);

        return 0;
    }

    void Update() {
        view_rotation += 3.14f / 20 / 60.0f;
    }

    void Draw() {
        window->OnFrameBegin();
        renderer->BeginRendering();
        renderer->Clear(k_clear_colour);

        auto projection = [&]() {
            auto window_size = window->GetSize();
            float width = window_size.w / static_cast<float>(window_size.h);
            return glm::ortho(-width / zoom, width / zoom, -1.0f / zoom, 1.0f / zoom, -1.0f, 1.0f);
        }();
        auto view = [&]() {
            auto camera_size = CalculateCameraSize();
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
            return glm::translate(
                view,
                glm::vec3(camera_position.x, camera_position.y, 0.0f)
            );
        }();
        auto viewport_matrix = projection * view;

        shader_manager->SetMat4Uniform(
            shader_program_id,
            "uViewportMatrix",
            viewport_matrix
        );

        Magdalene::Math::Size2f camera_size = CalculateCameraSize();
        Magdalene::Math::Rect2f camera_bounds = {
            -camera_size.w / 2.0f, -camera_size.h / 2.0f,
            camera_size.w, camera_size.h
        };
        renderer->DrawSurface(
            { test_altman.get() },
            Magdalene::OpacityMode::Transparent,
            shader_program_id,
            { -0.5f, -0.5f, 1, 1 },
            camera_bounds,
            view_rotation,
            0, 1, 1, 0
        );

        renderer->EndRendering();
        window->OnFrameEnd();
    }
}

int main() {
    int failure = Initialize();
    if (failure) {
        return failure;
    }

    while (is_running) {
        Update();
        Draw();
    }

    spritesheet->CleanUp();
    renderer->OnProgramExit();
    window->OnProgramExit();
    return 0;
}