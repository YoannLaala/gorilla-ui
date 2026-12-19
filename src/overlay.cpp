#include "overlay.hpp"

#include <imgui.h>

#include <vector>

namespace Gorilla::UI
{
    namespace
    {
        struct Context
        {
            explicit Context(ImGuiContext* context)
                : previous(ImGui::GetCurrentContext())
            {
                ImGui::SetCurrentContext(context);
            }

            ~Context() { ImGui::SetCurrentContext(previous); }
            ImGuiContext* previous;
        };
    }

    struct Overlay::State
    {
        ImGuiContext* context = nullptr;
        OverlayTexture atlas{};
        std::vector<OverlayVertex> vertices;
        std::vector<uint32_t> indices;
        std::vector<OverlayDraw> draws;

        ~State() { ImGui::DestroyContext(context); }
    };

    Overlay::Overlay()
        : m_state(std::make_unique<State>())
    {
        const Context preserve(ImGui::GetCurrentContext());
        m_state->context = ImGui::CreateContext();
        ImGui::SetCurrentContext(m_state->context);
        auto& io = ImGui::GetIO();
        io.IniFilename = nullptr;
        uint8_t* pixels = nullptr;
        int32_t width = 0;
        int32_t height = 0;
        io.Fonts->GetTexDataAsRGBA32(&pixels, &width, &height);
        io.Fonts->SetTexID(1);
        m_state->atlas = {uint32_t(width), uint32_t(height), {pixels, size_t(width) * height * 4}};
    }

    Overlay::~Overlay() = default;

    OverlayTexture Overlay::texture() const
    {
        return m_state->atlas;
    }

    void Overlay::begin_frame(float width, float height, float timestep, const Pointer& pointer)
    {
        const Context selected(m_state->context);
        auto& io = ImGui::GetIO();
        io.DisplaySize = ImVec2(width, height);
        io.DeltaTime = timestep > 0 ? timestep : 1.0f / 60.0f;
        io.AddMousePosEvent(pointer.x, pointer.y);
        io.AddMouseButtonEvent(0, pointer.pressed);
        io.AddMouseWheelEvent(0.0f, pointer.wheel);
        ImGui::NewFrame();
    }

    bool Overlay::begin_panel(const char* title)
    {
        const Context selected(m_state->context);
        ImGui::SetNextWindowSize(ImVec2(320, 120), ImGuiCond_FirstUseEver);
        return ImGui::Begin(title);
    }

    void Overlay::end_panel()
    {
        const Context selected(m_state->context);
        ImGui::End();
    }

    void Overlay::text(std::string_view text)
    {
        const Context selected(m_state->context);
        if (!text.empty())
            ImGui::TextUnformatted(text.data(), text.data() + text.size());
    }

    bool Overlay::button(const char* label)
    {
        const Context selected(m_state->context);
        return ImGui::Button(label);
    }

    OverlayFrame Overlay::end_frame()
    {
        auto& state = *m_state;
        const Context selected(state.context);
        ImGui::Render();
        const auto* data = ImGui::GetDrawData();

        state.vertices.clear();
        state.indices.clear();
        state.draws.clear();
        state.vertices.reserve(data->TotalVtxCount);
        state.indices.reserve(data->TotalIdxCount);
        for (const auto* list : data->CmdLists)
        {
            const auto base = static_cast<uint32_t>(state.vertices.size());
            for (const auto& vertex : list->VtxBuffer)
                state.vertices.push_back({{vertex.pos.x, vertex.pos.y}, {vertex.uv.x, vertex.uv.y}, vertex.col});

            for (const auto& command : list->CmdBuffer)
            {
                if (command.UserCallback || command.GetTexID() != 1)
                    continue;

                const auto index = static_cast<uint32_t>(state.indices.size());
                for (uint32_t i = 0; i < command.ElemCount; ++i)
                    state.indices.push_back(base + command.VtxOffset + list->IdxBuffer[command.IdxOffset + i]);
                state.draws.push_back({{command.ClipRect.x, command.ClipRect.y, command.ClipRect.z, command.ClipRect.w},
                    index, command.ElemCount});
            }
        }
        return {state.vertices, state.indices, state.draws};
    }
}
