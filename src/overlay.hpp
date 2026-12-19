#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <span>
#include <string_view>

namespace Gorilla::UI
{
    struct OverlayVertex
    {
        std::array<float, 2> position;
        std::array<float, 2> texcoord;
        uint32_t color;
    };

    struct OverlayDraw
    {
        std::array<float, 4> clip;
        uint32_t first_index;
        uint32_t index_count;
    };

    struct OverlayFrame
    {
        std::span<const OverlayVertex> vertices;
        std::span<const uint32_t> indices;
        std::span<const OverlayDraw> draws;
    };

    struct OverlayTexture
    {
        uint32_t width;
        uint32_t height;
        std::span<const uint8_t> rgba;
    };

    struct Pointer
    {
        float x;
        float y;
        bool pressed;
        float wheel;
    };

    class Overlay
    {
    public:
        Overlay();
        ~Overlay();
        Overlay(const Overlay&) = delete;
        Overlay& operator=(const Overlay&) = delete;

        OverlayTexture texture() const;
        void begin_frame(float width, float height, float timestep, const Pointer& pointer);
        bool begin_panel(const char* title);
        void end_panel();
        void text(std::string_view text);
        bool button(const char* label);
        OverlayFrame end_frame();

    private:
        struct State;
        std::unique_ptr<State> m_state;
    };
}
